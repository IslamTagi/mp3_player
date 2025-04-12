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

#define TASK_LIST(X) \
    X(LED, led, 100000000*4) \
    X(LED, led_2, 100000000)

#define GENERATE_TASK_ENUM(PascalName, snake_name, period) TASK_TYPES_##snake_name,

typedef enum
{
    TASK_LIST(GENERATE_TASK_ENUM)
    TASK_TYPES_COUNT
} TaskTypes_t;

extern TaskList_t task_list;
extern LEDTask_t led;
extern LEDTask_t led_2;

#endif /*L5_APPLICATION__TASK_LIST_H_*/
