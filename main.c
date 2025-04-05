/*
 * Simple Task Scheduler Example
 * ------------------------------
 *
 * This program shows how to create a function pointer
 * It also shows how to use an array of pointers to build a simple task scheduler.
 */
#include "Util/watchdog.h"
#include "DE1SoC_Addresses/DE1SoC_Addresses.h"
#include "de1soc_private_timer.h"
#include "Util/driver_timer.h"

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
    TimerCtx_t* timer_context_ptr;
    PrivateTimer_contextInitialise(LSC_BASE_PRIV_TIM, timer_control, 0xFFFFFFFF, timer_context_ptr, &private_timer_context_ptr);
        
    /* Local Variables */
    const unsigned int taskCount = 4;
    unsigned int taskID = 0;
    unsigned int taskLastTime[taskCount];
    unsigned int taskInterval[taskCount];
    TaskFunction taskFunctions[taskCount] = {&toggle,&toggle,&toggle,&invert};

    //Initialise task values
    for (taskID = 0; taskID < taskCount; taskID++) {
        PrivateTimer_getValue(private_timer_context_ptr, &current_time_value);
        taskLastTime[taskID] = current_time_value;
        taskInterval[taskID] = 100000000 * (1 << taskID); //Make up some intervals
    }
    clear(0);

    /* Main Run Loop */

    while(1) {
        // Read the current time
        PrivateTimer_getValue(private_timer_context_ptr, &current_time_value);
        unsigned int currentTimerValue = current_time_value;
        // Check if it is time to run each task
        for (taskID = 0; taskID < taskCount; taskID++) {
            if ((taskLastTime[taskID] - currentTimerValue) >= taskInterval[taskID]) {
                // When the task is ready to be run, call function, taskID is param
                taskFunctions[taskID](taskID);
                // To avoid accumulation errors, we make sure to mark the last time
                // the task was run as when we expected to run it. Counter is going
                // down, so subtract the interval from the last time.
                taskLastTime[taskID] = taskLastTime[taskID] - taskInterval[taskID];
            }
        }
        // Make sure we clear the private timer interrupt flag if it is set
        if (*private_timer_context_ptr->private_timer.interrupt_ptr & 0x1) {
            // If the timer interrupt flag is set, clear the flag
            *private_timer_context_ptr->private_timer.interrupt_ptr = 0x1;
        }
        // Finally, reset the watchdog timer.
        ResetWDT();
    }
}
