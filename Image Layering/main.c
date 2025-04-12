/*
 * Layering images functions and example
 *
 * imports the images (in c array form)
 * ini
 *
 *  Created on: 09 April 2025
 *  Updated on: 12 April 2025
 */

#include "Util/watchdog.h"
#include "Util/delay.h"
#include "FPGA_PIO/FPGA_PIO.h"
#include "DE1SoC_Addresses/DE1SoC_Addresses.h"
#include "DE1SoC_LT24/DE1SoC_LT24.h"

//Include our images and the image layering files
#include "images.h"
#include "ImageLayering.h"


//Debugging Function (same as last lab)
#include <stdlib.h>
#include <string.h>
#include <stdio.h>


unsigned short karim_rot[240 * 277];
unsigned short mono_rot[185 * 250];

int main(void) {
    
    //Variables
    FPGAPIOCtx_t* gpio_ptr;   //pointer to the context struct of the gpio driver
    LT24Ctx_t* lt24_ptr;       //pointer to the context struct of the display driver
    start_display(&gpio_ptr, &lt24_ptr);         //passing the address of the pointer to the context struct of the gpio driver

//    testing images

    // image_ptr, LayerLevel_t image_layer, unsigned int x, unsigned int y, unsigned int width, unsigned int height)
    rotate90(karim, karim_rot, 277, 240);
    rotate90(mono, mono_rot, 250, 185);

    init_image(mono_rot, LAYER_LEVEL_BACKGROUND, 0, 320-250, 185, 250);
    init_image(trio, LAYER_LEVEL_FRONT, 0, 0, 135, 240);
    init_image(islamAndMe, LAYER_LEVEL_MIDDLE, 0, 0, 143, 320);
    execute_display(&lt24_ptr, 1000000);

    clear_display(&lt24_ptr);
    init_image(karim_rot, LAYER_LEVEL_BACKGROUND, 0, 0, 240, 277);
    execute_display(&lt24_ptr, 1000000);
    init_image(islamAndMe, LAYER_LEVEL_MIDDLE, 0, 0, 143, 320);
    execute_display(&lt24_ptr, 1000000);
    init_image(mono_rot, LAYER_LEVEL_BACKGROUND, 0, 320-250, 185, 250);
    execute_display(&lt24_ptr, 1000000);

    clear_display(&lt24_ptr);

    ResetWDT();
    while (1) {
        ResetWDT(); //Just reset the watchdog.
    }

}
