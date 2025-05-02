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

#include "l2_drivers/sprite_manager.h"

#include "Util/watchdog.h"
#include "Util/delay.h"
#include "FPGA_PIO/FPGA_PIO.h"
#include "DE1SoC_Addresses/DE1SoC_Addresses.h"
#include "DE1SoC_LT24/DE1SoC_LT24.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

uint16_t framebuffer[SCREEN_WIDTH * SCREEN_HEIGHT];
LayeredImage_t layered_images[LAYER_MAX];
unsigned int image_number = 0;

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

void SpriteManager_initialise(SpriteManager_t* sprite_manager_ptr, uint8_t* gpio_address_ptr, uint32_t* screen_address_ptr, uint8_t max_layers)
{
    FPGA_PIO_initialise(gpio_address_ptr, LSC_CONFIG_GPIO, &sprite_manager_ptr->gpio_ctx);
    if (sprite_manager_ptr->gpio_ctx != NULL)
    {
        //Initialise the LCD Display.
        LT24_initialise(&sprite_manager_ptr->gpio_ctx->gpio, screen_address_ptr, &sprite_manager_ptr->lt24_ctx);
        LT24_clearDisplay(sprite_manager_ptr->lt24_ctx, LT24_MAGENTA);
        sprite_manager_ptr->maximum_layers = max_layers;
        sprite_manager_ptr->layers_shown = max_layers;
        memset(sprite_manager_ptr->screen_buffer, 0, sizeof(sprite_manager_ptr->screen_buffer));
    }
}

void SpriteManager_setLayersShown(SpriteManager_t* sprite_manager_ptr, uint8_t layers_shown)
{
    sprite_manager_ptr->layers_shown = layers_shown;
}

void _SpriteManager_mergeSprite(SpriteManager_t* sprite_manager_ptr, Sprite_t sprite, uint8_t layer)
{
    //TODO (IT): Add bounds
    for(size_t y = 0; y < sprite.height; y++)
    {
        for(size_t x = 0; x < +sprite.width; x++)
        {
            uint16_t sprite_pixel = sprite.pixel_ptr[(y*sprite.width) + x];
            size_t index = ((y+sprite.y_pos)*SCREEN_WIDTH) + (x+sprite.x_pos);
            sprite_manager_ptr->screen_buffer[layer][index] |= sprite_pixel;
        }
    }
}

// adjusts layers before they are shown so that can allow for pre-processing
void SpriteManager_appendLayer(SpriteManager_t* sprite_manager_ptr, Sprite_t** sprite_list, uint8_t layer)
{
    if(layer < DEFAULT_MAX_LAYERS)
    {
        // number of sprites either sprites in layer or max sprites per layer
        size_t number_sprites = sizeof(sprite_list)/sizeof(sprite_list[0]) > MAX_SPRITES_PER_LAYER ? MAX_SPRITES_PER_LAYER : sizeof(sprite_list)/sizeof(sprite_list[0]);
        for(size_t sprite_index = 0; sprite_index < number_sprites; sprite_index++)
        {
            // sprite_manager_ptr->screen_buffer[layer][]
            _SpriteManager_mergeSprite(sprite_manager_ptr, *sprite_list[sprite_index], layer);
        };
    }
}

//TODO (SLR): Pass as a layered image

void LT24Control_initialiseImage(const unsigned short* image_ptr, Layer_t image_layer, unsigned int x, unsigned int y, unsigned int width, unsigned int height) 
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

void LT24Control_executeDisplay(SpriteManager_t* sprite_manager_ptr, int sleep_us)
{
    memset(framebuffer, 0, sizeof(framebuffer));
    // for (int layer_level = LAYER_BACKGROUND; layer_level < LAYER_MAX; layer_level++)
    // {
    //     for (int image_counter = 0; image_counter < image_number; image_counter++)
    //     {
    //         if (layer_level == layered_images[image_counter].current_layer)
    //         {
    //             for (int y_position = 0; y_position < layered_images[image_counter].height; y_position++)
    //             {
    //                 for (int x_position = 0; x_position < layered_images[image_counter].width; x_position++)
    //                 {
    //                     int framebuffer_index = (layered_images[image_counter].y + y_position) * SCREEN_WIDTH
    //                                              + (layered_images[image_counter].x + x_position);
     
    //                     int image_index = y_position * layered_images[image_counter].width + x_position;
     
    //                     framebuffer[framebuffer_index] = layered_images[image_counter].image_ptr[image_index];
    //                 }
    //             }
    //         }
    //     }
    // }

    for(size_t i = 0; i < SCREEN_HEIGHT*SCREEN_WIDTH; i++)
    {
        for(size_t layer = 0; layer < sprite_manager_ptr->layers_shown; layer++)
        {
            framebuffer[i] = sprite_manager_ptr->screen_buffer[layer][i];
        }
    }

    LT24_copyFrameBuffer(sprite_manager_ptr->lt24_ctx, framebuffer, 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT);
    usleep(sleep_us);
}

void LT24Control_clearAll(SpriteManager_t* sprite_manager_ptr) 
{
    LT24_clearDisplay(sprite_manager_ptr->lt24_ctx, LT24_BLACK);
    memset(layered_images, 0, sizeof(layered_images));
    image_number = 0;
}
 
