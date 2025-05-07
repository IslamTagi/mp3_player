/* 
 * Display Task
 * ------------------------------
 * Description: 
 * Updates display based on states
 *
 * Author: Islam Mohamed, Sergio Lopez Rubio
 *
 * Change Log:
 *
 * Date       | Changes
 * -----------+----------------------------------
 * 14.04.2025 | Creation of display task
 * 05.05.2025 | Modifying Execute to change w
 *
*/

#include "l4_tasks/display_task.h"
#include "l4_tasks/audio_task.h"
#include "l4_tasks/sprite_list.h"
#include "l5_application/data_model.h"
#include <stdio.h>


void DisplayTask_start(void* task_context_ptr, void* data_context_ptr)
{
    DisplayTask_t* display_task_ptr = (DisplayTask_t*)task_context_ptr;
    DataModel_t* data_model_ptr = (DataModel_t*)data_context_ptr;

    SpriteManager_t sprite_manager;
    display_task_ptr->sprite_manager_ptr = &sprite_manager;
    SpriteManager_t* sprite_manager_ptr = display_task_ptr->sprite_manager_ptr;

    SpriteManager_initialise(sprite_manager_ptr, 
        display_task_ptr->gpio_address_ptr, display_task_ptr->screen_address_ptr,
        data_model_ptr->audio_task_ptr, data_model_ptr, &AudioTask_execute,
        LAYER_LEVEL_MAX);

    Sprite_t* layer_idle_background []      =  {&sprite_list.sprite_ptr[SPRITE_TYPES_BACK_10_S_SPRITE],
                                                &sprite_list.sprite_ptr[SPRITE_TYPES_FORWARD_10_S_SPRITE]};

    Sprite_t* layer_modify_background []    =  {&sprite_list.sprite_ptr[SPRITE_TYPES_MODIFY_TITLE_SPRITE],
                                                &sprite_list.sprite_ptr[SPRITE_TYPES_BACK_ARROW_SPRITE],
                                                &sprite_list.sprite_ptr[SPRITE_TYPES_MONO_MODE]};

    Sprite_t* layer_volume_background []    =  {&sprite_list.sprite_ptr[SPRITE_TYPES_VOLUME_TITLE_SPRITE],
                                                &sprite_list.sprite_ptr[SPRITE_TYPES_VOLUME_BAR_SPRITE],
                                                &sprite_list.sprite_ptr[SPRITE_TYPES_VOLUME_SIMBOL_SPRITE],
                                                &sprite_list.sprite_ptr[SPRITE_TYPES_BACK_ARROW_SPRITE]};


    Sprite_t* layer_library_background []   =  {&sprite_list.sprite_ptr[SPRITE_TYPES_SONG_LIST_TITLE_SPRITE],
                                                &sprite_list.sprite_ptr[SPRITE_TYPES_BACK_ARROW_SPRITE]};

    SpriteManager_appendLayer(sprite_manager_ptr, layer_idle_background, sizeof(layer_idle_background)/sizeof(layer_idle_background[0]), 2*SYSTEM_STATE_IDLE);
    SpriteManager_appendLayer(sprite_manager_ptr, layer_modify_background, sizeof(layer_modify_background)/sizeof(layer_modify_background[0]), 2*SYSTEM_STATE_MODIFY);
    SpriteManager_appendLayer(sprite_manager_ptr, layer_volume_background, sizeof(layer_volume_background)/sizeof(layer_volume_background[0]), 2*SYSTEM_STATE_VOLUME);
    SpriteManager_appendLayer(sprite_manager_ptr, layer_library_background, sizeof(layer_library_background)/sizeof(layer_library_background[0]), 2*SYSTEM_STATE_LIBRARY);

    // SpriteManager_appendLayer(sprite_manager_ptr, layer_library_background, sizeof(layer_library_background)/sizeof(layer_library_background[0]), 2*SYSTEM_STATE_LIBRARY);

}
        // Sprite_t* layer_modify []               =  {&sprite_list.sprite_ptr[SPRITE_TYPES_MODIFY_SPRITE]};
        // Sprite_t* layer_modify_selector []      =  {&sprite_list.sprite_ptr[SPRITE_TYPES_SELECTOR_SPRITE]};

