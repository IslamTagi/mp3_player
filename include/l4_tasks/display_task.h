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

#ifndef L4_TASKS__DISPLAY_TASK_H_
#define L4_TASKS__DISPLAY_TASK_H_

#include "Util/bit_helpers.h"
#include "Util/error.h"
#include "l2_drivers/sprite_manager.h"

typedef enum
{
    LAYER_LEVEL_BACKGROUND_IDLE,
    LAYER_LEVEL_IDLE,
    LAYER_LEVEL_BACKGROUND_MODIFY,
    LAYER_LEVEL_MODIFY_SELECTOR,
    LAYER_LEVEL_MODIFY,
    LAYER_LEVEL_BACKGROUND_MODE,
    LAYER_LEVEL_MODE_SELECTOR,
    LAYER_LEVEL_MODE,
    LAYER_LEVEL_BACKGROUND_VOLUME,
    LAYER_LEVEL_VOLUME,
    LAYER_LEVEL_BACKGROUND_LIST,
    LAYER_LEVEL_LIST_SELECTOR,
    LAYER_LEVEL_LIST,
    LAYER_LEVEL_MAX
} LayerLevel_t;


typedef struct
{
    uint8_t* gpio_address_ptr;
    uint32_t* screen_address_ptr;
    SpriteManager_t* sprite_manager_ptr;
    Sprite_t sprite_layers[LAYER_LEVEL_MAX][MAX_SPRITES_PER_LAYER];
} DisplayTask_t;

void DisplayTask_start(void* task_context_ptr, void* data_context_ptr);
void DisplayTask_execute(void* task_context_ptr, void* data_context_ptr);
void DisplayTask_stop(void* task_context_ptr, void* data_context_ptr);
void DisplayTask_cleanup(void* task_context_ptr, void* data_context_ptr);

#endif /*L4_TASKS__DISPLAY_TASK_H_*/
