/* 
 * Button Task
 * ------------------------------
 * Description: 
 * Controls states based on read button states
 *
 * Author: Islam Mohamed & Abdelkarim Deesi
 *
 * Change Log:
 *
 * Date       | Changes
 * -----------+----------------------------------
 * 14.04.2025 | Creation of button task
 *
*/

#include "Util/error.h"
#include "l4_tasks/button_task.h"
#include "l5_application/data_model.h"


HpsErr_t _ButtonTask_switchNextModifyState(ButtonTask_t* button_task_ptr, void* data_context_ptr)
{
    
    DataModel_t* data_model_ptr = (DataModel_t*)data_context_ptr;
    uint8_t index = DataModel_getModifyStateIndex(*data_model_ptr);

    DataModel_setModifyStateIndex(data_model_ptr, (++index)%(sizeof(modify_options)/sizeof(modify_options[0])));
    return ERR_SUCCESS;
}

HpsErr_t _ButtonTask_selectModifyOption(ButtonTask_t* button_task_ptr, void* data_context_ptr)
{

    DataModel_t* data_model_ptr = (DataModel_t*)data_context_ptr;
    uint8_t index = DataModel_getModifyStateIndex(*data_model_ptr);

    DataModel_setSystemState(data_model_ptr, modify_options[index]);
    return ERR_SUCCESS;
}

HpsErr_t _ButtonTask_switchNextLibraryOption(ButtonTask_t* button_task_ptr, void* data_context_ptr)
{

    DataModel_t* data_model_ptr = (DataModel_t*)data_context_ptr;
    uint8_t index = data_model_ptr->system_state.library_options_index;

    data_model_ptr->system_state.library_options_index = (++index)%SONG_LIBRARY_COUNT;
    return ERR_SUCCESS;
}

HpsErr_t _ButtonTask_selectLibraryOption(ButtonTask_t* button_task_ptr, void* data_context_ptr)
{

    DataModel_t* data_model_ptr = (DataModel_t*)data_context_ptr;
    uint8_t index = data_model_ptr->system_state.library_options_index;

    DataModel_setSong(data_model_ptr, index);
    return ERR_SUCCESS;
}

HpsErr_t _ButtonTask_toggleAudioModeState(void* task_context_ptr, void* data_context_ptr)
{
    ButtonTask_t* button_task_ptr = (ButtonTask_t*)task_context_ptr;
    DataModel_t* data_model_ptr = (DataModel_t*)data_context_ptr;

    if(true == DataModel_getAudioModeStateIndex(*data_model_ptr))
    {
        DataModel_audioModeMono(data_model_ptr);
    }
    else
    {
        DataModel_audioModeStereo(data_model_ptr);
    }

    return ERR_SUCCESS;
}

HpsErr_t _ButtonTask_selectAudioModeOption(ButtonTask_t* button_task_ptr, void* data_context_ptr)
{

    DataModel_t* data_model_ptr = (DataModel_t*)data_context_ptr;
    uint8_t index = data_model_ptr->song.stereo;

    DataModel_setAudioModeStateIndex(data_model_ptr, index);
    return ERR_SUCCESS;
}

HpsErr_t _ButtonTask_toggleLedDirection(void* task_context_ptr, void* data_context_ptr)
{
    ButtonTask_t* button_task_ptr = (ButtonTask_t*)task_context_ptr;
    DataModel_t* data_model_ptr = (DataModel_t*)data_context_ptr;
    LEDShift_t led_direction = LED_SHIFT_LEFT;
    if(LED_SHIFT_LEFT == *data_model_ptr->led.direction)
    {
        led_direction = LED_SHIFT_RIGHT;
    }
    *data_model_ptr->led.direction = led_direction;

    return ERR_SUCCESS;
}

HpsErr_t _ButtonTask_clearLeds(ButtonTask_t* button_task_ptr, void* data_context_ptr)
{
    DataModel_t* data_model_ptr = (DataModel_t*)data_context_ptr;
    data_model_ptr->led.fill_leds = false;
    data_model_ptr->led.clear_leds = true;
    
    return ERR_SUCCESS;
}

