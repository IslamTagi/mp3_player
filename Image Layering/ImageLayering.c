#include "Util/watchdog.h"
#include "Util/delay.h"
#include "FPGA_PIO/FPGA_PIO.h"
#include "DE1SoC_Addresses/DE1SoC_Addresses.h"
#include "DE1SoC_LT24/DE1SoC_LT24.h"
#include "ImageLayering.h"

//Debugging Function (same as last lab)
#include <stdlib.h>
#include <string.h> //for memset?
#include <stdio.h>




unsigned short framebuffer[WIDTH * HEIGHT];
LayeredImage_t layered_images[LAYER_LEVEL_MAX];
unsigned int image_number = 0;

void exitOnFail(HpsErr_t status) {
    if (ERR_IS_ERROR(status)) {
        exit((int)status);
    }
}

void rotate90(const unsigned short* original_image, unsigned short* rotated_image, int width, int height) {
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            rotated_image[x * height + (height - y - 1)] = original_image[y * width + x];
        }
    }
}

void start_display(FPGAPIOCtx_t** gpio_ptr, LT24Ctx_t** lt24_ptr)
{
    //Initialise the GPIO1 port
    exitOnFail(FPGA_PIO_initialise(LSC_BASE_GPIO_JP1, LSC_CONFIG_GPIO, gpio_ptr));

    // Check that it succeeded
    if (*gpio_ptr == NULL) {
        printf("ERROR: gpio_ptr is NULL!\n");
        while (1);
    }

    //Initialise the LCD Display.
    exitOnFail(LT24_initialise(&(*gpio_ptr)->gpio, LSC_BASE_LT24HWDATA, lt24_ptr));

    // Clear screen - BLUE BACKGROUND
    LT24_clearDisplay(*lt24_ptr, LT24_BLUE);
    usleep(500000);
}

void init_image(const unsigned short* image_ptr, LayerLevel_t image_layer, unsigned int x, unsigned int y, unsigned int width, unsigned int height) {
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

void execute_display(LT24Ctx_t** lt24_ptr, int sleep_us) {
    memset(framebuffer, 0, sizeof(framebuffer));

    for (int layer = LAYER_LEVEL_BACKGROUND; layer < LAYER_LEVEL_MAX; layer++) {
        for (int i = 0; i < image_number; i++) {
            if (layered_images[i].current_layer == layer) {
                for (int y = 0; y < layered_images[i].height; y++) {
                    for (int x = 0; x < layered_images[i].width; x++) {
                        int framebuffer_index = (layered_images[i].y + y) * WIDTH + (layered_images[i].x + x);
                        int image_index = y * layered_images[i].width + x;

                        framebuffer[framebuffer_index] = layered_images[i].image_ptr[image_index];
                    }
                }
            }
        }
    }

    LT24_copyFrameBuffer(*lt24_ptr, framebuffer, 0, 0, WIDTH, HEIGHT);
    usleep(sleep_us);
}

void clear_display(LT24Ctx_t** lt24_ptr) {
    LT24_clearDisplay(*lt24_ptr, LT24_BLACK);
    memset(layered_images, 0, sizeof(layered_images));
    image_number = 0; // Important to reset the counter
}
