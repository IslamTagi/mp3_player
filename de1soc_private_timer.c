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
 
void private_timer_initialize(PrivateTimer_t* private_timer_ptr, uint32_t* base_address)
{
    private_timer_ptr->base_address_ptr = base_address;
    private_timer_ptr->load_ptr         = base_address + TIMER_BASE_LOAD_OFFSET;
    private_timer_ptr->value_ptr        = base_address + TIMER_BASE_VALUE_OFFSET;
    private_timer_ptr->control_ptr      = base_address + TIMER_BASE_CONTROL_OFFSET;
    private_timer_ptr->interrupt_ptr    = base_address + TIMER_BASE_INTERRUPT_OFFSET;
}

void private_timer_configure(PrivateTimer_t* private_timer_ptr, PrivateTimerControl_t timer_control, uint32_t load_value)
{
    *(private_timer_ptr->load_ptr) = load_value;
    *(private_timer_ptr->control_ptr) = timer_control.value;
}
 