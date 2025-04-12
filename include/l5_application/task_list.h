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

#ifndef L5_APPLICATION__TASK_LIST_H_
#define L5_APPLICATION__TASK_LIST_H_

#include "l3_system/task_manager.h"
#include "l4_tasks/led_task.h"


typedef enum
{
    TASK_TYPES_TYPE1,
    TASK_TYPES_TYPE2,
    TASK_TYPES_COUNT
} TaskTypes_t;

extern TaskList_t task_list;
extern LEDTask_t stupid_led;
//extern LEDTask_t led2;

#endif /*L5_APPLICATION__TASK_LIST_H_*/
