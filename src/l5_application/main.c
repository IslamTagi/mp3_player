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

#include "l4_tasks/lt24_touchscreen.h"

//Include our images and the image layering files
#include "resources/images.h"
#include "l2_drivers/lt24_control.h"
#include "FPGA_PIO/FPGA_PIO.h"

#include <stdio.h>


//Main Function
int main(void)
{
    //Variables
    LT24Control_t display_ctrl;
    LT24Control_startDisplay(&display_ctrl);

    LT24Control_initialiseImage(mono, LAYER_LEVEL_BACKGROUND, 0, 320-250, 250, 185);
    LayeredImage_rotate90(&layered_images[image_number - 1]);

    LT24Control_initialiseImage(trio, LAYER_LEVEL_FRONT, 0, 0, 135, 240);
    LT24Control_initialiseImage(islamAndMe, LAYER_LEVEL_MIDDLE, 0, 0, 143, 320);
    LT24Control_executeDisplay(&display_ctrl, 1000000);

    LT24Control_clearAll(&display_ctrl);
    LT24Control_initialiseImage(karim, LAYER_LEVEL_BACKGROUND, 0, 0, 277, 240);
    LayeredImage_rotate90(&layered_images[image_number - 1]);
    LT24Control_executeDisplay(&display_ctrl, 1000000);
    LT24Control_initialiseImage(islamAndMe, LAYER_LEVEL_MIDDLE, 0, 0, 143, 320);
    LT24Control_executeDisplay(&display_ctrl, 1000000);

    LT24Control_initialiseImage(mono, LAYER_LEVEL_BACKGROUND, 0, 320-250, 185, 250);
    LayeredImage_rotate90(&layered_images[image_number - 1]);
    LT24Control_executeDisplay(&display_ctrl, 1000000);


    LT24Control_clearAll(&display_ctrl);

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

    // initialise touchscreen
    Touchscreen_init();

    /* Main Run Loop */

    while(1)
    {
        // Read the current time
        Timer_getTime(&private_timer_context_ptr->timer_context, &current_time_value);
        // Check if it is time to run each task

        if (Touchscreen_isPressed()) {
            printf("Touch detected!\n");
        }
        TaskManager_execute(&task_list, current_time_value);

        // Make sure we clear the private timer interrupt flag if it is set
        Timer_checkOverflow(&private_timer_context_ptr->timer_context, true);

        // Finally, reset the watchdog timer.
        ResetWDT();
    }

    TaskManager_stopAll(&task_list);
    TaskManager_cleanupAll(&task_list);
}
