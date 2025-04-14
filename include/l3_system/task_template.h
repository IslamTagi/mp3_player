/* 
 * Task Template
 * ------------------------------
 * Description: 
 * Template Type used to standardise format of tasks.
 * This used in accordance with the task management allow for seemingly asynchronous operation
 *
 * Author: Islam Mohamed
 *
 * Change Log:
 *
 * Date       | Changes
 * -----------+----------------------------------
 * 11.04.2025 | Creation of task template
 *
*/

#ifndef L3_SYSTEM__TASK_TEMPLATE_H_
#define L3_SYSTEM__TASK_TEMPLATE_H_

#include <stdint.h>
#include <stdbool.h>

typedef void (*TaskFunction_t)(void*, void*); // parameter is void pointer to context

typedef enum 
{
   TASK_STATE_STARTED
   
} TaskState_t;

typedef struct
{
   void* task_context_ptr;
   void* data_context_ptr;
   uint32_t last_time_updated;
   uint32_t update_period;
   //TODO (IT): Add task state and priority

   // task functions
   TaskFunction_t start_funcptr;
   TaskFunction_t execute_funcptr;
   TaskFunction_t stop_funcptr;
   TaskFunction_t cleanup_funcptr; 

} Task_t;

static inline bool Task_isReady(Task_t* task_ptr, uint32_t current_time)
{
   bool ready = false;
   if((task_ptr->last_time_updated - current_time) >= task_ptr->update_period )
   {
      task_ptr->last_time_updated = current_time;
      ready = true;
   }
   return ready;
}

static inline void Task_start(Task_t* task_ptr)
{
   task_ptr->start_funcptr(task_ptr->task_context_ptr, task_ptr->data_context_ptr);
}

static inline void Task_execute(Task_t* task_ptr)
{
   task_ptr->execute_funcptr(task_ptr->task_context_ptr, task_ptr->data_context_ptr);
}

static inline void Task_stop(Task_t* task_ptr)
{
   task_ptr->stop_funcptr(task_ptr->task_context_ptr, task_ptr->data_context_ptr);
}

static inline void Task_cleanup(Task_t* task_ptr)
{
   task_ptr->cleanup_funcptr(task_ptr->task_context_ptr, task_ptr->data_context_ptr);
}



#endif /*L3_SYSTEM__TASK_TEMPLATE_H_*/

