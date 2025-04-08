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

//Include our image
#include "karim.h"

//Debugging Function (same as last lab)
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

void exitOnFail(HpsErr_t status){
    if (ERR_IS_ERROR(status)) {
        exit((int)status); //Add breakpoint here to catch failure
    }
}

//function to rotate an image 90 deg (for the image tested of karim)
//TODO: SLR height and width of the image can be variables
 unsigned short rotated[240 * 277];
 void rotate90(const unsigned short* src, unsigned short* dst)
 {
     for (int y = 0; y < 240; y++) {
         for (int x = 0; x < 277; x++) {
             dst[x * 240 + (240 - y - 1)] = src[y * 277 + x];
         }
     }
 }

typedef enum
{
    LAYER_LEVEL_BASE,
    LAYER_LEVEL_IMPORTANT,
    LAYER_LEVEL_CRITICAL,
    LAYER_LEVEL_MAX

} LayerLevel_t;

//typedef struct {
//    uint16_t* image_ptr;            // Pointer to the image data (framebuffer)
//    LayerPriority_t current_layer;  // Current layer where the image will be drawn
//    uint32_t coordinates[2];        // [x, y] coordinates for the top-left corner of the image
//    uint32_t width;                 // Width of the image
//    uint32_t height;                // Height of the image
//} LayeredImage_t;

typedef struct {
    const unsigned short* image_ptr;  	// Pointer to image pixel data
    LayerLevel_t current_layer;			//enum priority lvl
    unsigned int x;              		// X position on screen
    unsigned int y;              		// Y position on screen
    unsigned int width;          		// Image width
    unsigned int height;        		// Image height
    bool isTransparent;           		// Whether to treat a special colour as transparent
    unsigned short transparentColour; 	// If hasAlpha, which colour to treat as transparent
} LayeredImage_t;


//here the global variables
#define LAYER_LEVEL_MAX 10
LayeredImage_t layered_images[LAYER_LEVEL_MAX];
int imageCount = 0;

unsigned short framebuffer[240*320];




//void start(FPGAPIOCtx_t* gpio_ptr, LT24Ctx_t* lt24)
//{
//    //Initialise the GPIO1 port
//    exitOnFail(FPGA_PIO_initialise(LSC_BASE_GPIO_JP1, LSC_CONFIG_GPIO, &gpio_ptr));
//
//    //Initialise the LCD Display.
//    exitOnFail(LT24_initialise(&gpio_ptr->gpio, LSC_BASE_LT24HWDATA, &lt24));
//
//    //black display
//    LT24_clearDisplay(lt24, LT24_BLACK);
//}

void start(FPGAPIOCtx_t** gpio_ptr, LT24Ctx_t** lt24)
{
    //Initialise the GPIO1 port
    exitOnFail(FPGA_PIO_initialise(LSC_BASE_GPIO_JP1, LSC_CONFIG_GPIO, gpio_ptr));

    // Check that it succeeded
    if (*gpio_ptr == NULL) {
        printf("ERROR: gpio_ptr is NULL!\n");
        while (1);
    }

    //Initialise the LCD Display.
    exitOnFail(LT24_initialise(&(*gpio_ptr)->gpio, LSC_BASE_LT24HWDATA, lt24));

    if (*lt24 == NULL) {
        printf("ERROR: lt24 is NULL!\n");
        while (1);
    }

    // Clear screen
    LT24_clearDisplay(*lt24, LT24_BLACK);
}


int main(void) {
	rotate90(karim, rotated);
    //Variables
    FPGAPIOCtx_t* gpio_ptr;   //pointer to the context struct of the gpio driver
    LT24Ctx_t* lt24;       //pointer to the context struct of the display driver
    

   start(&gpio_ptr, &lt24);         //passing the address of the pointer to the context struct of the gpio driver



    // //Initialise the GPIO1 port
    // exitOnFail(FPGA_PIO_initialise(LSC_BASE_GPIO_JP1, LSC_CONFIG_GPIO, &gpio_ptr));

	// //Initialise the LCD Display.
	// exitOnFail(LT24_initialise(&gpio_ptr->gpio, LSC_BASE_LT24HWDATA, &lt24));

	// //black display
	// LT24_clearDisplay(lt24, LT24_BLACK);

    ResetWDT();

    //Wait a moment
    usleep(5000000);

    //Display the image. Setting the co-ordinates and size of the image.
    exitOnFail(LT24_copyFrameBuffer(lt24, rotated,0,0,240,277));


    while (1) {
        ResetWDT(); //Just reset the watchdog.
    }

}
