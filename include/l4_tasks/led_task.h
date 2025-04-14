/* 
 * LED Task
 * ------------------------------
 * Description: 
 * A simple task, running to ensure later tasks added are made to be non-blocking
 *
 * Author: Islam Mohamed
 *
 * Change Log:
 *
 * Date       | Changes
 * -----------+----------------------------------
 * 11.04.2025 | Creation of led task
 *
*/

#ifndef l4_TASKS__LED_TASK_H_
#define l4_TASKS__LED_TASK_H_

#include "Util/bit_helpers.h"

typedef enum
{
    LED_SHIFT_LEFT,
    LED_SHIFT_RIGHT
} LEDShift_t;

typedef struct
{
    volatile uint32_t* base_address_ptr;
    uint32_t* led_ptr;
    uint8_t iteration; // describing which LED to turn on
    LEDShift_t shift_direction;
} LEDTask_t;

void LEDTask_start(void* task_context_ptr, void* data_context_ptr);
void LEDTask_execute(void* task_context_ptr, void* data_context_ptr);
void LEDTask_stop(void* task_context_ptr, void* data_context_ptr);
void LEDTask_cleanup(void* task_context_ptr, void* data_context_ptr);
void LEDTask_setDirection(LEDTask_t* led_task_ptr, LEDShift_t shift_direction);

#endif /*l4_TASKS__LED_TASK_H_*/
