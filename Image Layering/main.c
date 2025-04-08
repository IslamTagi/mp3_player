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

unsigned short framebuffer[240 * 320];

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

    // Clear screen
    LT24_clearDisplay(*lt24_ptr, LT24_BLUE);
    usleep(1000000);
//    for (int i = 0; i < 240 * 320; i++) {
//	   framebuffer[i] += 0x0101; // Increment the coloUr value slightly
//   }
//    //remember the pointers need to be passed as a reference inside other functions!!!
//   LT24_copyFrameBuffer(*lt24_ptr, framebuffer, 0, 0, 240, 320);
//   usleep(2000000);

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

// void execute (LT24Ctx_t** lt24_ptr)
// {
//     for (int i = 0; i < image_number; i++)
//     {
//         for (int layer = LAYER_LEVEL_BACKGROUND; layer < LAYER_LEVEL_MAX; layer++)
//         {
//             if (layered_images[i].current_layer == layer)
//             {
//                 LT24_copyFrameBuffer(*lt24_ptr, layered_images[i].image_ptr, layered_images[i].x, layered_images[i].y, layered_images[i].width, layered_images[i].height);
//             }
//             else
//             {
//                 LT24_copyFrameBuffer(*lt24_ptr, layered_images[i].image_ptr, layered_images[i].x, layered_images[i].y, layered_images[i].width, layered_images[i].height);
//             }
//         }
//
//     }
// }

//TODO: SLR, if the image is placed somwhere that will go out of boundaries, do something spenish-man 

void execute(LT24Ctx_t** lt24_ptr)
{
    for (int layer = LAYER_LEVEL_BACKGROUND; layer < LAYER_LEVEL_MAX; layer++) {
        for (int i = 0; i < image_number; i++) {
            if (layered_images[i].current_layer == layer) {
                LT24_copyFrameBuffer(*lt24_ptr,
                                     layered_images[i].image_ptr,
                                     layered_images[i].x,
                                     layered_images[i].y,
                                     layered_images[i].width,
                                     layered_images[i].height);
            }
        }
    }
}


int main(void) {
    
    //Variables
    FPGAPIOCtx_t* gpio_ptr;   //pointer to the context struct of the gpio driver
    LT24Ctx_t* lt24_ptr;       //pointer to the context struct of the display driver
    start(&gpio_ptr, &lt24_ptr);         //passing the address of the pointer to the context struct of the gpio driver
    // image_ptr, LayerLevel_t image_layer, unsigned int x, unsigned int y, unsigned int width, unsigned int height)
    rotate90(karim, karim_rot, 277, 240);
    rotate90(mono, mono_rot, 250, 185);
    init_image(karim_rot, LAYER_LEVEL_FRONT, 0, 0, 240, 277);
    init_image(mono_rot, LAYER_LEVEL_BACKGROUND, 0, 320-250, 185, 250);
    execute(&lt24_ptr);

    ResetWDT();



	// rotate90(karim, rotated, 277, 240);
    // //Variables
    // FPGAPIOCtx_t* gpio_ptr;   //pointer to the context struct of the gpio driver
    // LT24Ctx_t* lt24_ptr;       //pointer to the context struct of the display driver

    // start(&gpio_ptr, &lt24_ptr);         //passing the address of the pointer to the context struct of the gpio driver
    // execute(&lt24_ptr);

    // ResetWDT();
    // usleep(1000000);

    // //Display the image. Setting the co-ordinates and size of the image.
    // exitOnFail(LT24_copyFrameBuffer(lt24_ptr, rotated,0,0,240,277));
    // usleep(1000000);
    // rotate90(mono, monoRota, 250, 185);
    // exitOnFail(LT24_copyFrameBuffer(lt24_ptr, monoRota,0,0,185,250));

    while (1) {
        ResetWDT(); //Just reset the watchdog.
    }

}
