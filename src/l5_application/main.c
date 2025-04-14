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
#include "l4_tasks/led_task.h"
#include "l5_application/task_list.h"

#include "l2_drivers/sine_generator.h"


//Debugging Function (brought from labs 2.2 and 3.1 - ELEC5620)
void exitOnFail(HpsErr_t status){
    if (ERR_IS_ERROR(status)) {
    	exit((int)status);
    }
}



//Main Function
int main(void)
{
    PrivateTimerControl_t timer_control =
    {
        .parameters.timer_enable = 0b1,
        .parameters.auto_reload = 0b1
    };
    PrivateTimerContext_t* private_timer_context_ptr;
    uint32_t current_time_value = 0;
    PrivateTimerContext_initialise(LSC_BASE_PRIV_TIM, timer_control, UINT32_MAX, &private_timer_context_ptr);

    Timer_getTime(&private_timer_context_ptr->timer_context, &current_time_value);

    // initialise tasks
    TaskManager_initialise(&task_list);

    LEDTask_setDirection(task_list.task_ptr[TASK_TYPES_LED].task_context_ptr, LED_SHIFT_RIGHT);

    /* Main Run Loop */

    while(1)
    {
        // Read the current time
        Timer_getTime(&private_timer_context_ptr->timer_context, &current_time_value);
        // Check if it is time to run each task

        TaskManager_execute(&task_list, current_time_value);
        
        // Make sure we clear the private timer interrupt flag if it is set
        Timer_checkOverflow(&private_timer_context_ptr->timer_context, true);

        // Finally, reset the watchdog timer.
        ResetWDT();
    }

    TaskManager_stopAll(&task_list);
    TaskManager_cleanupAll(&task_list);
}