void DisplayTask_execute(void* task_context_ptr, void* data_context_ptr)
{
    //getting contexts 
    DisplayTask_t* display_task_ptr = (DisplayTask_t*)task_context_ptr;
    DataModel_t* data_model_ptr = (DataModel_t*)data_context_ptr;
    SpriteManager_t* sprite_manager_ptr = display_task_ptr->sprite_manager_ptr;

    // reading current and previous state from datamodel
    SystemState_t current_state = data_model_ptr->system_state.current_state;
    SystemState_t previous_state = data_model_ptr->system_state.previous_state;

    //PAUSE PLAY sprite logic 
    uint8_t song_playing_val = (uint8_t)DataModel_getSongPlaying(*data_model_ptr);
    Sprite_t* pause_play_sprite_ptr = &sprite_list.sprite_ptr[SPRITE_TYPES_PLAY_SONG_SPRITE + song_playing_val];

    //WHAT SONG IS PLAYING sprite logic 
    uint8_t which_song_val = (uint8_t)DataModel_getSongPlaying(*data_model_ptr);
    Sprite_t* pause_play_sprite_ptr = &sprite_list.sprite_ptr[SPRITE_TYPES_PLAY_SONG_SPRITE + song_playing_val];

    //audio mode sprite logic
    uint8_t audio_mode_val = (uint8_t)DataModel_getAudioMode(*data_model_ptr);
    Sprite_t* stereo_mono_sprite_ptr = &sprite_list.sprite_ptr[SPRITE_TYPES_STEREO_MODE + audio_mode_val];


    uint8_t modify_index = (uint8_t)DataModel_getModifyStateIndex(*data_model_ptr);
    Sprite_t* modify_option_sprite_ptr = &sprite_list.sprite_ptr[SPRITE_TYPES_SELECTOR_SPRITE];
    modify_option_sprite_ptr->y_pos = OPTION_TEXT_Y_START + (modify_index*OPTION_TEXT_Y_OFFSET);

    uint8_t library_index = (uint8_t)DataModel_getLibraryStateIndex(*data_model_ptr);
    Sprite_t* library_option_sprite_ptr = &sprite_list.sprite_ptr[SPRITE_TYPES_SELECTOR_SPRITE];
    library_option_sprite_ptr->y_pos = OPTION_TEXT_Y_START + (modify_index*OPTION_TEXT_Y_OFFSET);

    //get position in song 
    //TODO: update with the new functions by karim
    uint32_t current_time = DataModel_getCurrentStep(*data_model_ptr);
    uint32_t total_time = DataModel_getTotalSteps(*data_model_ptr);
    float time_ratio = (float)current_time / (float)total_time;

    Sprite_t* moving_ball_sprite_ptr = &sprite_list.sprite_ptr[SPRITE_TYPES_BALL_SONG_BAR];
    moving_ball_sprite_ptr->x_pos = (uint16_t)(SONG_BAR_LENGTH * time_ratio);

    

    Sprite_t* layer_idle_foreground[] =  {&sprite_list.sprite_ptr[SPRITE_TYPES_MARIO_COVER_SPRITE], 
                                        pause_play_sprite_ptr,
                                        moving_ball_sprite_ptr,
                                        &sprite_list.sprite_ptr[SPRITE_TYPES_SONG_BAR_SPRITE_2]};


    Sprite_t* layer_modify_foreground[] =  {modify_option_sprite_ptr, 
                                            stereo_mono_sprite_ptr,
                                            &sprite_list.sprite_ptr[SPRITE_TYPES_VOLUME_OPTION]};

    Sprite_t* layer_volume_foreground[] =  {};  
    
    Sprite_t* layer_library_foreground [] =  {library_option_sprite_ptr,
                                              &sprite_list.sprite_ptr[SPRITE_TYPES_MARIO_SONG],
                                              &sprite_list.sprite_ptr[SPRITE_TYPES_DOLBY_ATMOS],
                                              &sprite_list.sprite_ptr[SPRITE_TYPES_PINK_FLOYD]};
            

    SpriteManager_clearLayer(sprite_manager_ptr, 2*current_state + 1);

    switch (current_state)
    {
        case SYSTEM_STATE_IDLE:
            SpriteManager_appendLayer(sprite_manager_ptr, layer_idle_foreground, sizeof(layer_idle_foreground)/sizeof(layer_idle_foreground[0]), 2*current_state + 1);            
            break;
            
        case SYSTEM_STATE_MODIFY:
            SpriteManager_appendLayer(sprite_manager_ptr, layer_modify_foreground, sizeof(layer_modify_foreground)/sizeof(layer_modify_foreground[0]), 2*current_state + 1);            
            break;

        case SYSTEM_STATE_VOLUME:
            SpriteManager_appendLayer(sprite_manager_ptr, layer_volume_foreground, sizeof(layer_volume_foreground)/sizeof(layer_volume_foreground[0]), 2*current_state + 1);            
            break;

        case SYSTEM_STATE_LIBRARY:
            SpriteManager_appendLayer(sprite_manager_ptr, layer_library_foreground, sizeof(layer_library_foreground)/sizeof(layer_library_foreground[0]), 2*current_state + 1);            
            break;
        
        default:
            break;
    }

    SpriteManager_setMinLayersShown(sprite_manager_ptr, 2*current_state);
    SpriteManager_setMaxLayersShown(sprite_manager_ptr, 2*current_state + 1);
    SpriteManager_executeDisplay(sprite_manager_ptr);

        
        // SpriteManager_setLayersShown(sprite_manager_ptr, 4);
        // SpriteManager_appendLayer(sprite_manager_ptr, layer_modify_background, sizeof(layer_modify_background)/sizeof(layer_modify_background[0]), 2);
        // SpriteManager_appendLayer(sprite_manager_ptr, layer_modify_selector, sizeof(layer_modify_selector)/sizeof(layer_modify_selector[0]), 3);
        // SpriteManager_appendLayer(sprite_manager_ptr, layer_modify, sizeof(layer_modify)/sizeof(layer_modify[0]), 4);


        
        // SpriteManager_setLayersShown(sprite_manager_ptr, 8);
        // SpriteManager_appendLayer(sprite_manager_ptr, layer_volume_background, sizeof(layer_volume_background)/sizeof(layer_volume_background[0]), 8);


        // Sprite_t* layer_mode_background []      =  {&sprite_list.sprite_ptr[SPRITE_TYPES_BLACK_BACKGROUND],
        //                                             &sprite_list.sprite_ptr[SPRITE_TYPES_AUDIO_MODE_TITLE_SPRITE],
        //                                             &sprite_list.sprite_ptr[SPRITE_TYPES_BACK_ARROW_SPRITE]};
        // Sprite_t* layer_mode []                 =  {&sprite_list.sprite_ptr[SPRITE_TYPES_MODES_SPRITE]};
        // Sprite_t* layer_mode_selector []        =  {&sprite_list.sprite_ptr[SPRITE_TYPES_SELECTOR_SPRITE]};
        // SpriteManager_setLayersShown(sprite_manager_ptr, 7);
        // SpriteManager_appendLayer(sprite_manager_ptr, layer_mode_background, sizeof(layer_mode_background)/sizeof(layer_mode_background[0]), 5);
        // SpriteManager_appendLayer(sprite_manager_ptr, layer_mode_selector, sizeof(layer_mode_selector)/sizeof(layer_mode_selector[0]), 6);
        // SpriteManager_appendLayer(sprite_manager_ptr, layer_mode, sizeof(layer_mode)/sizeof(layer_mode[0]), 7);




//   }


    // uses a number to set how many layers
}

void DisplayTask_stop(void* task_context_ptr, void* data_context_ptr)
{

}

void DisplayTask_cleanup(void* task_context_ptr, void* data_context_ptr)
{

}
