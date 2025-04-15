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


void ButtonTask_start(void* task_context_ptr, void* data_context_ptr)
{
    ButtonTask_t* button_task_ptr = (ButtonTask_t*)task_context_ptr;
    PushButton_t* push_button_ptr = button_task_ptr->push_button_ptr;
    _PushButton_initialise(push_button_ptr, button_task_ptr->base_address_ptr);
    _PushButton_configure(push_button_ptr, 2);
}

void ButtonTask_execute(void* task_context_ptr, void* data_context_ptr)
{
    ButtonTask_t* button_task_ptr = (ButtonTask_t*)task_context_ptr;
    DataModel_t* data_model_ptr = (DataModel_t*)data_context_ptr;
    
    PushButton_t* push_button_ptr = button_task_ptr->push_button_ptr;
    // volatile uint32_t current_time = data_model_ptr->time.current;
    volatile uint32_t current_time = data_model_ptr->current_time;
    data_model_ptr->button_state = ButtonContext_getState(push_button_ptr, current_time);
}

void ButtonTask_stop(void* task_context_ptr, void* data_context_ptr)
{

}

void ButtonTask_cleanup(void* task_context_ptr, void* data_context_ptr)
{

}
