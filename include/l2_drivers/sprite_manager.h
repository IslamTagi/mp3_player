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
 
typedef enum
{
    LAYER_LEVEL_BACKGROUND,
    LAYER_LEVEL_MIDDLE,
    LAYER_LEVEL_FRONT,
    LAYER_LEVEL_MAX
} LayerLevel_t;
 
typedef struct
{
    const unsigned short* image_ptr;
    LayerLevel_t current_layer;
    unsigned int x;
    unsigned int y;
    unsigned int width;
    unsigned int height;
} LayeredImage_t;
 
// Declare framebuffer externally if needed elsewhere
extern unsigned short framebuffer[SCREEN_WIDTH * SCREEN_HEIGHT];
extern LayeredImage_t layered_images[LAYER_LEVEL_MAX];
extern unsigned int image_number;

typedef struct 
{
    LT24Ctx_t* lt24_ctx;
    uint8_t screen_buffer[SCREEN_WIDTH * SCREEN_HEIGHT]; // used to store all layered info before updating screen (reduced interaction with driver)
    uint8_t maximum_layers;
} SpriteManager_t;

void LayeredImage_rotate90(LayeredImage_t* original_image);
void SpriteManager_initialise(SpriteManager_t* sprite_manager_ptr, 
                            uint8_t* gpio_address_ptr, uint32_t* screen_address_ptr
                            , uint8_t max_layers);
void LT24Control_initialiseImage(const unsigned short* image_ptr, LayerLevel_t image_layer, unsigned int x, unsigned int y, unsigned int width, unsigned int height);
void LT24Control_executeDisplay(SpriteManager_t* sprite_manager_ptr, int sleep_us);
void LT24Control_clearAll(SpriteManager_t* sprite_manager_ptr);

#endif /*L2_DRIVERS__SPRITE_MANAGER_H_*/
 