HpsErr_t _ButtonTask_fillLeds(ButtonTask_t* button_task_ptr, void* data_context_ptr)
{
    DataModel_t* data_model_ptr = (DataModel_t*)data_context_ptr;
    LEDShift_t led_direction = LED_SHIFT_LEFT;
    data_model_ptr->led.fill_leds = true;
    data_model_ptr->led.clear_leds = false;

    return ERR_SUCCESS;
}

HpsErr_t _ButtonTask_IncrementLayers(ButtonTask_t* button_task_ptr, void* data_context_ptr)
{
    DataModel_t* data_model_ptr = (DataModel_t*)data_context_ptr;
    if(false == data_model_ptr->display.increment_direction)
    {
        data_model_ptr->display.layers_shown++;
    }
    else if (data_model_ptr->display.layers_shown >= 1)
    {
        data_model_ptr->display.layers_shown--;
    }

    return ERR_SUCCESS;
}

HpsErr_t _ButtonTask_ToggletLayerIncrementDirection(void* task_context_ptr, void* data_context_ptr)
{
    ButtonTask_t* button_task_ptr = (ButtonTask_t*)task_context_ptr;
    DataModel_t* data_model_ptr = (DataModel_t*)data_context_ptr;
    bool direction = true;
    if(true == data_model_ptr->display.increment_direction)
    {
        direction = false;
    }
    data_model_ptr->display.increment_direction = direction;

    return ERR_SUCCESS;
}

HpsErr_t _ButtonTask_setSystemStateIdle(void* task_context_ptr, void* data_context_ptr)
{
    ButtonTask_t* button_task_ptr = (ButtonTask_t*)task_context_ptr;
    DataModel_t* data_model_ptr = (DataModel_t*)data_context_ptr;

    DataModel_setSystemState(data_model_ptr, SYSTEM_STATE_IDLE);

    return ERR_SUCCESS;
}

HpsErr_t _ButtonTask_setSystemStateModify(void* task_context_ptr, void* data_context_ptr)
{
    ButtonTask_t* button_task_ptr = (ButtonTask_t*)task_context_ptr;
    DataModel_t* data_model_ptr = (DataModel_t*)data_context_ptr;

    DataModel_setSystemState(data_model_ptr, SYSTEM_STATE_MODIFY);

    return ERR_SUCCESS;
}

HpsErr_t _ButtonTask_setSystemStateLibrary(void* task_context_ptr, void* data_context_ptr)
{
    ButtonTask_t* button_task_ptr = (ButtonTask_t*)task_context_ptr;
    DataModel_t* data_model_ptr = (DataModel_t*)data_context_ptr;

    DataModel_setSystemState(data_model_ptr, SYSTEM_STATE_LIBRARY);

    return ERR_SUCCESS;
}

HpsErr_t _ButtonTask_togglePausePlayState(void* task_context_ptr, void* data_context_ptr)
{
    ButtonTask_t* button_task_ptr = (ButtonTask_t*)task_context_ptr;
    DataModel_t* data_model_ptr = (DataModel_t*)data_context_ptr;

    if(true == DataModel_getSongPlaying(*data_model_ptr))
    {
        DataModel_pauseSong(data_model_ptr);
    }
    else
    {
        DataModel_playSong(data_model_ptr);
    }

    return ERR_SUCCESS;
}

HpsErr_t _ButtonTask_singleIncrementVolume(void* task_context_ptr, void* data_context_ptr)
{
    ButtonTask_t* button_task_ptr = (ButtonTask_t*)task_context_ptr;
    DataModel_t* data_model_ptr = (DataModel_t*)data_context_ptr;

    DataModel_changeVolume(data_model_ptr, VOLUME_SINGLE_STEP);
    return ERR_SUCCESS;
}

