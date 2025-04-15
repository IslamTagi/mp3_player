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

HpsErr_t _ButtonTask_toggleLedDirection(ButtonTask_t* button_task_ptr, void* data_context_ptr)
{
    DataModel_t* data_model_ptr = (DataModel_t*)data_context_ptr;
    LEDShift_t led_direction = LED_SHIFT_LEFT;
    if(LED_SHIFT_LEFT == *data_model_ptr->led.direction)
    {
        led_direction = LED_SHIFT_RIGHT;
    }
    *data_model_ptr->led.direction = led_direction;

    return ERR_SUCCESS;
}

void ButtonTask_start(void* task_context_ptr, void* data_context_ptr)
{
    ButtonTask_t* button_task_ptr = (ButtonTask_t*)task_context_ptr;
    DataModel_t* data_model_ptr = (DataModel_t*)data_context_ptr;

    PushButton_t* push_button_ptr = &button_task_ptr->push_button_context_ptr->push_button;
    PushButtonContext_initialise(&button_task_ptr->push_button_context_ptr,
                                button_task_ptr->base_address_ptr, 2);
    

    ButtonContext_setFunctionContext(&button_task_ptr->push_button_context_ptr->button_context,
                                    button_task_ptr);

    ButtonContext_setOnPressParam(&button_task_ptr->push_button_context_ptr->button_context,
                                data_model_ptr);
    
    ButtonContext_setOnPress(&button_task_ptr->push_button_context_ptr->button_context, 
                            (ButtonGenericFunction_t)&_ButtonTask_toggleLedDirection);
}

void ButtonTask_execute(void* task_context_ptr, void* data_context_ptr)
{
    ButtonTask_t* button_task_ptr = (ButtonTask_t*)task_context_ptr;
    DataModel_t* data_model_ptr = (DataModel_t*)data_context_ptr;

    ButtonState_t button_state;
    ButtonContext_getState(&button_task_ptr->push_button_context_ptr->button_context,
                            data_model_ptr->time.current,
                            &button_state);
    
    data_model_ptr->button_state = button_state;
}

void ButtonTask_stop(void* task_context_ptr, void* data_context_ptr)
{

}

void ButtonTask_cleanup(void* task_context_ptr, void* data_context_ptr)
{

}
