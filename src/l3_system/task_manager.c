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

#include "l3_system/task_manager.h"

#define TASK_MANAGER_MAX_TASKS 10u

void TaskManager_initialise(TaskList_t* task_list_ptr)
{

}

void TaskManager_execute(TaskList_t* task_list_ptr, uint32_t current_time)
{

}

void TaskManager_stopAll(TaskList_t* task_list_ptr)
{

}

void TaskManager_cleanupAll(TaskList_t* task_list_ptr)
{

}
