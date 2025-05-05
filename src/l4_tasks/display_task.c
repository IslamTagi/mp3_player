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
    SpriteManager_t* sprite_manager_ptr = display_task_ptr->sprite_manager_ptr;

    SpriteManager_initialise(sprite_manager_ptr, 
                            display_task_ptr->gpio_address_ptr, display_task_ptr->screen_address_ptr,
                            LAYER_LEVEL_MAX);
    
    // Sprite_t* layer_1 [] = {&sprite_list.sprite_ptr[SPRITE_TYPES_mono], &sprite_list.sprite_ptr[SPRITE_TYPES_karim]};
    // Sprite_t* layer_2 [] = {&sprite_list.sprite_ptr[SPRITE_TYPES_islamAndMe]};
    Sprite_t* layer_1 [] = {&sprite_list.sprite_ptr[SPRITE_TYPES_TEN_S_BACK_SPRITE], 
                            &sprite_list.sprite_ptr[SPRITE_TYPES_TEN_S_FORWARD_SPRITE],
                            &sprite_list.sprite_ptr[SPRITE_TYPES_PLAY_SONG_SPRITE],
                            &sprite_list.sprite_ptr[SPRITE_TYPES_SONG_BAR_SPRITE_2],
                            &sprite_list.sprite_ptr[SPRITE_TYPES_SUPER_MARIO_SONG_SPRITE]};

    // sprite_list.sprite_ptr[SPRITE_TYPES_trio].x_pos;
    
    SpriteManager_appendLayer(sprite_manager_ptr, layer_1, sizeof(layer_1)/sizeof(layer_1[0]), 0);
    // SpriteManager_appendLayer(sprite_manager_ptr, layer_3, sizeof(layer_3)/sizeof(layer_3[0]), 1);

    SpriteManager_setLayersShown(sprite_manager_ptr, 0);
}

void DisplayTask_execute(void* task_context_ptr, void* data_context_ptr)
{
    DisplayTask_t* display_task_ptr = (DisplayTask_t*)task_context_ptr;
    DataModel_t* data_model_ptr = (DataModel_t*)data_context_ptr;

    // sprite_list.sprite_ptr[SPRITE_TYPES_base_song + data_model_ptr->song.player.selected]
    SpriteManager_t* sprite_manager_ptr = display_task_ptr->sprite_manager_ptr;

    // uses a number to set how many layers
    
    SpriteManager_executeDisplay(sprite_manager_ptr);
}

void DisplayTask_stop(void* task_context_ptr, void* data_context_ptr)
{

}

void DisplayTask_cleanup(void* task_context_ptr, void* data_context_ptr)
{

}
