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

#include "de1soc_private_timer.h"
#include "task_template.h"

//Define new data type for function which takes an int parameter and returns nothing.
typedef void (*TaskFunction)(int);

//Some functions
void toggle (int id){
    volatile unsigned int *LEDR_ptr = (unsigned int *) LSC_BASE_RED_LEDS;
    unsigned int ledVal = *LEDR_ptr; //Read
    ledVal = (ledVal ^ (1 << id));   //Modify. Use XOR to toggle LED "id"
    *LEDR_ptr = ledVal;              //Write
}
void invert (int id){ //id not used, but needed to match function pointer data type
    volatile unsigned int *LEDR_ptr = (unsigned int *) LSC_BASE_RED_LEDS;
    *LEDR_ptr = ~*LEDR_ptr;  ///Invert all LEDs.
}
void clear(int id){ //id not used, but needed to match function pointer data type
    volatile unsigned int *LEDR_ptr = (unsigned int *) LSC_BASE_RED_LEDS;
    *LEDR_ptr = 0;  ///Clear all LEDs.
}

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

    Task_t invert_task = 
    {
        .start_funcptr      = &clear,
        .execute_funcptr    = &invert,
        .stop_funcptr       = &clear,
        .cleanup_funcptr    = &clear,

        .last_time_updated  = Timer_getTime(&private_timer_context_ptr->timer_context, &current_time_value),
        .update_rate        = 100000000  * 4 // TODO --> Figure out rate
    };

    // initialise tasks
    invert_task.start_funcptr(1);

    /* Main Run Loop */

    while(1) {
        // Read the current time
        Timer_getTime(&private_timer_context_ptr->timer_context, &current_time_value);
        // Check if it is time to run each task

        if(true == Task_isReady(&invert_task, current_time_value))
        {
            invert_task.execute_funcptr(1);
        }
        
        // Make sure we clear the private timer interrupt flag if it is set
        Timer_checkOverflow(&private_timer_context_ptr->timer_context, true);
        // Finally, reset the watchdog timer.
        ResetWDT();
    }

    invert_task.stop_funcptr(1);
    invert_task.cleanup_funcptr(1);
}
