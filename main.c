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

//Include our images and the image layering files
#include "images.h"
#include "FPGA_PIO/FPGA_PIO.h"
#include "LT24_Control.h"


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

    //Variables
    FPGAPIOCtx_t* gpio_ptr;   //pointer to the context struct of the gpio driver
    LT24Ctx_t* lt24_ptr;       //pointer to the context struct of the display driver
    LT24_startDisplay(&gpio_ptr, &lt24_ptr);         //passing the address of the pointer to the context struct of the gpio driver

    //testing images
    unsigned short karim_rot[240 * 277];
    unsigned short mono_rot[185 * 250];

    // image_ptr, LayerLevel_t image_layer, unsigned int x, unsigned int y, unsigned int width, unsigned int height)
    Image_rotate90(karim, karim_rot, 277, 240);
    Image_rotate90(mono, mono_rot, 250, 185);

    Image_init(mono_rot, LAYER_LEVEL_BACKGROUND, 0, 320-250, 185, 250);
    Image_init(trio, LAYER_LEVEL_FRONT, 0, 0, 135, 240);
    Image_init(islamAndMe, LAYER_LEVEL_MIDDLE, 0, 0, 143, 320);
    LT24_executeDisplay(&lt24_ptr, 1000000);

    LT24_clearAll(&lt24_ptr);
    Image_init(karim_rot, LAYER_LEVEL_BACKGROUND, 0, 0, 240, 277);
    LT24_executeDisplay(&lt24_ptr, 1000000);
    Image_init(islamAndMe, LAYER_LEVEL_MIDDLE, 0, 0, 143, 320);
    LT24_executeDisplay(&lt24_ptr, 1000000);
    Image_init(mono_rot, LAYER_LEVEL_BACKGROUND, 0, 320-250, 185, 250);
    LT24_executeDisplay(&lt24_ptr, 1000000);

    LT24_clearAll(&lt24_ptr);

    ResetWDT();
    while (1) {
        ResetWDT(); //Just reset the watchdog.
    }
    
    /*PrivateTimerControl_t timer_control =
    {
        .parameters.timer_enable = 0b1,
        .parameters.auto_reload = 0b1
    };
    PrivateTimerContext_t* private_timer_context_ptr;
    uint32_t current_time_value = 0;
    PrivateTimerContext_initialise(LSC_BASE_PRIV_TIM, timer_control, UINT32_MAX, &private_timer_context_ptr);
    
    // Local Variables
    const unsigned int taskCount = 4;
    unsigned int taskID = 0;
    unsigned int taskLastTime[taskCount];
    unsigned int taskInterval[taskCount];
    TaskFunction taskFunctions[taskCount] = {&toggle,&toggle,&toggle,&invert};

    //Initialise task values
    for (taskID = 0; taskID < taskCount; taskID++) {
        Timer_getTime(&private_timer_context_ptr->timer_context, &current_time_value);
        taskLastTime[taskID] = current_time_value;
        taskInterval[taskID] = 100000000 * (1 << taskID); //Make up some intervals
    }
    clear(0);

    // Main Run Loop

    while(1) {
        // Read the current time
        Timer_getTime(&private_timer_context_ptr->timer_context, &current_time_value);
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
        Timer_checkOverflow(&private_timer_context_ptr->timer_context, true);
        // Finally, reset the watchdog timer.
        ResetWDT();
    }
    */
}
