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

#include "l1_hal/de1soc_private_timer.h"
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

TimerMode _PrivateTimer_getMode(PrivateTimer_t private_timer) 
{
    return private_timer.timer_mode;
}

uint32_t _PrivateTimerContext_getLoad(PrivateTimer_t private_timer)
{
    return *private_timer.load_ptr;
}

void _PrivateTimer_setMode(PrivateTimer_t* private_timer_ptr) 
{
    bool auto_reload = private_timer_ptr->control.parameters.auto_reload & BIT_MASK;
    TimerMode timer_mode = TIMER_MODE_ONESHOT;

    if(true == auto_reload)
    {
        timer_mode = TIMER_MODE_FREERUN;
        if(UINT32_MAX == _PrivateTimerContext_getLoad(*private_timer_ptr))
        {
            timer_mode = TIMER_MODE_EVENT;
        }
    }

    private_timer_ptr->timer_mode = timer_mode;
}

void _PrivateTimer_setLoad(PrivateTimer_t* private_timer_ptr, uint32_t load_value)
{
    *private_timer_ptr->load_ptr = load_value;
    _PrivateTimer_setMode(private_timer_ptr);
}

/* -----------------------------*/

static void _PrivateTimerContext_cleanup(PrivateTimerContext_t* private_timer_context_ptr ) 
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
        error_state = DriverContextAllocateWithCleanup(ptr_private_timer_context_ptr, &_PrivateTimerContext_cleanup);
        success = (false == ERR_IS_ERROR(error_state)); // fail if error state is error
    }

    if(true == success)
    {
        PrivateTimerContext_t* private_timer_context_ptr = *ptr_private_timer_context_ptr;
        private_timer_context_ptr->base_address = (volatile uint32_t*)base_address;
        private_timer_context_ptr->timer_context.ctx = private_timer_context_ptr;

        private_timer_context_ptr->timer_context.enable         = (TimerEnableFunc_t)&PrivateTimerContext_enable;
        private_timer_context_ptr->timer_context.disable        = (TimerDisableFunc_t)&PrivateTimerContext_disable;
        private_timer_context_ptr->timer_context.getLoad        = (TimerGetTimeFunc_t)&PrivateTimerContext_getLoad;
        private_timer_context_ptr->timer_context.getTime        = (TimerGetTimeFunc_t)&PrivateTimerContext_getTime;
        private_timer_context_ptr->timer_context.getRate        = (TimerGetRateFunc_t)&PrivateTimerContext_getRate;
        private_timer_context_ptr->timer_context.getMode        = (TimerGetModeFunc_t)&PrivateTimerContext_getMode;
        private_timer_context_ptr->timer_context.configure      = (TimerConfigureFunc_t)&PrivateTimerContext_configure;
        private_timer_context_ptr->timer_context.checkOverflow  = (TimerOverflowedFunc_t)&PrivateTimerContext_checkOverflow;

        _PrivateTimer_initialise(&private_timer_context_ptr->private_timer, private_timer_context_ptr->base_address);
        _PrivateTimer_configure(&private_timer_context_ptr->private_timer, control_register, load_value);
        _PrivateTimer_setMode(&private_timer_context_ptr->private_timer);
        
        //TODO (IT): check errors before confirming initialisation
        DriverContextSetInit(private_timer_context_ptr);
    }

    return error_state;
}

// timer driver functions
HpsErr_t PrivateTimerContext_enable(PrivateTimerContext_t* private_timer_context_ptr, uint32_t fraction)
{

    HpsErr_t error_state = DriverContextValidate(private_timer_context_ptr);
    if(ERR_SUCCESS == error_state && 0 != fraction)
    {
        _PrivateTimer_setLoad(&private_timer_context_ptr->private_timer,
                (*private_timer_context_ptr->private_timer.value_ptr)/fraction);
    }
    
    return error_state;
}

HpsErr_t PrivateTimerContext_disable(PrivateTimerContext_t* private_timer_context_ptr)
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

HpsErr_t PrivateTimerContext_getLoad(PrivateTimerContext_t* private_timer_context_ptr, uint32_t* load_value)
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
            load_value = (uint32_t*)_PrivateTimerContext_getLoad(private_timer_context_ptr->private_timer);
        }
    }
    
    return error_state;
}

HpsErr_t PrivateTimerContext_getTime(PrivateTimerContext_t* private_timer_context_ptr, uint32_t* time)
{
    HpsErr_t error_state = DriverContextValidate(private_timer_context_ptr);

    if(ERR_SUCCESS == error_state)
    {
        *time = (uint32_t)(*private_timer_context_ptr->private_timer.value_ptr);
    }

    return error_state;
}

HpsErr_t PrivateTimerContext_getRate(PrivateTimerContext_t* private_timer_context_ptr, uint32_t prescalar, uint32_t* rate)
{
    HpsErr_t error_state = DriverContextValidate(private_timer_context_ptr);

    if(ERR_SUCCESS == error_state)
    {
        if(UINT32_MAX != prescalar)
        {
            // append prescalar if not UINT32_MAX
            prescalar = private_timer_context_ptr->private_timer.control.parameters.prescaler;
        }

        // calculation from data sheet
        uint32_t period = ((prescalar + 1) * (_PrivateTimerContext_getLoad(private_timer_context_ptr->private_timer) + 1)) / PERIPHCLK;
        
        *rate = 1/period;
    }

    return error_state;
}

HpsErr_t PrivateTimerContext_getMode(PrivateTimerContext_t* private_timer_context_ptr, TimerMode* mode)
{
    HpsErr_t error_state = DriverContextValidate(private_timer_context_ptr);

    if(ERR_SUCCESS == error_state)
    {
        *mode = _PrivateTimer_getMode(private_timer_context_ptr->private_timer);
    }
    
    return error_state;
}

HpsErr_t PrivateTimerContext_configure(PrivateTimerContext_t* private_timer_context_ptr, TimerMode mode, 
    uint32_t prescalar, uint32_t load_value)
{
    HpsErr_t error_state = DriverContextValidate(private_timer_context_ptr);

    if(ERR_SUCCESS == error_state)
    {       
        switch(mode)
        {
            case TIMER_MODE_ONESHOT:
                private_timer_context_ptr->private_timer.control.parameters.auto_reload = 0b0;
                PrivateTimerContext_disable(private_timer_context_ptr);
                break;
            case TIMER_MODE_FREERUN:
                private_timer_context_ptr->private_timer.control.parameters.auto_reload = 0b1;
                break;
            case TIMER_MODE_EVENT:
                load_value = UINT32_MAX;
                private_timer_context_ptr->private_timer.control.parameters.auto_reload = 0b1;
                break;
            default:
                error_state = ERR_NOSUPPORT;
                break;
        }
    }
    
    if(ERR_SUCCESS == error_state)
    {
        private_timer_context_ptr->private_timer.control.parameters.prescaler = prescalar;
        _PrivateTimer_setLoad(&private_timer_context_ptr->private_timer, load_value);
        _PrivateTimer_setMode(&private_timer_context_ptr->private_timer);
    }
    
    return error_state;
}

HpsErr_t PrivateTimerContext_checkOverflow(PrivateTimerContext_t* private_timer_context_ptr, bool auto_clear)
{
    HpsErr_t error_state = DriverContextValidate(private_timer_context_ptr);

    if(ERR_SUCCESS == error_state)
    {
        bool flag_set = (true == (*private_timer_context_ptr->private_timer.interrupt_ptr & BIT_MASK));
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
