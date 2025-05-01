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
#include "l5_application/application_context.h"

#define TASK_LIST(X) \
    X(Button, 10000) \
    X(LED, 10000000) \
    X(Display, 10000) \
    // X(Audio, 1000) \

#define GENERATE_TASK_ENUM(PascalName, period) TASK_TYPES_##PascalName,

typedef enum
{
    TASK_LIST(GENERATE_TASK_ENUM)
    TASK_TYPES_COUNT
} TaskTypes_t;

extern TaskList_t task_list;

#endif /*L5_APPLICATION__TASK_LIST_H_*/
