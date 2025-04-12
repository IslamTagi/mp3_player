/*
 * DE1-SoC LT24 Example
 *
 * Copies a test image to the LT24
 * LCD using the LT24 bare metal driver.
 *
 *  Created on: 09 Feb 2018
 *  Updated on: 11 Feb 2024
 */

#include "Util/watchdog.h"
#include "Util/delay.h"
#include "FPGA_PIO/FPGA_PIO.h"
#include "DE1SoC_Addresses/DE1SoC_Addresses.h"
#include "DE1SoC_LT24/DE1SoC_LT24.h"

//Include our imageS
#include "images.h"


//Debugging Function (same as last lab)
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#define WIDTH 240
#define HEIGHT 320

void exitOnFail(HpsErr_t status){
    if (ERR_IS_ERROR(status)) {
        exit((int)status); //Add breakpoint here to catch failure
    }
}

//rotated images arrays empty
 unsigned short karim_rot[240 * 277];
 unsigned short mono_rot[185 * 250];
 unsigned int image_number = 0;

//function to rotate an image 90 degrees
 void rotate90(const unsigned short* original_image, unsigned short* rotated_image, int width, int height) {
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            rotated_image[x * height + (height - y - 1)] = original_image[y * width + x];
        }
    }
}


typedef enum
{
    LAYER_LEVEL_BACKGROUND,
    LAYER_LEVEL_MIDDLE,
    LAYER_LEVEL_FRONT,
    LAYER_LEVEL_MAX
} LayerLevel_t;

typedef struct
{
    const unsigned short* image_ptr;  	// Pointer to image pixel data
    LayerLevel_t current_layer;			//enum priority lvl
    unsigned int x;              		// X position on screen
    unsigned int y;              		// Y position on screen
    unsigned int width;          		// Image width
    unsigned int height;        		// Image height
} LayeredImage_t;


//here the global variables
#define LAYER_LEVEL_MAX 10
LayeredImage_t layered_images[LAYER_LEVEL_MAX];

unsigned short framebuffer[WIDTH * HEIGHT];

void start(FPGAPIOCtx_t** gpio_ptr, LT24Ctx_t** lt24_ptr)
{
    //Initialise the GPIO1 port
    exitOnFail(FPGA_PIO_initialise(LSC_BASE_GPIO_JP1, LSC_CONFIG_GPIO, gpio_ptr));

    // Check that it succeeded
    if (*gpio_ptr == NULL) {
        printf("ERROR: gpio_ptr is NULL!\n");
        while (1);
    }

    //Initialise the LCD Display.
    exitOnFail(LT24_initialise(&(*gpio_ptr)->gpio, LSC_BASE_LT24HWDATA, lt24_ptr));

    // Clear screen - BLUE BACKGROUND
    LT24_clearDisplay(*lt24_ptr, LT24_BLUE);
    usleep(500000);
}

void init_image(const unsigned short* image_ptr, LayerLevel_t image_layer, unsigned int x, unsigned int y, unsigned int width, unsigned int height)
{
    // if (width >= 240 || height >= 320)
    // {
    //     unsigned short rotated_image_ptr[width * height];
    //     rotate90(image_ptr, rotated_image_ptr, height, width);
    //     image_ptr = rotated_image_ptr;
    // }
    layered_images[image_number] = (LayeredImage_t){
        .image_ptr = image_ptr,
        .current_layer = image_layer,
        .x = x,
        .y = y,
        .width = width,
        .height = height
    };
    image_number++;
}

//TODO: SLR, if the image is placed somwhere that will go out of boundaries, do something spenish-man 

// void execute(LT24Ctx_t** lt24_ptr)
// {
//     for (int layer = LAYER_LEVEL_BACKGROUND; layer < LAYER_LEVEL_MAX; layer++) {
//         for (int i = 0; i < image_number; i++) {
//             if (layered_images[i].current_layer == layer) {
//                 LT24_copyFrameBuffer(*lt24_ptr,
//                                      layered_images[i].image_ptr,
//                                      layered_images[i].x,
//                                      layered_images[i].y,
//                                      layered_images[i].width,
//                                      layered_images[i].height);
//             }
//             usleep(1000000);
//         }
//     }
// }

// Execute function that solves the problem - previous one does not display pictures in layers if theyre not init at the same time
void execute(LT24Ctx_t** lt24_ptr)
{
    // Reset framebuffer to a black background (or another color if desired)
    memset(framebuffer, 0, sizeof(framebuffer));

    // Loop through each layer and add its image to the framebuffer
    for (int layer = LAYER_LEVEL_BACKGROUND; layer < LAYER_LEVEL_MAX; layer++) {
        for (int i = 0; i < image_number; i++) {
            if (layered_images[i].current_layer == layer) {
                // each and every pixel of the image into the framebuffer
                for (int y = 0; y < layered_images[i].height; y++) {
                    for (int x = 0; x < layered_images[i].width; x++) {
                        //indexes of 1d array
                        //multiplication of y(+initial image y offset) * width to find how many values are in the precious rows, add x(+offset) to find the current value in the current row
                        int framebuffer_pixel_index = (layered_images[i].y + y) * WIDTH + (layered_images[i].x + x);
                        int image_pixel_index = y * layered_images[i].width + x;

                        //add the pixel value to the framebuffer array whcih will be displayed
                        framebuffer[framebuffer_pixel_index] = layered_images[i].image_ptr[image_pixel_index];
                       
                    }
                }
            }
        }
    }

    // Copy the final framebuffer to the LT24 display
    LT24_copyFrameBuffer(*lt24_ptr, framebuffer, 0, 0, 240, 320);
    usleep(1000000);
}

void clear_display(LT24Ctx_t** lt24_ptr)
{
    LT24_clearDisplay(*lt24_ptr, LT24_BLACK);
    memset(layered_images, 0, sizeof(layered_images));
}

int main(void) {
    
    //Variables
    FPGAPIOCtx_t* gpio_ptr;   //pointer to the context struct of the gpio driver
    LT24Ctx_t* lt24_ptr;       //pointer to the context struct of the display driver
    start(&gpio_ptr, &lt24_ptr);         //passing the address of the pointer to the context struct of the gpio driver

//    testing images
/*
    // image_ptr, LayerLevel_t image_layer, unsigned int x, unsigned int y, unsigned int width, unsigned int height)
    rotate90(karim, karim_rot, 277, 240);
    rotate90(mono, mono_rot, 250, 185);

    init_image(mono_rot, LAYER_LEVEL_BACKGROUND, 0, 320-250, 185, 250);
    init_image(trio, LAYER_LEVEL_FRONT, 0, 0, 135, 240);
    init_image(islamAndMe, LAYER_LEVEL_MIDDLE, 0, 0, 143, 320);
    execute(&lt24_ptr);

    clear_display(&lt24_ptr);
    init_image(karim_rot, LAYER_LEVEL_BACKGROUND, 0, 0, 240, 277);
    execute(&lt24_ptr);
    init_image(islamAndMe, LAYER_LEVEL_MIDDLE, 0, 0, 143, 320);
    execute(&lt24_ptr);
    init_image(mono_rot, LAYER_LEVEL_BACKGROUND, 0, 320-250, 185, 250);
    execute(&lt24_ptr);
*/
    ResetWDT();

    while (1) {
        ResetWDT(); //Just reset the watchdog.
    }

}
