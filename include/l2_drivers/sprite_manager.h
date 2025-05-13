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

#ifndef L2_DRIVERS__SPRITE_MANAGER_H_
#define L2_DRIVERS__SPRITE_MANAGER_H_

#include "DE1SoC_LT24/DE1SoC_LT24.h"
#include "FPGA_PIO/FPGA_PIO.h"
#include "l2_drivers/sprite.h"

// Dimensions for the LCD screen
#define SCREEN_WIDTH 240
#define SCREEN_HEIGHT 320

#define MAX_SPRITES_PER_LAYER 10u
#define DEFAULT_MAX_LAYERS 10u
 
typedef enum
{
    LAYER_BACKGROUND,
    LAYER_MIDDLE,
    LAYER_FRONT,
    LAYER_MAX
} Layer_t;
 
typedef struct
{
    const unsigned short* image_ptr;
    Layer_t current_layer;
    unsigned int x;
    unsigned int y;
    unsigned int width;
    unsigned int height;
} LayeredImage_t;
 
// Declare framebuffer externally if needed elsewhere
extern unsigned short framebuffer[SCREEN_WIDTH * SCREEN_HEIGHT];
extern LayeredImage_t layered_images[LAYER_MAX];
extern unsigned int image_number;

typedef void (*CallbackFunction_t)(void*, void*);

typedef struct 
{
    FPGAPIOCtx_t* gpio_ctx;
    LT24Ctx_t* lt24_ctx;

uint8_t maximum_layers;
    uint8_t max_layers_shown;
    uint8_t min_layers_shown;
    size_t pixel_index;

    void* callback_context_ptr;
    void* callback_data_ptr;
    CallbackFunction_t callback_funcptr;

    uint8_t layer_sizes[MAX_SPRITES_PER_LAYER]; // used to store number of sprites per layer
    uint16_t screen_buffer[DEFAULT_MAX_LAYERS][SCREEN_WIDTH * SCREEN_HEIGHT]; // used to store all layered info before updating screen (reduced interaction with driver)
} SpriteManager_t;

void LayeredImage_rotate90(LayeredImage_t* original_image);
void SpriteManager_initialise(SpriteManager_t* sprite_manager_ptr, 
                            uint8_t* gpio_address_ptr, uint32_t* screen_address_ptr,
                            void* audio_task_ptr, void* data_model_ptr, CallbackFunction_t callback_funcptr,
                            uint8_t max_layers);
void SpriteManager_setMaxLayersShown(SpriteManager_t* sprite_manager_ptr, uint8_t layers_shown);
void SpriteManager_setMinLayersShown(SpriteManager_t* sprite_manager_ptr, uint8_t layers_shown);
void SpriteManager_clearLayer(SpriteManager_t* sprite_manager_ptr, uint8_t layer);
void SpriteManager_clearAll(SpriteManager_t* sprite_manager_ptr);
void SpriteManager_appendLayer(SpriteManager_t* sprite_manager_ptr, Sprite_t** sprite_list,
                                size_t number_sprites, uint8_t layer);

void SpriteManager_executeDisplay(SpriteManager_t* sprite_manager_ptr);
void SpriteManager_executePartitionDisplay(SpriteManager_t* sprite_manager_ptr, uint8_t layer,
                                        Sprite_t** sprite_list, size_t number_sprites,
                                        uint32_t partition_start, uint32_t partition_end);
void LT24Control_initialiseImage(const unsigned short* image_ptr, Layer_t image_layer, unsigned int x, unsigned int y, unsigned int width, unsigned int height);

#endif /*L2_DRIVERS__SPRITE_MANAGER_H_*/
 
