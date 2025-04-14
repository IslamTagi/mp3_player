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
 * 13.04.2025 | Adjusted function names to follow wiki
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


//This should be LayeredImage_rotate90(LayeredImage_t* original_image);
//Where it takes the original image and appends it using the pointer.
void LayeredImage_rotate90(LayeredImage_t* original_image)
{
    //variables for rotated image, width and height
    unsigned int rotated_width = original_image->height;
    unsigned int rotated_height = original_image->width;
    unsigned short* rotated_image = malloc(sizeof(unsigned short) * rotated_width * rotated_height);

    for (int y = 0; y < original_image->height; y++)
    {
        for (int x = 0; x < original_image->width; x++)
        {
            rotated_image[x * original_image->height + (original_image->height - y - 1)] = original_image->image_ptr[y * original_image->width + x];
        }
    }
    original_image->image_ptr = rotated_image;
    original_image->width = rotated_width;
    original_image->height = rotated_height;
}

void LT24Control_startDisplay(LT24Control_t* lt24_control_ptr)
{
    //Initialise the GPIO1 port
    exitOnFail(FPGA_PIO_initialise(LSC_BASE_GPIO_JP1, LSC_CONFIG_GPIO, &lt24_control_ptr->gpio_ctx));

    // Check that it succeeded
    if (lt24_control_ptr->gpio_ctx == NULL)
    {
        printf("ERROR: gpio_ptr is NULL!\n");
        while (1);
    }

    //Initialise the LCD Display.
    exitOnFail(LT24_initialise(&lt24_control_ptr->gpio_ctx->gpio, LSC_BASE_LT24HWDATA, &lt24_control_ptr->lt24_ctx));

    // Clear screen - BLUE BACKGROUND
    LT24_clearDisplay(&lt24_control_ptr->lt24_ctx, LT24_BLUE);
    usleep(500000);
}

//TODO: Pass as a layered image

void LT24Control_initialiseImage(const unsigned short* image_ptr, LayerLevel_t image_layer, unsigned int x, unsigned int y, unsigned int width, unsigned int height) 
{
    layered_images[image_number] = (LayeredImage_t)
    {
     .image_ptr = image_ptr,
     .current_layer = image_layer,
     .x = x,
     .y = y,
     .width = width,
     .height = height
    };
 image_number++;
}

void LT24Control_executeDisplay(LT24Control_t* lt24_control_ptr, int sleep_us)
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

LT24_copyFrameBuffer(lt24_control_ptr->lt24_ctx, framebuffer, 0, 0, WIDTH, HEIGHT);
usleep(sleep_us);
}

void LT24Control_clearAll(LT24Control_t* lt24_control_ptr) 
{
    LT24_clearDisplay(lt24_control_ptr->lt24_ctx, LT24_BLACK);
    memset(layered_images, 0, sizeof(layered_images));
    image_number = 0;
}
 
