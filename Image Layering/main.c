/*
 * DE1-SoC LT24 Example
 *
 * Copies a test image to the LT24
 * LCD using the LT24 bare metal driver.
 *
 *  Created on: 09 Feb 2018
 *  Updated on: 11 Feb 2024
 */

#include "Util/watchdog.h"

#include "FPGA_PIO/FPGA_PIO.h"
#include "DE1SoC_Addresses/DE1SoC_Addresses.h"
#include "DE1SoC_LT24/DE1SoC_LT24.h"

//Include our image
#include "karim.h"

//Debugging Function (same as last lab)
#include <stdlib.h>
void exitOnFail(HpsErr_t status){
    if (ERR_IS_ERROR(status)) {
        exit((int)status); //Add breakpoint here to catch failure
    }
}


#define SRC_W 277
#define SRC_H 240

#define DST_W 240
#define DST_H 277

unsigned short rotated[DST_W * DST_H];

void rotate90(const unsigned short* src, unsigned short* dst)
{
    for (int y = 0; y < SRC_H; y++) {
        for (int x = 0; x < SRC_W; x++) {
            dst[x * SRC_H + (SRC_H - y - 1)] = src[y * SRC_W + x];
        }
    }
}

typedef enum
{
    LAYER_LEVEL_BASE,
    LAYER_LEVEL_IMPORTANT,
    LAYER_LEVEL_CRITICAL,
    LAYER_LEVEL_MAX

} LayerLevel_t;

//typedef struct {
//    uint16_t* image_ptr;            // Pointer to the image data (framebuffer)
//    LayerPriority_t current_layer;  // Current layer where the image will be drawn
//    uint32_t coordinates[2];        // [x, y] coordinates for the top-left corner of the image
//    uint32_t width;                 // Width of the image
//    uint32_t height;                // Height of the image
//} LayeredImage_t;

typedef struct {
    const unsigned short* data;  // Pointer to image pixel data
    unsigned int x;              // X position on screen
    unsigned int y;              // Y position on screen
    unsigned int width;          // Image width
    unsigned int height;         // Image height
    bool hasAlpha;               // Whether to treat a special colour as transparent
    unsigned short transparentColour; // If hasAlpha, which colour to treat as transparent
} LayeredImage_t;

const unsigned short img_background[240 * 320] = { [0 ... (240*320-1)] = LT24_BLUE };
const unsigned short img_sprite[20 * 20] = { [0 ... (20*20-1)] = LT24_RED };


//
// Main Function
// =============
int main(void) {
//	//Variables
//	FPGAPIOCtx_t* gpio1;
//	LT24Ctx_t* lt24;
//    // Step 1: Declare your array of layers
//    #define MAX_LAYERS 10
//    LayeredImage_t layered_images[MAX_LAYERS];
//    unsigned int layerCount = 0;
//
//    // Step 2: Add some images to it
//    extern const unsigned short img_background[240*320];
//    extern const unsigned short img_sprite[20*20];
//
//    layered_images[0] = (LayeredImage_t){
//        .data = img_background,
//        .x = 0, .y = 0,
//        .width = 240, .height = 320,
//        .hasAlpha = false
//    };
//
//    layered_images[1] = (LayeredImage_t){
//        .data = img_sprite,
//        .x = 100, .y = 100,
//        .width = 20, .height = 20,
//        .hasAlpha = true,
//        .transparentColour = LT24_BLACK
//    };
//
//    layerCount = 2;
//
//    // Step 3: Composite layers into framebuffer
//    unsigned short framebuffer[240 * 320];
//    memset(framebuffer, 0, sizeof(framebuffer)); // Clear to black
//
//    for (int l = 0; l < layerCount; l++) {
//        LayeredImage_t* layer = &layered_images[l];
//
//        for (int y = 0; y < layer->height; y++) {
//            for (int x = 0; x < layer->width; x++) {
//                int screenX = layer->x + x;
//                int screenY = layer->y + y;
//
//                // Check bounds
//                if (screenX >= 0 && screenX < 240 && screenY >= 0 && screenY < 320) {
//                    unsigned short pixel = layer->data[y * layer->width + x];
//
//                    if (!layer->hasAlpha || pixel != layer->transparentColour) {
//                        framebuffer[screenY * 240 + screenX] = pixel;
//                    }
//                }
//            }
//        }
//    }
//
//    // Step 4: Send final image to display
//    LT24_copyFrameBuffer(lt24, framebuffer, 0, 0, 240, 320);

	 rotate90(karim, rotated);
     //Variables
     FPGAPIOCtx_t* gpio1;
     LT24Ctx_t* lt24;
     //Initialise the GPIO1 port
     exitOnFail(FPGA_PIO_initialise(LSC_BASE_GPIO_JP1, LSC_CONFIG_GPIO, &gpio1));
     //Initialise the LCD Display.
     exitOnFail(LT24_initialise(&gpio1->gpio, LSC_BASE_LT24HWDATA, &lt24));
     ResetWDT();
     //Display the image. Setting the co-ordinates and size of the image.
     exitOnFail(LT24_copyFrameBuffer(lt24, rotated,0,0,240,277));
    // //Main Run Loop
    while (1) {
        ResetWDT(); //Just reset the watchdog.
    }
}
