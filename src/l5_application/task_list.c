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
#include "l5_application/data_model_definition.h"

#define DEFINE_TASK(PascalName, period) \
{ \
    .task_context_ptr   = &ApplicationContext_##PascalName, \
    .data_context_ptr   = &data_model, \
    .last_time_updated  = UINT32_MAX, \
    .update_period      = period, \
    .start_funcptr      = &PascalName##Task_start, \
    .execute_funcptr    = &PascalName##Task_execute, \
    .stop_funcptr       = &PascalName##Task_stop, \
    .cleanup_funcptr    = &PascalName##Task_cleanup, \
},

Task_t _task_array[] =
{
    TASK_LIST(DEFINE_TASK)
};

/*
assertion to ensure _task_array size == TASK_TYPES_COUNT
initialising _task_array with the given size breaks this assertion and so
it is initialised a variable length array
*/ 
_Static_assert(
    TASK_TYPES_COUNT == (sizeof(_task_array) / sizeof(_task_array[0])),
    "TASK_TYPES_COUNT does not match _task_array size"
);

TaskList_t task_list =
{
    .task_ptr = (Task_t*)_task_array,
    .task_count = TASK_TYPES_COUNT
};
