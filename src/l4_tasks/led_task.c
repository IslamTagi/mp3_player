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

#include <stdlib.h>
#include "l4_tasks/led_task.h"
#include "l5_application/data_model.h"

#define NUM_LEDS 10u

uint8_t _LEDTask_getShift(uint8_t iteration, LEDShift_t shift_direction)
{
    uint8_t shift_amount = 0;
    if(LED_SHIFT_RIGHT == shift_direction)
    {
        shift_amount = NUM_LEDS - (iteration % NUM_LEDS) - 1;
    }
    else
    {
        shift_amount = (iteration) % NUM_LEDS;
    }
    return shift_amount;
}

void LEDTask_start(void* task_context_ptr, void* data_context_ptr)
{
    LEDTask_t* led_task_ptr = (LEDTask_t*)task_context_ptr;
    DataModel_t* data_model_ptr = (DataModel_t*)data_context_ptr;

    led_task_ptr->led_ptr = (uint32_t*)led_task_ptr->base_address_ptr;
    led_task_ptr->iteration = 0u;
    *led_task_ptr->led_ptr = 0u; // clear led
    led_task_ptr->shift_direction = LED_SHIFT_LEFT;
    data_model_ptr->led.direction = &led_task_ptr->shift_direction; // can be altered by someone else
}

void LEDTask_execute(void* task_context_ptr, void* data_context_ptr)
{
    LEDTask_t* led_task_ptr = (LEDTask_t*)task_context_ptr;
    DataModel_t* data_model_ptr = (DataModel_t*)data_context_ptr;
    uint8_t shift_amount;
    uint32_t led_value = *led_task_ptr->led_ptr;

    /*
    switch(data_model_ptr->system_state)
    {
        case SYSTEM_STATE_IDLE:
            shift_amount = _LEDTask_getShift(led_task_ptr->iteration - 1,
                                                    led_task_ptr->shift_direction);
            led_value &= ~(1u << shift_amount); // reset previous position

            shift_amount = _LEDTask_getShift(led_task_ptr->iteration,
                                            led_task_ptr->shift_direction);
            led_value |= 1u << shift_amount; // non-interfering method of turning on

            led_task_ptr->iteration++;
            break;
        case SYSTEM_STATE_MODIFY:
            if(true == data_model_ptr->led.fill_leds)
            {
                led_value = UINT32_MAX;
            }
            else if(true == data_model_ptr->led.clear_leds)
            {
                led_value = 0u;
            }
            break;
        case SYSTEM_STATE_LIBRARY:
            led_value = 0u;
            led_value += data_model_ptr->display.layers_shown;
            break;
        default:
            break;
    }
    */
    led_value = (uint32_t)DataModel_getSystemState(*data_model_ptr);

    *led_task_ptr->led_ptr = led_value;
}

void LEDTask_stop(void* task_context_ptr, void* data_context_ptr)
{
    LEDTask_t* led_task_ptr = (LEDTask_t*)task_context_ptr;
    DataModel_t* data_model_ptr = (DataModel_t*)data_context_ptr;

    *led_task_ptr->led_ptr = 0u; // stop displaying
    led_task_ptr->iteration = 0u;
}

void LEDTask_cleanup(void* task_context_ptr, void* data_context_ptr)
{
    LEDTask_t* led_task_ptr = (LEDTask_t*)task_context_ptr;
    DataModel_t* data_model_ptr = (DataModel_t*)data_context_ptr;

    *led_task_ptr->led_ptr = 0u; // stop displaying
    led_task_ptr->iteration = 0u;
    *led_task_ptr->base_address_ptr = 0u;
    free(task_context_ptr);
}

void LEDTask_setDirection(LEDTask_t* led_task_ptr, LEDShift_t shift_direction)
{
    led_task_ptr->shift_direction = shift_direction;
}

