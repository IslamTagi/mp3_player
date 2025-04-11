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

#define NUM_LEDS 10u

typedef enum
{
    LED_SHIFT_LEFT,
    LED_SHIFT_RIGHT
} StupidLedShift_t;
typedef struct
{
    volatile uint32_t* base_address_ptr;
    uint32_t* led_ptr;
    uint8_t current_bit; // describing which LED to turn on
    StupidLedShift_t shift_direction;
} StupidLED_t;

uint8_t StupidLED_getShift(uint8_t current_bit, StupidLedShift_t shift_direction)
{
    uint8_t shift_amount = 0;
    if(LED_SHIFT_RIGHT == shift_direction)
    {
        shift_amount = NUM_LEDS - (current_bit % NUM_LEDS) - 1;
    }
    else
    {
        shift_amount = (current_bit) % NUM_LEDS;
    }
    return shift_amount;
}


void StupidLED_start(void* stupid_context_ptr)
{
    StupidLED_t* stupid_led_ptr = (StupidLED_t*)stupid_context_ptr;
    stupid_led_ptr->led_ptr = (uint32_t*)stupid_led_ptr->base_address_ptr;
    stupid_led_ptr->current_bit = 0u; // start at bit 0
    stupid_led_ptr->current_bit = 0u; // start at bit 0
    *stupid_led_ptr->led_ptr = 0u; // clear led
    stupid_led_ptr->shift_direction = LED_SHIFT_LEFT;
}

void StupidLED_execute(void* stupid_context_ptr)
{
    StupidLED_t* stupid_led_ptr = (StupidLED_t*)stupid_context_ptr;
    uint32_t new_val;

    uint8_t shift_amount = StupidLED_getShift(stupid_led_ptr->current_bit - 1,
                            stupid_led_ptr->shift_direction); // previous
    *stupid_led_ptr->led_ptr &= ~(1u << shift_amount); // reset previous position

    shift_amount = StupidLED_getShift(stupid_led_ptr->current_bit, 
                            stupid_led_ptr->shift_direction);
    new_val = 1u << shift_amount;
    *stupid_led_ptr->led_ptr |= new_val; // or to not interfere with other executions
    stupid_led_ptr->current_bit++;
}


void StupidLED_stop(void* stupid_context_ptr)
{
    StupidLED_t* stupid_led_ptr = (StupidLED_t*)stupid_context_ptr;
    *stupid_led_ptr->led_ptr = 0u; // stop displaying
}

void StupidLED_cleanup(void* stupid_context_ptr)
{
    StupidLED_t* stupid_led_ptr = (StupidLED_t*)stupid_context_ptr;
    *stupid_led_ptr->led_ptr = 0u; // stop displaying
    stupid_led_ptr->current_bit = 0u;
    *stupid_led_ptr->base_address_ptr = 0u;
    free(stupid_context_ptr);
}

void StupidLED_setDirection(StupidLED_t* stupid_led_ptr, StupidLedShift_t shift_direction)
{
    stupid_led_ptr->shift_direction = shift_direction;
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

    StupidLED_t stupid_led =
    {
        .base_address_ptr = (uint32_t*)LSC_BASE_RED_LEDS
    };
    
    StupidLED_t led2 =
    {
        .base_address_ptr = (uint32_t*)LSC_BASE_RED_LEDS
    };

    uint32_t current_time = Timer_getTime(&private_timer_context_ptr->timer_context, &current_time_value);

    Task_t stupid_led_task = 
    {
        .start_funcptr      = &StupidLED_start,
        .execute_funcptr    = &StupidLED_execute,
        .stop_funcptr       = &StupidLED_stop,
        .cleanup_funcptr    = &StupidLED_cleanup,
        .task_context_ptr   = &stupid_led,

        .last_time_updated  = current_time,
        .update_rate        = 100000000 // TODO --> Figure out rate
    };

    Task_t led_task = {&led2, current_time, 100000000*4, 
                        &StupidLED_start, &StupidLED_execute, &StupidLED_stop, &StupidLED_cleanup};

    // initialise tasks
    Task_start(&stupid_led_task);
    Task_start(&led_task);

    StupidLED_setDirection(&stupid_led, LED_SHIFT_RIGHT); // move right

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
