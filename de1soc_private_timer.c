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
 
void _PrivateTimer_initialise(PrivateTimer_t* private_timer_ptr, volatile uint32_t* base_address)
{
    //TODO (IT): Check if base address already full
    private_timer_ptr->base_address_ptr = base_address;
    private_timer_ptr->load_ptr         = base_address + TIMER_BASE_LOAD_OFFSET;
    private_timer_ptr->value_ptr        = base_address + TIMER_BASE_VALUE_OFFSET;
    private_timer_ptr->control_ptr      = base_address + TIMER_BASE_CONTROL_OFFSET;
    private_timer_ptr->interrupt_ptr    = base_address + TIMER_BASE_INTERRUPT_OFFSET;
}

void _PrivateTimer_configure(PrivateTimer_t* private_timer_ptr, PrivateTimerControl_t timer_control, uint32_t load_value)
{
    *(private_timer_ptr->load_ptr) = load_value;
    *(private_timer_ptr->control_ptr) = timer_control.register_value;
    private_timer_ptr->control = timer_control;
}

void _PrivateTimer_cleanUp(PrivateTimer_t* private_timer_ptr)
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
    _PrivateTimer_configure(private_timer_ptr, timer_control, 0xFFFFFFFF);
}

/* -----------------------------*/

static void _PrivateTimer_contextCleanup( PrivateTimerContext_t* private_timer_context_ptr ) 
{
    if(NULL != private_timer_context_ptr->base_address)
    {
        _PrivateTimer_cleanUp(&private_timer_context_ptr->private_timer);
    }
}

HpsErr_t PrivateTimer_contextInitialise(void* base_address, 
                                        PrivateTimerControl_t control_register, uint32_t load_value,
                                        TimerCtx_t* timer_context_ptr, PrivateTimerContext_t** ptr_private_timer_context_ptr)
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
    
    if(true == success)
    {
        error_state = DriverContextAllocateWithCleanup(ptr_private_timer_context_ptr, &_PrivateTimer_contextCleanup);
        success = (false == ERR_IS_ERROR(error_state)); // fail if error state is error
    }

    if(true == success)
    {
        PrivateTimerContext_t* private_timer_context_ptr = *ptr_private_timer_context_ptr;
        private_timer_context_ptr->base_address = (volatile uint32_t*)base_address;
        _PrivateTimer_initialise(&private_timer_context_ptr->private_timer, private_timer_context_ptr->base_address);
        _PrivateTimer_configure(&private_timer_context_ptr->private_timer, control_register, load_value);
        
        //TODO (IT): check errors before confirming initialisation
        DriverContextSetInit(private_timer_context_ptr);
    }

    return error_state;
}

HpsErr_t PrivateTimer_setLoad(PrivateTimerContext_t* private_timer_context, uint32_t load_value)
{   
    HpsErr_t error_state = DriverContextValidate(private_timer_context);

    if(ERR_SUCCESS == error_state)
    {
        *private_timer_context->private_timer.load_ptr = load_value;
    }

    return error_state;
}

HpsErr_t PrivateTimer_getValue(PrivateTimerContext_t* private_timer_context, uint32_t* timer_value)
{   
    HpsErr_t error_state = DriverContextValidate(private_timer_context);

    if(ERR_SUCCESS == error_state)
    {
        *timer_value = (uint32_t)(*private_timer_context->private_timer.value_ptr);
    }

    return error_state;
}
