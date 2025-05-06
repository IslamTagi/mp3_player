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

#ifndef L4_TASKS__BUTTON_TASK_H_
#define L4_TASKS__BUTTON_TASK_H_

#include "Util/bit_helpers.h"
#include "Util/error.h"
#include "l1_hal/de1soc_buttons.h"
#include "l2_drivers/button_manager.h"

#define NUM_BUTTONS 4

typedef struct
{
    uint32_t* base_address_ptr;
    PushButtonContext_t* push_button_context_ptr[NUM_BUTTONS];
    ButtonManager_t button_manager;
    uint8_t modify_index;
    
} ButtonTask_t;

void ButtonTask_start(void* task_context_ptr, void* data_context_ptr);
void ButtonTask_execute(void* task_context_ptr, void* data_context_ptr);
void ButtonTask_stop(void* task_context_ptr, void* data_context_ptr);
void ButtonTask_cleanup(void* task_context_ptr, void* data_context_ptr);

#endif /*L4_TASKS__BUTTON_TASK_H_*/
