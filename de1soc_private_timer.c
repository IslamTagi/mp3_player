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
#include "Util/bit_helpers.h"
 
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

/* -----------------------------*/

// static void _privateTimerContextCleanup( PrivateTimerContext_t* timer_context ) 
// {
//     if(NULL != timer_context->base_address)
//     {
//         privateTimerCleanUp(timer_context->private_timer);
//     }
// }

HpsErr_t privateTimerContextInitialise(void* base_address, PrivateTimerControl_t control_register, PrivateTimerContext_t** timer_context_ptr)
{
    _Bool success = true;
    HpsErr_t error_state = ERR_SUCCESS;
    if(NULL == base_address && true == success)
    {
        error_state = ERR_NULLPTR;
        success = false;
    }
     
    if(false == pointerIsAligned(base_address, sizeof(unsigned int))
        && true == success)
    {
        error_state = ERR_ALIGNMENT;
        success = false;
    }
    
    // if(true == success)
    // {
    //     HpsErr_t status = DriverContextAllocateWithCleanup(timer_context_ptr, &_privateTimerContextCleanup);
    // }
    
}
