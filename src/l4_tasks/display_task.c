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
                                                &sprite_list.sprite_ptr[SPRITE_TYPES_FORWARD_10_S_SPRITE],
                                                &sprite_list.sprite_ptr[SPRITE_TYPES_STATIONARY_SONG_BAR]};

    Sprite_t* layer_modify_background []    =  {&sprite_list.sprite_ptr[SPRITE_TYPES_MODIFY_TITLE_SPRITE],
                                                &sprite_list.sprite_ptr[SPRITE_TYPES_BACK_ARROW_SPRITE]};

    Sprite_t* layer_volume_background []    =  {&sprite_list.sprite_ptr[SPRITE_TYPES_VOLUME_TITLE_SPRITE],
                                                &sprite_list.sprite_ptr[SPRITE_TYPES_VOLUME_SYMBOL_SPRITE],
                                                &sprite_list.sprite_ptr[SPRITE_TYPES_BACK_ARROW_SPRITE],
                                                &sprite_list.sprite_ptr[SPRITE_TYPES_VOLUME_BAR_SPRITE]};


    Sprite_t* layer_library_background []   =  {&sprite_list.sprite_ptr[SPRITE_TYPES_SONG_LIST_TITLE_SPRITE],
                                                &sprite_list.sprite_ptr[SPRITE_TYPES_BACK_ARROW_SPRITE]};

    SpriteManager_appendLayer(sprite_manager_ptr, layer_idle_background, sizeof(layer_idle_background)/sizeof(layer_idle_background[0]), 2*SYSTEM_STATE_IDLE);
    SpriteManager_appendLayer(sprite_manager_ptr, layer_modify_background, sizeof(layer_modify_background)/sizeof(layer_modify_background[0]), 2*SYSTEM_STATE_MODIFY);
    SpriteManager_appendLayer(sprite_manager_ptr, layer_volume_background, sizeof(layer_volume_background)/sizeof(layer_volume_background[0]), 2*SYSTEM_STATE_VOLUME);
    SpriteManager_appendLayer(sprite_manager_ptr, layer_library_background, sizeof(layer_library_background)/sizeof(layer_library_background[0]), 2*SYSTEM_STATE_LIBRARY);

    // Screen is ready to be updated
    SpriteManager_setMaxLayersShown(sprite_manager_ptr, SYSTEM_STATE_IDLE);
    SpriteManager_executeDisplay(sprite_manager_ptr);
    data_model_ptr->display.update_display = true;
}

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

    //DISPLAY SONG  sprite logic 
    uint8_t current_song = (uint8_t)DataModel_getCurrentSong(*data_model_ptr);
    Sprite_t* song_cover_sprite_ptr = &sprite_list.sprite_ptr[SPRITE_TYPES_MARIO_COVER_SPRITE + current_song];

    //audio mode sprite logic
    uint8_t audio_mode_val = (uint8_t)DataModel_getAudioMode(*data_model_ptr);
    Sprite_t* mode_selector_sprite_ptr = &sprite_list.sprite_ptr[SPRITE_TYPES_MODE_SELECTOR];

    float time_ratio;
    float volume_ratio = (float)DataModel_getVolume(*data_model_ptr)/(float)DataModel_getMaxVolume(*data_model_ptr);
    
    uint8_t modify_index = (uint8_t)DataModel_getModifyStateIndex(*data_model_ptr);
    uint8_t library_index = (uint8_t)DataModel_getLibraryStateIndex(*data_model_ptr);
    Sprite_t* option_selector_sprite_ptr = &sprite_list.sprite_ptr[SPRITE_TYPES_SELECTOR_SPRITE];
    
    //get position in song 
    uint32_t current_time = DataModel_getCurrentStep(*data_model_ptr);
    uint32_t total_time = DataModel_getTotalSteps(*data_model_ptr);

    Sprite_t* moving_ball_sprite_ptr = &sprite_list.sprite_ptr[SPRITE_TYPES_BALL_SONG_BAR];
    Sprite_t* song_bar_sprite_ptr = &sprite_list.sprite_ptr[SPRITE_TYPES_MOVING_SONG_BAR];

    Sprite_t* volume_bar_sprite_ptr = &sprite_list.sprite_ptr[SPRITE_TYPES_VOLUME_MOVING_BAR];
    Sprite_t* volume_moving_ball_sprite_ptr = &sprite_list.sprite_ptr[SPRITE_TYPES_SEMIBALL_VOLUME];

    Sprite_t* layer_idle_foreground[] =  {  song_cover_sprite_ptr, 
                                            pause_play_sprite_ptr,
                                            song_bar_sprite_ptr,
                                            moving_ball_sprite_ptr,
                                            };


    Sprite_t* layer_modify_foreground[] =  {option_selector_sprite_ptr, 
                                            mode_selector_sprite_ptr,
                                            &sprite_list.sprite_ptr[SPRITE_TYPES_VOLUME_WORD],
                                            &sprite_list.sprite_ptr[SPRITE_TYPES_MODE_AUDIO],
                                            &sprite_list.sprite_ptr[SPRITE_TYPES_STEREO_MONO]};

    Sprite_t* layer_volume_foreground [] =  {volume_bar_sprite_ptr,
                                            volume_moving_ball_sprite_ptr
                                            };  
    
    Sprite_t* layer_library_foreground [] =  {option_selector_sprite_ptr,
                                              &sprite_list.sprite_ptr[SPRITE_TYPES_MARIO_SONG],
                                              &sprite_list.sprite_ptr[SPRITE_TYPES_DOLBY_ATMOS],
                                              &sprite_list.sprite_ptr[SPRITE_TYPES_PINK_FLOYD]
                                            };

    // Need to bet set in order of system states
    Sprite_t** sprite_foreground[] =
    {
        layer_idle_foreground,
        layer_modify_foreground,
        layer_library_foreground,
        layer_volume_foreground,
    };
    
    size_t layer_sizes[] =
    {
        sizeof(layer_idle_foreground)/sizeof(layer_idle_foreground[0]),
        sizeof(layer_modify_foreground)/sizeof(layer_modify_foreground[0]),
        sizeof(layer_library_foreground)/sizeof(layer_library_foreground[0]),
        sizeof(layer_volume_foreground)/sizeof(layer_volume_foreground[0]),
    };

    SpriteManager_setMinLayersShown(sprite_manager_ptr, 2*current_state);
    SpriteManager_setMaxLayersShown(sprite_manager_ptr, 2*current_state + 1);

    uint32_t idle_partition_start = SONG_BAR_BALL_Y;
    uint32_t idle_partition_end = SONG_BAR_BALL_Y+SONG_BAR_BALL_HEIGHT;

    Sprite_t* idle_priority_update[] =
    {
        song_bar_sprite_ptr,
        moving_ball_sprite_ptr,
    };

    switch (current_state)
    {
        case SYSTEM_STATE_IDLE:
            time_ratio = (float)current_time / (float)total_time;
            moving_ball_sprite_ptr->x_pos = (uint16_t)(SONG_BAR_LENGTH * time_ratio + 20);
            song_bar_sprite_ptr->width = (uint16_t)(SONG_BAR_LENGTH * time_ratio);
            if(true == data_model_ptr->display.priority_update_display && false == data_model_ptr->display.update_display)
            {
                SpriteManager_executePartitionDisplay(sprite_manager_ptr, 2*current_state + 1, 
                                                    idle_priority_update, sizeof(idle_priority_update)/sizeof(idle_priority_update[0]),
                                                    idle_partition_start, idle_partition_end);
            }
            break;
            
        case SYSTEM_STATE_MODIFY:
            option_selector_sprite_ptr->y_pos = OPTION_TEXT_Y_START + (modify_index*OPTION_TEXT_Y_OFFSET);
            mode_selector_sprite_ptr->x_pos = OPTION_MODE_TEXT_X_START + OPTION_TEXT_X_OFFSET - (audio_mode_val*OPTION_TEXT_X_OFFSET);
            break;

        case SYSTEM_STATE_VOLUME:
            volume_bar_sprite_ptr->width = (uint16_t)(VOLUME_BAR_WIDTH * volume_ratio);
            volume_moving_ball_sprite_ptr->x_pos = (uint16_t)(volume_bar_sprite_ptr->width + 37);
            break;

        case SYSTEM_STATE_LIBRARY:
            option_selector_sprite_ptr->y_pos = OPTION_TEXT_Y_START + (library_index*OPTION_TEXT_Y_OFFSET);
            break;
        
        default:
            break;
    }

    if (true == data_model_ptr->display.update_display)
    {
        SpriteManager_clearLayer(sprite_manager_ptr, 2*current_state + 1);
        SpriteManager_appendLayer(sprite_manager_ptr, sprite_foreground[current_state], layer_sizes[current_state], 2*current_state + 1);
        SpriteManager_executeDisplay(sprite_manager_ptr);
    }

    // turn off update display flag
    data_model_ptr->display.update_display = false;

}

void DisplayTask_stop(void* task_context_ptr, void* data_context_ptr)
{

}

void DisplayTask_cleanup(void* task_context_ptr, void* data_context_ptr)
{

}