HpsErr_t _ButtonTask_largeIncrementVolume(void* task_context_ptr, void* data_context_ptr)
{
    ButtonTask_t* button_task_ptr = (ButtonTask_t*)task_context_ptr;
    DataModel_t* data_model_ptr = (DataModel_t*)data_context_ptr;

    DataModel_changeVolume(data_model_ptr, VOLUME_LARGE_STEP);
    return ERR_SUCCESS;
}

HpsErr_t _ButtonTask_singleDecrementVolume(void* task_context_ptr, void* data_context_ptr)
{
    ButtonTask_t* button_task_ptr = (ButtonTask_t*)task_context_ptr;
    DataModel_t* data_model_ptr = (DataModel_t*)data_context_ptr;

    DataModel_changeVolume(data_model_ptr, -VOLUME_SINGLE_STEP);
    return ERR_SUCCESS;
}

HpsErr_t _ButtonTask_largeDecrementVolume(void* task_context_ptr, void* data_context_ptr)
{
    ButtonTask_t* button_task_ptr = (ButtonTask_t*)task_context_ptr;
    DataModel_t* data_model_ptr = (DataModel_t*)data_context_ptr;

    DataModel_changeVolume(data_model_ptr, -VOLUME_LARGE_STEP);
    return ERR_SUCCESS;
}

HpsErr_t _ButtonTask_fastForward(void* task_context_ptr, void* data_context_ptr)
{
    ButtonTask_t* button_task_ptr = (ButtonTask_t*)task_context_ptr;
    DataModel_t* data_model_ptr = (DataModel_t*)data_context_ptr;

    DataModel_changeSecond(data_model_ptr, SECOND_STEP);
    return ERR_SUCCESS;
}

HpsErr_t _ButtonTask_rewind(void* task_context_ptr, void* data_context_ptr)
{
    ButtonTask_t* button_task_ptr = (ButtonTask_t*)task_context_ptr;
    DataModel_t* data_model_ptr = (DataModel_t*)data_context_ptr;

    DataModel_changeSecond(data_model_ptr, -SECOND_STEP);
    return ERR_SUCCESS;
}

HpsErr_t _ButtonTask_skipSong(void* task_context_ptr, void* data_context_ptr)
{
    ButtonTask_t* button_task_ptr = (ButtonTask_t*)task_context_ptr;
    DataModel_t* data_model_ptr = (DataModel_t*)data_context_ptr;

    DataModel_skipSong(data_model_ptr);
    return ERR_SUCCESS;
}

HpsErr_t _ButtonTask_restartSong(void* task_context_ptr, void* data_context_ptr)
{
    ButtonTask_t* button_task_ptr = (ButtonTask_t*)task_context_ptr;
    DataModel_t* data_model_ptr = (DataModel_t*)data_context_ptr;

    DataModel_restartSong(data_model_ptr);
    return ERR_SUCCESS;
}

void _void_func(void* param1, void* param2){return;}

