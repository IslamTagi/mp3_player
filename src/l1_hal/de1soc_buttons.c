/* 
 * Button Hardware Abstraction Layer
 * ------------------------------
 * Description: 
 * Driver for buttons on DE1SOC board
 *
 * Author: Islam Mohamed
 *
 * Change Log:
 *
 * Date       | Changes
 * -----------+----------------------------------
 * 15.04.2025 | Creation of driver
 *
*/

#define MAX_PUSH_BUTTONS 4
#define PUSH_BUTTON_BASE_LOAD_OFFSET 0x00/sizeof(uint32_t)

#include "Util/bit_helpers.h"
#include "l1_hal/de1soc_buttons.h"

/* De1SoC Push Button Start */

void _PushButton_initialise(PushButton_t* push_button_ptr, volatile uint32_t* base_address_ptr)
{
    push_button_ptr->base_address_ptr = base_address_ptr;
    push_button_ptr->load_ptr = base_address_ptr + PUSH_BUTTON_BASE_LOAD_OFFSET;
}

bool _PushButton_configure(PushButton_t* push_button_ptr, uint32_t button_select)
{
    bool success = true;
    if(button_select <= MAX_PUSH_BUTTONS)
    {
        push_button_ptr->shift = button_select-1; //shift by 0 for button 1
        push_button_ptr->state = BUTTON_STATE_RELEASED;
    }
    else
    {
        success = false;
    }
    return success;
}

void _PushButton_cleanup(PushButton_t* push_button_ptr)
{
    push_button_ptr->state = BUTTON_STATE_UNDEFINED;
    push_button_ptr->last_pressed = 0;
    push_button_ptr->shift = 0;
}

bool _PushButton_getIsPressed(PushButton_t push_button)
{
    return *push_button.load_ptr & (0b1 << push_button.shift); // get button state for current button
}

uint32_t _PushButton_getLastPressed(PushButton_t push_button)
{
    return push_button.last_pressed;
}

void _PushButton_setLastPressed(PushButton_t* push_button_ptr, uint32_t time_pressed)
{
    push_button_ptr->last_pressed = time_pressed;
}

ButtonState_t _PushButton_getState(PushButton_t push_button)
{
    return push_button.state;
}

void _PushButton_setState(PushButton_t* push_button_ptr, ButtonState_t new_state)
{
    push_button_ptr->state = new_state;
}

/* De1SoC Push Button End */

/* Context Functions */
static void _PushButtonContext_cleanup(PushButtonContext_t* push_button_context_ptr) 
{
    if(NULL != push_button_context_ptr->base_address)
    {
        _PushButton_cleanup(&push_button_context_ptr->push_button);
    }
}

HpsErr_t _PushButtonContext_getIsPressed(PushButtonContext_t* push_button_context_ptr, bool* is_pressed_ptr)
{
    HpsErr_t error_state = DriverContextValidate(push_button_context_ptr);

    if(ERR_SUCCESS == error_state)
    {
        *is_pressed_ptr = _PushButton_getIsPressed(push_button_context_ptr->push_button);
    }
    
    return error_state;
}

HpsErr_t _PushButtonContext_getState(PushButtonContext_t* push_button_context_ptr, ButtonState_t* button_state_ptr)
{
    HpsErr_t error_state = DriverContextValidate(push_button_context_ptr);

    if(ERR_SUCCESS == error_state)
    {
        *button_state_ptr = _PushButton_getState(push_button_context_ptr->push_button);
    }
    
    return error_state;
}

HpsErr_t _PushButtonContext_setState(PushButtonContext_t* push_button_context_ptr, ButtonState_t button_state)
{
    HpsErr_t error_state = DriverContextValidate(push_button_context_ptr);

    if(ERR_SUCCESS == error_state)
    {
        _PushButton_setState(&push_button_context_ptr->push_button, button_state);
    }
    
    return error_state;
}

HpsErr_t _PushButtonContext_getLastPressed(PushButtonContext_t* push_button_context_ptr, uint32_t* last_pressed_ptr)
{
    HpsErr_t error_state = DriverContextValidate(push_button_context_ptr);

    if(ERR_SUCCESS == error_state)
    {
        *last_pressed_ptr = _PushButton_getLastPressed(push_button_context_ptr->push_button);
    }
    
    return error_state;
}

HpsErr_t _PushButtonContext_setLastPressed(PushButtonContext_t* push_button_context_ptr, uint32_t last_pressed)
{
    HpsErr_t error_state = DriverContextValidate(push_button_context_ptr);

    if(ERR_SUCCESS == error_state)
    {
        _PushButton_setLastPressed(&push_button_context_ptr->push_button, last_pressed);
    }
    
    return error_state;
}

HpsErr_t PushButtonContext_initialise(PushButtonContext_t** push_button_context_dptr,
                                    void* base_address, uint32_t button_select)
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
        error_state = DriverContextAllocateWithCleanup(push_button_context_dptr, &_PushButtonContext_cleanup);
        success = (false == ERR_IS_ERROR(error_state)); // fail if error state is error
    }

    if(true == success)
    {
        PushButtonContext_t* push_button_context_ptr = *push_button_context_dptr;
        _PushButton_initialise(&push_button_context_ptr->push_button, base_address);
        push_button_context_ptr->button_context.context = push_button_context_ptr;

        push_button_context_ptr->button_context.is_pressed_funcptr          = (ButtonIsPressedFunction_t)&_PushButtonContext_getIsPressed;
        push_button_context_ptr->button_context.get_state_funcptr           = (ButtonGetStateFunction_t)&_PushButtonContext_getState;
        push_button_context_ptr->button_context.set_state_funcptr           = (ButtonSetStateFunction_t)&_PushButtonContext_setState;
        push_button_context_ptr->button_context.get_last_pressed_funcptr    = (ButtonGetLastPressedFunction_t)&_PushButtonContext_getLastPressed;
        push_button_context_ptr->button_context.set_last_pressed_funcptr    = (ButtonSetLastPressedFunction_t)&_PushButtonContext_setLastPressed;

        _PushButton_configure(&push_button_context_ptr->push_button, button_select);
        
        //TODO (IT): check errors before confirming initialisation
        DriverContextSetInit(push_button_context_ptr);
    }

    return error_state;
}

/* End of Context */
