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

 #ifndef TASK_TEMPLATE_H_
 #define TASK_TEMPLATE_H_
 
 #include <stdint.h>
 #include <stdbool.h>

 typedef void (*TaskFunction_t)(int); // parameter is void pointer to context

 typedef enum 
 {
    TASK_STATE_STARTED
     
 } TaskState_t;

 typedef struct
 {
    // task functions
    TaskFunction_t start_funcptr;
    TaskFunction_t execute_funcptr;
    TaskFunction_t stop_funcptr;
    TaskFunction_t cleanup_funcptr;

    void* task_context_ptr;
    uint32_t last_time_updated;
    uint32_t update_rate;

 } Task_t;

 bool Task_isReady(Task_t* task_ptr, uint32_t current_time)
 {
    bool ready = false;
    if((task_ptr->last_time_updated - current_time) >= task_ptr->update_rate )
    {
        task_ptr->last_time_updated = current_time;
        ready = true;
    }
    return ready;
 }

 
 
 #endif /*TASK_TEMPLATE_H_*/
 