// functions of one button
ButtonFunctions_t _button_functions_list[] =
{
    {SYSTEM_STATE_IDLE,
        (ButtonGenericFunction_t)&_void_func,
        (ButtonGenericFunction_t)&_ButtonTask_togglePausePlayState, // TODO (IT): find out why can't be NULL
        (ButtonGenericFunction_t)&_ButtonTask_setSystemStateLibrary
    },
    {SYSTEM_STATE_MODIFY,
        (ButtonGenericFunction_t)&_void_func,
        (ButtonGenericFunction_t)&_ButtonTask_selectModifyOption,
        (ButtonGenericFunction_t)&_void_func,
    },
    {SYSTEM_STATE_LIBRARY,
        (ButtonGenericFunction_t)&_void_func,
        (ButtonGenericFunction_t)&_ButtonTask_selectLibraryOption,
        (ButtonGenericFunction_t)&_void_func,
    },
    {SYSTEM_STATE_VOLUME,
        (ButtonGenericFunction_t)&_void_func,
        (ButtonGenericFunction_t)&_ButtonTask_singleIncrementVolume,
        (ButtonGenericFunction_t)&_void_func,                        // TODO (AD): once ready: _ButtonTask_largeIncrementVolume
    },
    {SYSTEM_STATE_AUDIO_MODE,
        (ButtonGenericFunction_t)&_void_func,
        (ButtonGenericFunction_t)&_void_func,
        (ButtonGenericFunction_t)&_ButtonTask_selectAudioModeOption
    }
};
ButtonFunctions_t _button2_functions_list[] =
{
    {SYSTEM_STATE_IDLE,
        (ButtonGenericFunction_t)&_void_func,                        // TODO (AD): once ready: _ButtonTask_fastForward
        (ButtonGenericFunction_t)&_void_func,
        (ButtonGenericFunction_t)&_void_func                         // TODO (AD): once ready: _ButtonTask_skipSong
    },
    {SYSTEM_STATE_MODIFY,
        (ButtonGenericFunction_t)&_ButtonTask_switchNextModifyState,
        (ButtonGenericFunction_t)&_void_func,
        (ButtonGenericFunction_t)&_void_func
    },
    {SYSTEM_STATE_LIBRARY,
        (ButtonGenericFunction_t)&_ButtonTask_switchNextLibraryOption,
        (ButtonGenericFunction_t)&_void_func,
        (ButtonGenericFunction_t)&_void_func
    },
    {SYSTEM_STATE_VOLUME,
        (ButtonGenericFunction_t)&_void_func,
        (ButtonGenericFunction_t)&_ButtonTask_singleDecrementVolume,
        (ButtonGenericFunction_t)&_void_func,                         // TODO (AD): once ready: _ButtonTask_largeDecrementVolume
    },
    {SYSTEM_STATE_AUDIO_MODE,
        (ButtonGenericFunction_t)&_ButtonTask_toggleAudioModeState,
        (ButtonGenericFunction_t)&_void_func,
        (ButtonGenericFunction_t)&_void_func
    }
};
ButtonFunctions_t _button3_functions_list[] =
{
    {SYSTEM_STATE_IDLE,
        (ButtonGenericFunction_t)&_void_func,                       // TODO (AD): once ready: _ButtonTask_rewind
        (ButtonGenericFunction_t)&_void_func,
        (ButtonGenericFunction_t)&_void_func                        // TODO (AD): once ready: _ButtonTask_restartSong
    },
    {SYSTEM_STATE_MODIFY,
        (ButtonGenericFunction_t)&_void_func,
        (ButtonGenericFunction_t)&_ButtonTask_setSystemStateIdle,
        (ButtonGenericFunction_t)&_void_func
    },
    {SYSTEM_STATE_LIBRARY,
        (ButtonGenericFunction_t)&_void_func,
        (ButtonGenericFunction_t)&_ButtonTask_setSystemStateIdle,
        (ButtonGenericFunction_t)&_void_func
    },
    {SYSTEM_STATE_VOLUME,
        (ButtonGenericFunction_t)&_void_func,                       // TODO (AD): MAYBE return (I) icon is depressed, otherwise void
        (ButtonGenericFunction_t)&_ButtonTask_setSystemStateModify,
        (ButtonGenericFunction_t)&_void_func
    },
    {SYSTEM_STATE_AUDIO_MODE,
        (ButtonGenericFunction_t)&_void_func,
        (ButtonGenericFunction_t)&_ButtonTask_setSystemStateModify,
        (ButtonGenericFunction_t)&_void_func
    }
};
ButtonFunctions_t _button4_functions_list[] =
{
    {SYSTEM_STATE_IDLE,
        (ButtonGenericFunction_t)&_void_func,                        // TODO (AD): MAYBE MODIFY (M) button is depressed, otherwise void
        (ButtonGenericFunction_t)&_ButtonTask_setSystemStateModify,
        (ButtonGenericFunction_t)&_void_func
    },
    {SYSTEM_STATE_MODIFY,
        (ButtonGenericFunction_t)&_void_func,
        (ButtonGenericFunction_t)&_void_func,
        (ButtonGenericFunction_t)&_void_func
    },
    {SYSTEM_STATE_LIBRARY,
        (ButtonGenericFunction_t)&_void_func,                        // TODO (AD): MAYBE return (I) button is depressed, otherwise void
        (ButtonGenericFunction_t)&_ButtonTask_setSystemStateIdle,
        (ButtonGenericFunction_t)&_void_func
    },
    {SYSTEM_STATE_VOLUME,
        (ButtonGenericFunction_t)&_void_func,
        (ButtonGenericFunction_t)&_void_func,
        (ButtonGenericFunction_t)&_void_func
    },
    {SYSTEM_STATE_AUDIO_MODE,
        (ButtonGenericFunction_t)&_void_func,
        (ButtonGenericFunction_t)&_void_func,
        (ButtonGenericFunction_t)&_void_func
    }
};

