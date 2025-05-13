/* 
 * Sprite Manager
 * ------------------------------
 * Description: 
 * Header file with the necessary functions to perform image layering
 *
 * Authors: Sergio Lopez Rubio, Islam Mohamed
 *
 * Change Log:
 *
 * Date       | Changes
 * -----------+----------------------------------------
 * 01.05.2025 | Abstracted layering information into task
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

#define EMPTY_PIXEL 0
#define BASE_LAYER 0u
#define NUM_PARTITIONS 1u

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


void SpriteManager_initialise(SpriteManager_t* sprite_manager_ptr, uint8_t* gpio_address_ptr, uint32_t* screen_address_ptr,
                                void* callback_context_ptr, void* callback_data_ptr, CallbackFunction_t callback_funcptr,
                                uint8_t max_layers)
{
    FPGA_PIO_initialise(gpio_address_ptr, LSC_CONFIG_GPIO, &sprite_manager_ptr->gpio_ctx);
    if (sprite_manager_ptr->gpio_ctx != NULL)
    {
        //Initialise the LCD Display.
        LT24_initialise(&sprite_manager_ptr->gpio_ctx->gpio, screen_address_ptr, &sprite_manager_ptr->lt24_ctx);
        LT24_clearDisplay(sprite_manager_ptr->lt24_ctx, LT24_MAGENTA);
        sprite_manager_ptr->maximum_layers = max_layers;
        sprite_manager_ptr->max_layers_shown = max_layers;
        sprite_manager_ptr->min_layers_shown = 0;
        sprite_manager_ptr->pixel_index = 0;

        sprite_manager_ptr->callback_context_ptr = callback_context_ptr;
        sprite_manager_ptr->callback_data_ptr = callback_data_ptr;
        sprite_manager_ptr->callback_funcptr = callback_funcptr;

        SpriteManager_clearAll(sprite_manager_ptr);
    }

}

void SpriteManager_setMaxLayersShown(SpriteManager_t* sprite_manager_ptr, uint8_t layers_shown)
{
    sprite_manager_ptr->max_layers_shown = layers_shown;
}

void SpriteManager_setMinLayersShown(SpriteManager_t* sprite_manager_ptr, uint8_t layers_shown)
{
    sprite_manager_ptr->min_layers_shown = layers_shown;
}

static inline void _SpriteManager_mergeSprite(SpriteManager_t* sprite_manager_ptr, Sprite_t sprite, uint8_t layer)
{
    //TODO (IT): Add bounds
    for(size_t y = 0; y < sprite.height; y++)
    {
        for(size_t x = 0; x < +sprite.width; x++)
        {
            uint16_t sprite_pixel = sprite.pixel_ptr[(y*sprite.width) + x];
            if (sprite_pixel == EMPTY_PIXEL) continue;
            size_t index = ((y+sprite.y_pos)*SCREEN_WIDTH) + (x+sprite.x_pos);
            sprite_manager_ptr->screen_buffer[layer][index] = sprite_pixel;

            sprite_manager_ptr->callback_funcptr(sprite_manager_ptr->callback_context_ptr, sprite_manager_ptr->callback_data_ptr);
        }
    }
}

void SpriteManager_clearLayer(SpriteManager_t* sprite_manager_ptr, uint8_t layer)
{
    if (layer < DEFAULT_MAX_LAYERS)
    {
        memset(sprite_manager_ptr->screen_buffer[layer], EMPTY_PIXEL, SCREEN_WIDTH * SCREEN_HEIGHT * sizeof(uint16_t));
        sprite_manager_ptr->callback_funcptr(sprite_manager_ptr->callback_context_ptr, sprite_manager_ptr->callback_data_ptr);
    }
}

void SpriteManager_clearAll(SpriteManager_t* sprite_manager_ptr)
{
    memset(sprite_manager_ptr->screen_buffer, EMPTY_PIXEL, sizeof(sprite_manager_ptr->screen_buffer));
    sprite_manager_ptr->callback_funcptr(sprite_manager_ptr->callback_context_ptr, sprite_manager_ptr->callback_data_ptr);

}


void _SpriteManager_clearLayerPartition(SpriteManager_t* sprite_manager_ptr, uint8_t layer, uint32_t pixel_start, uint32_t pixel_end)
{
    if(layer<sprite_manager_ptr->maximum_layers)
    {
        for(uint32_t i = pixel_start; i<pixel_end; i++)
        {
            sprite_manager_ptr->screen_buffer[layer][i] = EMPTY_PIXEL;
        }
        sprite_manager_ptr->callback_funcptr(sprite_manager_ptr->callback_context_ptr, sprite_manager_ptr->callback_data_ptr);
    }

}

// adjusts layers before they are shown so that can allow for pre-processing
void SpriteManager_appendLayer(SpriteManager_t* sprite_manager_ptr, Sprite_t** sprite_list,
                             size_t number_sprites, uint8_t layer)
{
    if(layer < sprite_manager_ptr->maximum_layers)
    {
        // number of sprites either sprites in layer or max sprites per layer
        number_sprites = number_sprites > MAX_SPRITES_PER_LAYER ? MAX_SPRITES_PER_LAYER: number_sprites;
        for(size_t sprite_index = 0; sprite_index < number_sprites; sprite_index++)
        {
            _SpriteManager_mergeSprite(sprite_manager_ptr, *sprite_list[sprite_index], layer);
        };
    }
}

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

void SpriteManager_executeDisplay(SpriteManager_t* sprite_manager_ptr)
{
    // setting partitions so that not entire screen updated per task (faster processing for other tasks)
    size_t partition_start = sprite_manager_ptr->pixel_index;
    size_t partition_size = ((SCREEN_HEIGHT * SCREEN_WIDTH)/NUM_PARTITIONS);
    size_t partition_end = sprite_manager_ptr->pixel_index + partition_size;

    for (size_t i = partition_start; i < partition_end; i++)
    {
        // starting at top level as only that sprite needs to be shown
        for (int8_t layer = sprite_manager_ptr->max_layers_shown; layer >= sprite_manager_ptr->min_layers_shown; layer--)
        {
            uint16_t pixel = sprite_manager_ptr->screen_buffer[layer][i];
            if (pixel != EMPTY_PIXEL)
            {
                framebuffer[i] = pixel;
                break;  // Topmost non-empty pixel found
            }
            else if (sprite_manager_ptr->min_layers_shown == layer)
            {
                framebuffer[i] = EMPTY_PIXEL;
            }
        }
        sprite_manager_ptr->callback_funcptr(sprite_manager_ptr->callback_context_ptr, sprite_manager_ptr->callback_data_ptr);
    }
    sprite_manager_ptr->pixel_index =partition_end%(SCREEN_HEIGHT * SCREEN_WIDTH); // running part of while loop

    int start_x = partition_start % SCREEN_WIDTH;
    int start_y = partition_start / SCREEN_WIDTH;
    int height = partition_size / SCREEN_WIDTH;
    LT24_copyFrameBuffer(sprite_manager_ptr->lt24_ctx, &framebuffer[partition_start], start_x, start_y, SCREEN_WIDTH, height);
}

void SpriteManager_executePartitionDisplay(SpriteManager_t* sprite_manager_ptr, uint8_t current_layer,
                                        Sprite_t** sprite_list, size_t number_sprites,
                                        uint32_t partition_start, uint32_t partition_end)
{
    uint32_t pixel_start = partition_start*SCREEN_WIDTH;
    uint32_t pixel_end =  partition_end*SCREEN_WIDTH;

    _SpriteManager_clearLayerPartition(sprite_manager_ptr, current_layer, pixel_start, pixel_end);
    SpriteManager_appendLayer(sprite_manager_ptr, sprite_list, number_sprites, current_layer);

    for (size_t i = pixel_start; i < pixel_end; i++)
    {
        for (int8_t layer = sprite_manager_ptr->max_layers_shown; layer >= sprite_manager_ptr->min_layers_shown; layer--)
        {
            uint16_t pixel = sprite_manager_ptr->screen_buffer[layer][i];
            if (pixel != EMPTY_PIXEL)
            {
                framebuffer[i] = pixel;
                break;  // Topmost non-empty pixel found
            }
            else if (sprite_manager_ptr->min_layers_shown == layer)
            {
                framebuffer[i] = EMPTY_PIXEL;
            }
        }
    }
    sprite_manager_ptr->callback_funcptr(sprite_manager_ptr->callback_context_ptr, sprite_manager_ptr->callback_data_ptr);

    uint32_t height = partition_end-partition_start;
    LT24_copyFrameBuffer(sprite_manager_ptr->lt24_ctx, &framebuffer[pixel_start], 0, partition_start, SCREEN_WIDTH, height);
}

void LT24Control_clearAll(SpriteManager_t* sprite_manager_ptr) 
{
    LT24_clearDisplay(sprite_manager_ptr->lt24_ctx, LT24_BLACK);
    memset(layered_images, 0, sizeof(layered_images));
    image_number = 0;
}
 
