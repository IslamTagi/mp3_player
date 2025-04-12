/* 
 * Task List
 * ------------------------------
 * Description: 
 * Description of all the tasks running
 *
 * Author: Islam Mohamed
 *
 * Change Log:
 *
 * Date       | Changes
 * -----------+----------------------------------
 * 12.04.2025 | Creation of task list
 *
*/

#include "l5_application/task_list.h"
#include "DE1SoC_Addresses/DE1SoC_Addresses.h" //TODO (IT): Remove


LEDTask_t stupid_led =
{
    .base_address_ptr = (uint32_t*)LSC_BASE_RED_LEDS
};

LEDTask_t led2 =
{
    .base_address_ptr = (uint32_t*)LSC_BASE_RED_LEDS
};

Task_t _task_array[TASK_TYPES_COUNT] =
{
    {
        .task_context_ptr   = &stupid_led,
        .last_time_updated  = UINT32_MAX,
        .update_period       = 100000000*4, // TODO --> Figure out rate
        .start_funcptr      = &LEDTask_start,
        .execute_funcptr    = &LEDTask_execute,
        .stop_funcptr       = &LEDTask_stop,
        .cleanup_funcptr    = &LEDTask_cleanup,
    },
    {
        &led2,
        UINT32_MAX,
        100000000,
        &LEDTask_start, &LEDTask_execute, &LEDTask_stop, &LEDTask_cleanup
    }
};

TaskList_t task_list = 
{
    .task_ptr = (Task_t*)_task_array,
    .task_count = TASK_TYPES_COUNT
};
