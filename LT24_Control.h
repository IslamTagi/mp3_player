/* 
 * ImageLayering.h
 * ------------------------------
 * Description: 
 * Header file with the necessary functions to perform image layering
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

#ifndef LT24_CONTROL_H
#define LT24_CONTROL_H

#include "DE1SoC_LT24/DE1SoC_LT24.h"
#include "FPGA_PIO/FPGA_PIO.h"

// Dimensions for the LCD screen
#define WIDTH 240
#define HEIGHT 320

//Make a new type LT24Control_t that saves the driver context 
//  information as opposed to passing it into every function.
typedef struct 
{
    FPGAPIOCtx_t* gpio_ctx;
    LT24Ctx_t* lt24_ctx;
} LT24Control_t;
 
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
extern unsigned short framebuffer[WIDTH * HEIGHT];
extern LayeredImage_t layered_images[LAYER_LEVEL_MAX];
extern unsigned int image_number;

// Function prototypes
void exitOnFail(HpsErr_t status);
void LayeredImage_rotate90(const unsigned short* original_image, unsigned short* rotated_image, int width, int height);
void LT24Control_startDisplay(LT24Control_t* Control_ptr);
void LT24Control_initialiseImage(const unsigned short* image_ptr, LayerLevel_t image_layer, unsigned int x, unsigned int y, unsigned int width, unsigned int height);
void LT24Control_executeDisplay(LT24Control_t* Control_ptr, int sleep_us);
void LT24Control_clearAll(LT24Control_t* Control_ptr);

#endif // LT24_CONTROL_H
 
