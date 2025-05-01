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
#include "l2_drivers/lt24_control.h"

typedef struct
{
    uint32_t* base_address_ptr;
    
} DisplayTask_t;

void DisplayTask_start(void* task_context_ptr, void* data_context_ptr);
void DisplayTask_execute(void* task_context_ptr, void* data_context_ptr);
void DisplayTask_stop(void* task_context_ptr, void* data_context_ptr);
void DisplayTask_cleanup(void* task_context_ptr, void* data_context_ptr);

#endif /*L4_TASKS__DISPLAY_TASK_H_*/
