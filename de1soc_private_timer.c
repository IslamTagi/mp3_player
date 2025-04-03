/* 
 * Private Timer Driver
 * ------------------------------
 * Description: 
 * Driver for the Private Timer in the DE1-SoC
 * Computer
 *
 * Author: Islam Mohamed
 *
 * Change Log:
 *
 * Date       | Changes
 * -----------+----------------------------------
 * 31.03.2025 | Creation of driver
 *
 */

#include "de1soc_private_timer.h"
 
void privateTimerInitialise(PrivateTimer_t* private_timer_ptr, uint32_t* base_address)
{
    private_timer_ptr->base_address_ptr = base_address;
    private_timer_ptr->load_ptr         = base_address + TIMER_BASE_LOAD_OFFSET;
    private_timer_ptr->value_ptr        = base_address + TIMER_BASE_VALUE_OFFSET;
    private_timer_ptr->control_ptr      = base_address + TIMER_BASE_CONTROL_OFFSET;
    private_timer_ptr->interrupt_ptr    = base_address + TIMER_BASE_INTERRUPT_OFFSET;
}

void privateTimerConfigure(PrivateTimer_t* private_timer_ptr, PrivateTimerControl_t timer_control, uint32_t load_value)
{
    *(private_timer_ptr->load_ptr) = load_value;
    *(private_timer_ptr->control_ptr) = timer_control.control_value;
}

void privateTimerCleanUp(PrivateTimer_t* private_timer_ptr)
{
    if (*private_timer_ptr->interrupt_ptr & 0x1) {
        // if the timer interrupt flag is set, clear the flag
        *private_timer_ptr->interrupt_ptr = 0x1;
    }
    PrivateTimerControl_t timer_control =
    {
        .parameters.timer_enable = 0b0,
        .parameters.auto_reload = 0b0,
        .parameters.irq_enable  = 0b0
    };
    privateTimerConfigure(private_timer_ptr, timer_control, 0xFFFFFFFF);
}
