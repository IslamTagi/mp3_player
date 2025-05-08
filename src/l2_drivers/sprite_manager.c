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

#define EMPTY_PIXEL 0u
#define NUM_PARTITIONS 1u

uint16_t framebuffer[SCREEN_WIDTH * SCREEN_HEIGHT];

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
    for(size_t y = 0; y < sprite.height; y++)
    {
        for(size_t x = 0; x < +sprite.width; x++)
        {
            uint16_t sprite_pixel = sprite.pixel_ptr[(y*sprite.width) + x];
            //if (sprite_pixel == EMPTY_PIXEL) continue;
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

void _SpriteManager_clearPartitionLayer(SpriteManager_t* sprite_manager_ptr, uint8_t layer,
                                     size_t partition_start, size_t partition_size)
{
    if (layer < sprite_manager_ptr->maximum_layers)
    {
        for(size_t i = partition_start; i<partition_start+partition_size;i++)
        {
            sprite_manager_ptr->screen_buffer[layer][i] = EMPTY_PIXEL;
        }
    }
}

void SpriteManager_clearAll(SpriteManager_t* sprite_manager_ptr)
{
    memset(sprite_manager_ptr->screen_buffer, EMPTY_PIXEL, sizeof(sprite_manager_ptr->screen_buffer));
    sprite_manager_ptr->callback_funcptr(sprite_manager_ptr->callback_context_ptr, sprite_manager_ptr->callback_data_ptr);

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
            sprite_manager_ptr->callback_funcptr(sprite_manager_ptr->callback_context_ptr, sprite_manager_ptr->callback_data_ptr);
        }
    }
    sprite_manager_ptr->pixel_index =partition_end%(SCREEN_HEIGHT * SCREEN_WIDTH); // running part of while loop

    int start_x = partition_start % SCREEN_WIDTH;
    int start_y = partition_start / SCREEN_WIDTH;
    int height = partition_size / SCREEN_WIDTH;
    LT24_copyFrameBuffer(sprite_manager_ptr->lt24_ctx, &framebuffer[partition_start], start_x, start_y, SCREEN_WIDTH, height);
}

void SpriteManager_forceUpdatePartition(SpriteManager_t* sprite_manager_ptr, Sprite_t* sprite_ptr, uint8_t layer,
                                    size_t partition_start, size_t partition_size, uint32_t height)
{
    // clear partition
    uint32_t start_x = partition_start % SCREEN_WIDTH;
    uint32_t start_y = partition_start / SCREEN_WIDTH;
    size_t partition_end = partition_start + partition_size;

    _SpriteManager_clearPartitionLayer(sprite_manager_ptr, layer, partition_start, partition_size);
    //SpriteManager_appendLayer(sprite_manager_ptr, &sprite_ptr, 1, layer);

    for (size_t i = partition_start; i < partition_end; i++)
    {
        uint16_t pixel = sprite_manager_ptr->screen_buffer[layer][i];
        framebuffer[i] = pixel;

        /*
        if (pixel != EMPTY_PIXEL)
        {
            
        }
        else if (sprite_manager_ptr->min_layers_shown == layer)
        {
            framebuffer[i] = EMPTY_PIXEL;
        } */
        sprite_manager_ptr->callback_funcptr(sprite_manager_ptr->callback_context_ptr, sprite_manager_ptr->callback_data_ptr);
    }

    LT24_copyFrameBuffer(sprite_manager_ptr->lt24_ctx, &framebuffer[partition_start], 0, start_y, SCREEN_WIDTH, height);
//    LT24_copyFrameBuffer(sprite_manager_ptr->lt24_ctx, framebuffer, 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT);
}

