/* 
 * LT24_Control.c
 * ------------------------------
 * Description: 
 * Source file with the necessary functions to perform image layering
 *
 * Author: Sergio Lopez Rubio
 *
 * Change Log:
 *
 * Date       | Changes
 * -----------+----------------------------------------
 * 13.04.2001 | Adjusted function names to follow wiki
 *
 */

#include "LT24_Control.h"

#include "Util/watchdog.h"
#include "Util/delay.h"
#include "FPGA_PIO/FPGA_PIO.h"
#include "DE1SoC_Addresses/DE1SoC_Addresses.h"
#include "DE1SoC_LT24/DE1SoC_LT24.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

unsigned short framebuffer[WIDTH * HEIGHT];
LayeredImage_t layered_images[LAYER_LEVEL_MAX];
unsigned int image_number = 0;

void exitOnFail(HpsErr_t status)
{
    if (ERR_IS_ERROR(status))
    {
        exit((int)status);
    }
}

void Image_rotate90(const unsigned short* original_image, unsigned short* rotated_image, int width, int height)
{
    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            rotated_image[x * height + (height - y - 1)] = original_image[y * width + x];
        }
    }
}

void LT24_startDisplay(FPGAPIOCtx_t** gpio_ptr, LT24Ctx_t** lt24_ptr)
{
    //Initialise the GPIO1 port
    exitOnFail(FPGA_PIO_initialise(LSC_BASE_GPIO_JP1, LSC_CONFIG_GPIO, gpio_ptr));

    // Check that it succeeded
    if (*gpio_ptr == NULL)
    {
        printf("ERROR: gpio_ptr is NULL!\n");
        while (1);
    }

    //Initialise the LCD Display.
    exitOnFail(LT24_initialise(&(*gpio_ptr)->gpio, LSC_BASE_LT24HWDATA, lt24_ptr));

    // Clear screen - BLUE BACKGROUND
    LT24_clearDisplay(*lt24_ptr, LT24_BLUE);
    usleep(500000);
}

void Image_init(const unsigned short* image_ptr, LayerLevel_t image_layer, unsigned int x, unsigned int y, unsigned int width, unsigned int height) {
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

void LT24_executeDisplay(LT24Ctx_t** lt24_ptr, int sleep_us)
{
    memset(framebuffer, 0, sizeof(framebuffer));
    for (int layer_level = LAYER_LEVEL_BACKGROUND; layer_level < LAYER_LEVEL_MAX; layer_level++)
    {
        for (int image_counter = 0; image_counter < image_number; image_counter++)
        {
            if (layer_level == layered_images[image_counter].current_layer)
            {
                for (int y_position = 0; y_position < layered_images[image_counter].height; y_position++)
                {
                    for (int x_position = 0; x_position < layered_images[image_counter].width; x_position++)
                    {
                        int framebuffer_index = (layered_images[image_counter].y + y_position) * WIDTH
                                                 + (layered_images[image_counter].x + x_position);
     
                        int image_index = y_position * layered_images[image_counter].width + x_position;
     
                        framebuffer[framebuffer_index] = layered_images[image_counter].image_ptr[image_index];
                    }
                }
            }
        }
    }

LT24_copyFrameBuffer(*lt24_ptr, framebuffer, 0, 0, WIDTH, HEIGHT);
usleep(sleep_us);
}

void LT24_clearAll(LT24Ctx_t** lt24_ptr) {
    LT24_clearDisplay(*lt24_ptr, LT24_BLACK);
    memset(layered_images, 0, sizeof(layered_images));
    image_number = 0;
}
 
