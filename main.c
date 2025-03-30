/*
 * Simple Task Scheduler Example
 * ------------------------------
 *
 * This program shows how to create a function pointer
 * It also shows how to use an array of pointers to build a simple task scheduler.
 */
#include "Util/watchdog.h"
#include "DE1SoC_Addresses/DE1SoC_Addresses.h"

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

typedef struct
{
	// ARM A9 Private Timer Registers
	uint32_t* base_address_ptr;
	uint32_t* load_ptr;
	uint32_t* value_ptr;
	uint32_t* control_ptr;
	uint32_t* interrupt_ptr;
} PrivateTimer_t;

typedef union {
    uint32_t value;
    struct {
        uint8_t timer_enable : 1; // enables timer to decrease normally
        uint8_t auto_reload : 1; // 0b0 for one shot mode, 0b1 for auto-reload once counter reach 0 
        uint8_t irq_enable : 1; // if 0b1 interrupt id 29 is set as pending when event flag set
        uint8_t unk_sbzp : 5; 
        uint8_t prescaler : 8; // prescaler for modifying clock 
    } parameters;
} PrivateTimerControl_t;

// initialize timer
void private_timer_initialize(PrivateTimer_t* private_timer_ptr, uint32_t* base_address)
{
    private_timer_ptr->base_address_ptr = base_address;
    private_timer_ptr->load_ptr         = base_address + (0x00/sizeof(uint32_t));
    private_timer_ptr->value_ptr        = base_address + (0x04/sizeof(uint32_t));
    private_timer_ptr->control_ptr      = base_address + (0x08/sizeof(uint32_t));
    private_timer_ptr->interrupt_ptr    = base_address + (0x0C/sizeof(uint32_t));
}

//
void private_timer_configure(PrivateTimer_t* private_timer_ptr, PrivateTimerControl_t timer_control, uint32_t load_value)
{
    *(private_timer_ptr->load_ptr) = load_value;
    *(private_timer_ptr->control_ptr) = timer_control.value;
}

//Main Function
int main(void) {

    PrivateTimer_t private_timer;
    private_timer_initialize(&private_timer, LSC_BASE_PRIV_TIM);
        
    /* Local Variables */
    const unsigned int taskCount = 4;
    unsigned int taskID = 0;
    unsigned int taskLastTime[taskCount];
    unsigned int taskInterval[taskCount];
    TaskFunction taskFunctions[taskCount] = {&toggle,&toggle,&toggle,&invert};

    //Initialise task values
    for (taskID = 0; taskID < taskCount; taskID++) {
        taskLastTime[taskID] = *private_timer.value_ptr;      //All tasks start now
        taskInterval[taskID] = 100000000 * (1 << taskID); //Make up some intervals
    }
    clear(0);
    // Configure the ARM Private Timer
    PrivateTimerControl_t timer_control = 
    {   
        .parameters.timer_enable = 0b1, 
        .parameters.auto_reload = 0b1 
    };
    //private_timer_configure(&private_timer, timer_control, 0xFFFFFFFF);
    *private_timer.load_ptr      = 0xFFFFFFFF; 
    *private_timer.control_ptr   = (0 << 8) | (0 << 2) | (1 << 1) | (1 << 0);

    /* Main Run Loop */

    while(1) {
        // Read the current time
        unsigned int currentTimerValue = *private_timer.value_ptr;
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
        if (*private_timer.interrupt_ptr & 0x1) {
            // If the timer interrupt flag is set, clear the flag
            *private_timer.interrupt_ptr = 0x1;
        }
        // Finally, reset the watchdog timer.
        ResetWDT();
    }
}
