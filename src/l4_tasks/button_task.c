/* 
 * Button Task
 * ------------------------------
 * Description: 
 * Controls states based on read button states
 *
 * Author: Islam Mohamed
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


HpsErr_t _ButtonTask_switchState(ButtonTask_t* button_task_ptr, void* data_context_ptr)
{
    
    DataModel_t* data_model_ptr = (DataModel_t*)data_context_ptr;
    SystemState_t system_state = SYSTEM_STATE_VOLUME;
    if(SYSTEM_STATE_VOLUME == data_model_ptr->system_state)
    {
        system_state = SYSTEM_STATE_TEST;
    }
    data_model_ptr->system_state = system_state;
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

// functions of one button
ButtonFunctions_t _button_functions_list[] =
{
    {SYSTEM_STATE_VOLUME,
            (ButtonGenericFunction_t)&_ButtonTask_toggleLedDirection,
            (ButtonGenericFunction_t)NULL,
            (ButtonGenericFunction_t)&_ButtonTask_switchState},
    {SYSTEM_STATE_TEST,
           (ButtonGenericFunction_t)&_ButtonTask_fillLeds,
           (ButtonGenericFunction_t)&_ButtonTask_clearLeds,
           (ButtonGenericFunction_t)&_ButtonTask_switchState
    }
};
ButtonFunctions_t _button2_functions_list[] =
{
    {SYSTEM_STATE_VOLUME,
            (ButtonGenericFunction_t)&_ButtonTask_toggleLedDirection,
            (ButtonGenericFunction_t)NULL,
            (ButtonGenericFunction_t)&_ButtonTask_switchState},
    {SYSTEM_STATE_TEST,
           (ButtonGenericFunction_t)&_ButtonTask_fillLeds,
           (ButtonGenericFunction_t)&_ButtonTask_clearLeds,
           (ButtonGenericFunction_t)&_ButtonTask_switchState
    }
};

ButtonFunctions_t* button_functions_table[NUM_BUTTONS] = 
{
    _button2_functions_list,
    _button_functions_list
};


_Static_assert(
    sizeof(_button_functions_list) / sizeof(_button_functions_list[0]) == SYSTEM_STATE_COUNT
    && sizeof(_button2_functions_list) / sizeof(_button2_functions_list[0]) == SYSTEM_STATE_COUNT,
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
    ButtonManager_initialiseButtonFunctionList(&button_task_ptr->button_manager, 0, &button_functions_table[0]);
    ButtonManager_initialiseButtonFunctionList(&button_task_ptr->button_manager, 1, &button_functions_table[1]);
}

void ButtonTask_execute(void* task_context_ptr, void* data_context_ptr)
{
    ButtonTask_t* button_task_ptr = (ButtonTask_t*)task_context_ptr;
    DataModel_t* data_model_ptr = (DataModel_t*)data_context_ptr;

    ButtonState_t button_state;
    ButtonManager_t* button_manager_ptr = &button_task_ptr->button_manager;
    SystemState_t system_state = data_model_ptr->system_state;

    ButtonManager_setCurrentState(button_manager_ptr, &data_model_ptr->system_state);
    for (uint8_t i = 0; i < NUM_BUTTONS; i++)
    {
        ButtonContext_setOnPress(&button_task_ptr->push_button_context_ptr[i]->button_context,
            data_model_ptr,
            button_functions_table[i][system_state].press_funcptr);
        ButtonContext_setOnRelease(&button_task_ptr->push_button_context_ptr[i]->button_context,
            data_model_ptr,
            button_functions_table[i][system_state].release_funcptr);
        ButtonContext_setOnHold(&button_task_ptr->push_button_context_ptr[i]->button_context,
            data_model_ptr,
            button_functions_table[i][system_state].hold_funcptr);
        ButtonContext_getState(&button_task_ptr->push_button_context_ptr[i]->button_context,
                                data_model_ptr->time.current,
                                &button_state);
    }

    // ButtonManager_updateButtonFunctions(button_manager_ptr, data_model_ptr, data_model_ptr->time.current, &button_state);


}

void ButtonTask_stop(void* task_context_ptr, void* data_context_ptr)
{
    //TODO (IT): Implement 
}

void ButtonTask_cleanup(void* task_context_ptr, void* data_context_ptr)
{
    //TODO (IT): Implement 
}
