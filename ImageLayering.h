#ifndef IMAGELAYERING_H
#define IMAGELAYERING_H

#include "DE1SoC_LT24/DE1SoC_LT24.h"
#include "FPGA_PIO/FPGA_PIO.h"


// Dimensions for the LCD screen
#define WIDTH 240
#define HEIGHT 320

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
void rotate90(const unsigned short* original_image, unsigned short* rotated_image, int width, int height);
void start_display(FPGAPIOCtx_t** gpio_ptr, LT24Ctx_t** lt24_ptr);
void init_image(const unsigned short* image_ptr, LayerLevel_t image_layer, unsigned int x, unsigned int y, unsigned int width, unsigned int height);
void execute_display(LT24Ctx_t** lt24_ptr, int sleep_us);
void clear_display(LT24Ctx_t** lt24_ptr);

#endif // IMAGELAYERING_H
