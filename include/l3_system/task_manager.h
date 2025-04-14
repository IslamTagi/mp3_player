/* 
 * Task Manager
 * ------------------------------
 * Description: 
 * The task manager is responsible for running the tasks cleanly through a centralised control
 * The idea is to be able to create tasks on l4, which then get controlled through the manager
 *
 * Author: Islam Mohamed
 *
 * Change Log:
 *
 * Date       | Changes
 * -----------+----------------------------------
 * 12.04.2025 | Creation of task manager
 *
*/

#ifndef L3_SYSTEM__TASK_MANAGER_H_
#define L3_SYSTEM__TASK_MANAGER_H_

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#include "l3_system/task_template.h"


#define TASK_MANAGER_MAX_TASKS 10u

typedef struct 
{
    Task_t* task_ptr;
    size_t task_count;
} TaskList_t;

void TaskManager_initialise(TaskList_t* task_list_ptr);

void TaskManager_execute(TaskList_t* task_list_ptr, uint32_t current_time);

void TaskManager_stopAll(TaskList_t* task_list_ptr);

void TaskManager_cleanupAll(TaskList_t* task_list_ptr);
 
#endif /*L3_SYSTEM__TASK_MANAGER_H_*/
 