ButtonFunctions_t* _button_functions_table[NUM_BUTTONS] = 
{
    _button_functions_list,
    _button2_functions_list,
    _button3_functions_list,
    _button4_functions_list
};

_Static_assert(
    sizeof(_button_functions_list) / sizeof(_button_functions_list[0]) == SYSTEM_STATE_COUNT
    && sizeof(_button2_functions_list) / sizeof(_button2_functions_list[0]) == SYSTEM_STATE_COUNT
    && sizeof(_button3_functions_list) / sizeof(_button3_functions_list[0]) == SYSTEM_STATE_COUNT
    && sizeof(_button4_functions_list) / sizeof(_button4_functions_list[0]) == SYSTEM_STATE_COUNT,
    "Mismatch between SystemState_t enum and _button_functions_list entries"
);

HpsErr_t _ButtonTask_checkListOrder(void)
{
    bool success = true;
    HpsErr_t error_state = ERR_SUCCESS;
    for(uint8_t state = 0; state < SYSTEM_STATE_COUNT; state++)
    {
        success &= (_button_functions_list[state].system_state == state);
    }

    if(false == success)
    {
        error_state = ERR_ABORTED;
    }

    return error_state;
}


void ButtonTask_start(void* task_context_ptr, void* data_context_ptr)
{
 
    HpsErr_t error_state = _ButtonTask_checkListOrder();

    ButtonTask_t* button_task_ptr = (ButtonTask_t*)task_context_ptr;
    DataModel_t* data_model_ptr = (DataModel_t*)data_context_ptr;

    ButtonContext_t* button_context_ptr[NUM_BUTTONS];

    for (uint8_t i = 0; i < NUM_BUTTONS; i++)
    {
        PushButtonContext_initialise(&button_task_ptr->push_button_context_ptr[i],
                                     button_task_ptr->base_address_ptr,
                                     i + 1);

        button_context_ptr[i] = &button_task_ptr->push_button_context_ptr[i]->button_context;
    }
    ButtonManager_initialise(&button_task_ptr->button_manager,
                            NUM_BUTTONS,
                            SYSTEM_STATE_COUNT,
                            button_context_ptr);
    ButtonManager_setAllFunctionContext(&button_task_ptr->button_manager, button_task_ptr);
    for(uint8_t i=0; i<NUM_BUTTONS; i++)
    {
        ButtonManager_initialiseButtonFunctionList(&button_task_ptr->button_manager, i, _button_functions_table[i]);
    }

}

void ButtonTask_execute(void* task_context_ptr, void* data_context_ptr)
{
    ButtonTask_t* button_task_ptr = (ButtonTask_t*)task_context_ptr;
    DataModel_t* data_model_ptr = (DataModel_t*)data_context_ptr;

    ButtonState_t button_state;
    ButtonManager_t* button_manager_ptr = &button_task_ptr->button_manager;
    SystemState_t system_state = DataModel_getSystemState(*data_model_ptr);

    ButtonManager_setCurrentState(button_manager_ptr, &system_state);
    ButtonManager_updateButtonFunctions(button_manager_ptr, data_model_ptr, data_model_ptr->time.current, &button_state);
}

void ButtonTask_stop(void* task_context_ptr, void* data_context_ptr)
{
    //TODO (IT): Implement 
}

void ButtonTask_cleanup(void* task_context_ptr, void* data_context_ptr)
{
    //TODO (IT): Implement 
}
