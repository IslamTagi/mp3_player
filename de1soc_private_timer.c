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

HpsErr_t PrivateTimerContext_initialise(void* base_address, 
                                        PrivateTimerControl_t control_register, uint32_t load_value,
                                        PrivateTimerContext_t** ptr_private_timer_context_ptr)
{
    bool success = true;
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
        private_timer_context_ptr->timer_context.ctx = private_timer_context_ptr;

        private_timer_context_ptr->timer_context.enable         = (TimerEnableFunc_t)&PrivateTimer_enable;
        private_timer_context_ptr->timer_context.disable        = (TimerDisableFunc_t)&PrivateTimer_disable;
        private_timer_context_ptr->timer_context.getLoad        = (TimerGetTimeFunc_t)&PrivateTimer_getLoad;
        private_timer_context_ptr->timer_context.getTime        = (TimerGetTimeFunc_t)&PrivateTimer_getTime;
        private_timer_context_ptr->timer_context.getRate        = (TimerGetRateFunc_t)&PrivateTimer_getRate;
        private_timer_context_ptr->timer_context.checkOverflow  = (TimerOverflowedFunc_t)&PrivateTimer_checkOverflow;

        /* TimerDisableFunc_t    disable;
        TimerGetTimeFunc_t    getLoad;
        TimerGetTimeFunc_t    getTime;
        TimerGetRateFunc_t    getRate;
        TimerGetModeFunc_t    getMode;
        TimerOverflowedFunc_t checkOverflow;    
        TimerConfigureFunc_t  configure;  */

        _PrivateTimer_initialise(&private_timer_context_ptr->private_timer, private_timer_context_ptr->base_address);
        _PrivateTimer_configure(&private_timer_context_ptr->private_timer, control_register, load_value);
        
        //TODO (IT): check errors before confirming initialisation
        DriverContextSetInit(private_timer_context_ptr);
    }

    return error_state;
}

HpsErr_t PrivateTimer_setLoad(PrivateTimerContext_t* private_timer_context_ptr, uint32_t load_value)
{   
    HpsErr_t error_state = DriverContextValidate(private_timer_context_ptr);

    if(ERR_SUCCESS == error_state)
    {
        *private_timer_context_ptr->private_timer.load_ptr = load_value;
    }

    return error_state;
}

// timer driver functions
HpsErr_t PrivateTimer_enable(PrivateTimerContext_t* private_timer_context_ptr, uint32_t fraction)
{

    HpsErr_t error_state = DriverContextValidate(private_timer_context_ptr);
    if(ERR_SUCCESS == error_state && 0 != fraction)
    {
        *private_timer_context_ptr->private_timer.load_ptr = (*private_timer_context_ptr->private_timer.value_ptr)/fraction;
    }
    
    return error_state;
}

HpsErr_t PrivateTimer_disable(PrivateTimerContext_t* private_timer_context_ptr)
{
    HpsErr_t error_state = DriverContextValidate(private_timer_context_ptr);
    if(ERR_SUCCESS == error_state)
    {
        private_timer_context_ptr->private_timer.control.register_value = *private_timer_context_ptr->private_timer.control_ptr;
        private_timer_context_ptr->private_timer.control.parameters.timer_enable = false;
        *private_timer_context_ptr->private_timer.control_ptr = private_timer_context_ptr->private_timer.control.register_value;
    }
    
    return error_state;
}

HpsErr_t PrivateTimer_getLoad(PrivateTimerContext_t* private_timer_context_ptr, uint32_t* load_value)
{

    bool success = true;
    HpsErr_t error_state = ERR_SUCCESS;

    if(NULL == load_value)
    {
        error_state = ERR_NULLPTR;
        success = false;
    }

    if(true == success)
    {
        error_state = DriverContextValidate(private_timer_context_ptr);
        if(ERR_SUCCESS == error_state)
        {
            load_value = (uint32_t*)private_timer_context_ptr->private_timer.load_ptr;
        }
    }
    
    return error_state;
}

HpsErr_t PrivateTimer_getTime(PrivateTimerContext_t* private_timer_context_ptr, uint32_t* time)
{
    HpsErr_t error_state = DriverContextValidate(private_timer_context_ptr);

    if(ERR_SUCCESS == error_state)
    {
        *time = (uint32_t)(*private_timer_context_ptr->private_timer.value_ptr);
    }

    return error_state;
}

HpsErr_t PrivateTimer_getRate(PrivateTimerContext_t* private_timer_context_ptr, uint32_t prescalar, uint32_t* rate)
{
    HpsErr_t error_state = DriverContextValidate(private_timer_context_ptr);

    if(ERR_SUCCESS == error_state)
    {
        if(UINT32_MAX != prescalar)
        {
            // append prescalar if not UINT32_MAX
            prescalar = (uint32_t*)private_timer_context_ptr->private_timer.control.parameters.prescaler;
        }

        // calculation from data sheet
        uint32_t period = ((prescaler + 1) * (*private_timer_context_ptr->private_timer.load_ptr + 1)) / PERIPHCLK;
        
        *rate = 1/period;
    }

    return error_state;
}
HpsErr_t PrivateTimer_checkOverflow(PrivateTimerContext_t* private_timer_context_ptr, bool auto_clear)
{
    HpsErr_t error_state = DriverContextValidate(private_timer_context_ptr);

    if(ERR_SUCCESS == error_state)
    {
        bool flag_set = (true == (*private_timer_context_ptr->private_timer.interrupt_ptr & TIMER_BASE_INTERRUPT_MASK));
        if(true == flag_set)
        {
        	error_state = ERR_TRUE;
        }
        else
        {
        	error_state = ERR_FALSE;
        }

        if(true == auto_clear)
        {
            // clear interrupt flag
            *private_timer_context_ptr->private_timer.interrupt_ptr = 0x1; // cleared by writing 1 to interrupt register 
        }
    }
    
    return error_state;
}
