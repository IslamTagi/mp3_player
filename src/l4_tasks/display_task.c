/* 
 * Display Task
 * ------------------------------
 * Description: 
 * Updates display based on states
 *
 * Author: Islam Mohamed
 *
 * Change Log:
 *
 * Date       | Changes
 * -----------+----------------------------------
 * 14.04.2025 | Creation of display task
 *
*/

#include "l4_tasks/display_task.h"
#include "l4_tasks/sprite_list.h"
#include "l5_application/data_model.h"

void DisplayTask_start(void* task_context_ptr, void* data_context_ptr)
{
    DisplayTask_t* display_task_ptr = (DisplayTask_t*)task_context_ptr;
    DataModel_t* data_model_ptr = (DataModel_t*)data_context_ptr;

    SpriteManager_t sprite_manager;
    display_task_ptr->sprite_manager_ptr = &sprite_manager;

    SpriteManager_initialise(display_task_ptr->sprite_manager_ptr, 
                            display_task_ptr->gpio_address_ptr, display_task_ptr->screen_address_ptr,
                            LAYER_LEVEL_MAX);

    LT24Control_initialiseImage(sprite_list.sprite_ptr[SPRITE_TYPES_mono].pixel_ptr, LAYER_LEVEL_BACKGROUND, 0, 320-250, 250, 185);
    LayeredImage_rotate90(&layered_images[image_number - 1]);

    // LT24Control_initialiseImage(trio, LAYER_LEVEL_FRONT, 0, 0, 135, 240);
    // LT24Control_initialiseImage(islamAndMe, LAYER_LEVEL_MIDDLE, 0, 0, 143, 320);
    LT24Control_executeDisplay(display_task_ptr->sprite_manager_ptr, 1000000);

    // LT24Control_clearAll(&display_ctrl);
    // LT24Control_initialiseImage(karim, LAYER_LEVEL_BACKGROUND, 0, 0, 277, 240);
    // LayeredImage_rotate90(&layered_images[image_number - 1]);
    // LT24Control_executeDisplay(&display_ctrl, 1000000);
    // LT24Control_initialiseImage(islamAndMe, LAYER_LEVEL_MIDDLE, 0, 0, 143, 320);
    // LT24Control_executeDisplay(&display_ctrl, 1000000);

    // LT24Control_initialiseImage(mono, LAYER_LEVEL_BACKGROUND, 0, 320-250, 185, 250);
    // LayeredImage_rotate90(&layered_images[image_number - 1]);
    // LT24Control_executeDisplay(&display_ctrl, 1000000);

    // LT24Control_clearAll(&display_ctrl);
}

void DisplayTask_execute(void* task_context_ptr, void* data_context_ptr)
{

}

void DisplayTask_stop(void* task_context_ptr, void* data_context_ptr)
{

}

void DisplayTask_cleanup(void* task_context_ptr, void* data_context_ptr)
{

}
