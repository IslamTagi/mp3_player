/*
 * Simple Task Scheduler Example
 TODO (IT): REDO SECTION
 * ------------------------------
 *
 * This program shows how to create a function pointer
 * It also shows how to use an array of pointers to build a simple task scheduler.
 */
#include "Util/watchdog.h"
#include "DE1SoC_Addresses/DE1SoC_Addresses.h"
#include "Util/driver_timer.h"

#include "l1_hal/de1soc_private_timer.h"
#include "l3_system/task_template.h"
#include "l4_tasks/led_task.h"


//Main Function
int main(void) {

    PrivateTimerControl_t timer_control =
    {
        .parameters.timer_enable = 0b1,
        .parameters.auto_reload = 0b1
    };
    PrivateTimerContext_t* private_timer_context_ptr;
    uint32_t current_time_value = 0;
    PrivateTimerContext_initialise(LSC_BASE_PRIV_TIM, timer_control, UINT32_MAX, &private_timer_context_ptr);

    LEDTask_t stupid_led =
    {
        .base_address_ptr = (uint32_t*)LSC_BASE_RED_LEDS
    };
    
    LEDTask_t led2 =
    {
        .base_address_ptr = (uint32_t*)LSC_BASE_RED_LEDS
    };

    uint32_t current_time = Timer_getTime(&private_timer_context_ptr->timer_context, &current_time_value);

    Task_t stupid_led_task = 
    {
        .start_funcptr      = &LEDTask_start,
        .execute_funcptr    = &LEDTask_execute,
        .stop_funcptr       = &LEDTask_stop,
        .cleanup_funcptr    = &LEDTask_cleanup,
        .task_context_ptr   = &stupid_led,

        .last_time_updated  = current_time,
        .update_rate        = 100000000 // TODO --> Figure out rate
    };

    Task_t led_task = {&led2, current_time, 100000000*4, 
                        &LEDTask_start, &LEDTask_execute, &LEDTask_stop, &LEDTask_cleanup};

    // initialise tasks
    Task_start(&stupid_led_task);
    Task_start(&led_task);

    LEDTask_setDirection(&stupid_led, LED_SHIFT_RIGHT);

    /* Main Run Loop */

    while(1) {
        // Read the current time
        Timer_getTime(&private_timer_context_ptr->timer_context, &current_time_value);
        // Check if it is time to run each task

        if(true == Task_isReady(&stupid_led_task, current_time_value))
        {
            Task_execute(&stupid_led_task);
        }
        if(true == Task_isReady(&led_task, current_time_value))
        {
            Task_execute(&led_task);
        }
        
        // Make sure we clear the private timer interrupt flag if it is set
        Timer_checkOverflow(&private_timer_context_ptr->timer_context, true);
        // Finally, reset the watchdog timer.
        ResetWDT();
    }

    Task_stop(&stupid_led_task);
    Task_cleanup(&stupid_led_task);
    Task_stop(&led_task);
    Task_cleanup(&led_task);
}
