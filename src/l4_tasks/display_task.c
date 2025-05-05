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
    // Sprite_t* layer_1 [] = {&sprite_list.sprite_ptr[SPRITE_TYPES_TEN_S_BACK_SPRITE], 
    //                         &sprite_list.sprite_ptr[SPRITE_TYPES_TEN_S_FORWARD_SPRITE],
    //                         &sprite_list.sprite_ptr[SPRITE_TYPES_PLAY_SONG_SPRITE],
    //                         &sprite_list.sprite_ptr[SPRITE_TYPES_SONG_BAR_SPRITE_2],
    //                         &sprite_list.sprite_ptr[SPRITE_TYPES_SUPER_MARIO_SONG_SPRITE]};

    Sprite_t* layer_idle_background []      = {&sprite_list.sprite_ptr[SPRITE_TYPES_IDLE_BACKGROUND]};
    Sprite_t* layer_idle_song []            = {&sprite_list.sprite_ptr[SPRITE_TYPES_MARIO_COVER_SPRITE],
                                               &sprite_list.sprite_ptr[SPRITE_TYPES_SONG_BAR_SPRITE_2]};
    Sprite_t* layer_modify_background []    = {&sprite_list.sprite_ptr[SPRITE_TYPES_MODIFY_BACKGROUND]};
    Sprite_t* layer_modify []               = {&sprite_list.sprite_ptr[SPRITE_TYPES_MODIFY_SPRITE]};

    Sprite_t* layer_mode_background []    = {&sprite_list.sprite_ptr[SPRITE_TYPES_MODE_BACKGROUND]};
    Sprite_t* layer_mode []               = {&sprite_list.sprite_ptr[SPRITE_TYPES_MODES_SPRITE]};

    Sprite_t* layer_volume_background []    = {&sprite_list.sprite_ptr[SPRITE_TYPES_VOLUME_BACKGROUND]};

    Sprite_t* layer_list_background []    = {&sprite_list.sprite_ptr[SPRITE_TYPES_MODE_BACKGROUND]};
    Sprite_t* layer_list []               = {&sprite_list.sprite_ptr[SPRITE_TYPES_LIST_BACKGROUND]};

    Sprite_t* layer_selector []               = {&sprite_list.sprite_ptr[SPRITE_TYPES_SELECTOR_SPRITE]};


    // sprite_list.sprite_ptr[SPRITE_TYPES_trio].x_pos;
    
    SpriteManager_appendLayer(sprite_manager_ptr, layer_idle_background, sizeof(layer_idle_background)/sizeof(layer_idle_background[0]), 0);
    SpriteManager_appendLayer(sprite_manager_ptr, layer_idle_song, sizeof(layer_idle_song)/sizeof(layer_idle_song[0]), 1);

    SpriteManager_appendLayer(sprite_manager_ptr, layer_modify_background, sizeof(layer_modify_background)/sizeof(layer_modify_background[0]), 2);
    SpriteManager_appendLayer(sprite_manager_ptr, layer_modify, sizeof(layer_modify)/sizeof(layer_modify[0]), 3);

    SpriteManager_appendLayer(sprite_manager_ptr, layer_mode_background, sizeof(layer_mode_background)/sizeof(layer_mode_background[0]), 4);
    SpriteManager_appendLayer(sprite_manager_ptr, layer_mode, sizeof(layer_mode)/sizeof(layer_mode[0]), 5);

    SpriteManager_appendLayer(sprite_manager_ptr, layer_volume_background, sizeof(layer_volume_background)/sizeof(layer_volume_background[0]), 6);

    SpriteManager_appendLayer(sprite_manager_ptr, layer_list_background, sizeof(layer_list_background)/sizeof(layer_list_background[0]), 7);
    SpriteManager_appendLayer(sprite_manager_ptr, layer_list, sizeof(layer_list)/sizeof(layer_list[0]), 8);

    SpriteManager_appendLayer(sprite_manager_ptr, layer_volume_background, sizeof(layer_volume_background)/sizeof(layer_volume_background[0]), 6);

    //change num to set the layers shown
    SpriteManager_setLayersShown(sprite_manager_ptr, 8);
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
