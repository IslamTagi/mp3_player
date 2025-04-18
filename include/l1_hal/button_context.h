/* 
 * Button Generalised Driver Interface
 * ------------------------------
 * Description: 
 * Generalised button driver interface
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

#ifndef L1_HAL__BUTTON_CONTEXT_H_
#define L1_HAL__BUTTON_CONTEXT_H_

#include <stdint.h>
#include <stdbool.h>
#include "Util/error.h"

#define HOLD_TIME 100000000u //TODO (IT): Modify 

typedef enum
{
    BUTTON_STATE_UNDEFINED = -1,
    BUTTON_STATE_RELEASED,
    BUTTON_STATE_JUST_RELEASED,
    BUTTON_STATE_JUST_PRESSED,
    BUTTON_STATE_PRESSED,
    BUTTON_STATE_HELD,
} ButtonState_t;

typedef HpsErr_t (*ButtonIsPressedFunction_t)(void* context, bool* is_pressed_ptr);
typedef HpsErr_t (*ButtonGetStateFunction_t)(void* context, ButtonState_t* button_state_ptr);
typedef HpsErr_t (*ButtonSetStateFunction_t)(void* context, ButtonState_t button_state);
typedef HpsErr_t (*ButtonGetLastPressedFunction_t)(void* context, uint32_t* last_pressed_ptr);
typedef HpsErr_t (*ButtonSetLastPressedFunction_t)(void* context, uint32_t last_pressed);
typedef HpsErr_t (*ButtonGenericFunction_t)(void* context, void* spare_parameter);

typedef struct
{
    void* context;
    ButtonIsPressedFunction_t is_pressed_funcptr;
    ButtonGetStateFunction_t get_state_funcptr;
    ButtonSetStateFunction_t set_state_funcptr;
    ButtonGetLastPressedFunction_t get_last_pressed_funcptr;
    ButtonSetLastPressedFunction_t set_last_pressed_funcptr;
    
    // configurable functions for button
    void* function_context;
    void* on_press_param_ptr;
    void* on_hold_param_ptr;
    void* on_release_param_ptr;
    ButtonGenericFunction_t on_press_funcptr;
    ButtonGenericFunction_t on_hold_funcptr;
    ButtonGenericFunction_t on_release_funcptr;
    
} ButtonContext_t;

static inline HpsErr_t ButtonContext_getState(ButtonContext_t* button, uint32_t current_time, ButtonState_t* state)
{
    HpsErr_t error_state = ERR_SUCCESS;
    bool success = true;

    if(NULL == button)
    {
        error_state = ERR_NULLPTR;
        success = false;
    }

    if( true == success && 
        (NULL == button->is_pressed_funcptr 	 ||
        NULL == button->get_state_funcptr 		 ||
        NULL == button->set_state_funcptr 		 ||
        NULL == button->get_last_pressed_funcptr ||
        NULL == button->set_last_pressed_funcptr))
    {
        error_state = ERR_NOSUPPORT;
        success = false;
    }

    if(true == success)
    {

        ButtonState_t new_state;
        button->get_state_funcptr(button->context, &new_state);
        ButtonState_t previous_state = new_state;
    
        bool currently_pressed;
        button->is_pressed_funcptr(button->context, &currently_pressed);
        
        uint32_t last_time;
        button->get_last_pressed_funcptr(button->context, &last_time);
        uint32_t time_elapsed = last_time - current_time;
    
        switch (previous_state)
        {
            case BUTTON_STATE_JUST_PRESSED:
                if(true == currently_pressed)
                {
                    new_state = BUTTON_STATE_PRESSED;
                }
                else
                {
                    new_state = BUTTON_STATE_JUST_RELEASED;
                }
                break;
            case BUTTON_STATE_PRESSED:
                if(true == currently_pressed && time_elapsed >= HOLD_TIME)
                {
                    new_state = BUTTON_STATE_HELD;
                    if(NULL != button->on_hold_funcptr &&
                        NULL != button->function_context &&
                        NULL != button->on_hold_param_ptr)
                    {
                        button->on_hold_funcptr(button->function_context, button->on_hold_param_ptr);
                    }
                }
                else if (false == currently_pressed)
                {
                    new_state = BUTTON_STATE_JUST_RELEASED;
                }
                break;
            case BUTTON_STATE_HELD:
                if(false == currently_pressed)
                {
                    new_state = BUTTON_STATE_JUST_RELEASED;
                }
                break;
            case BUTTON_STATE_JUST_RELEASED:
                if(true == currently_pressed)
                {
                    new_state = BUTTON_STATE_JUST_PRESSED;
                }
                else
                {
                    new_state = BUTTON_STATE_RELEASED;
                }
                break;
            case BUTTON_STATE_RELEASED:
                if(true == currently_pressed)
                {
                    new_state = BUTTON_STATE_JUST_PRESSED;
                }
                break;
            default:
                new_state = BUTTON_STATE_UNDEFINED;
                break;
        }
    
        if(BUTTON_STATE_JUST_PRESSED == new_state)
        {
            button->set_last_pressed_funcptr(button->context, current_time);
            if(NULL != button->on_press_funcptr &&
                NULL != button->function_context &&
                NULL != button->on_press_param_ptr)
            {
                button->on_press_funcptr(button->function_context, button->on_press_param_ptr);
            }
        }
        
        if(BUTTON_STATE_JUST_RELEASED == new_state)
        {
            if(NULL != button->on_release_funcptr &&
                NULL != button->function_context &&
                NULL != button->on_release_param_ptr)
            {
                button->on_release_funcptr(button->function_context, button->on_release_param_ptr);
            }
        }
    
        button->set_state_funcptr(button->context, new_state);
        *state = new_state;
    }

    return error_state;
}

static inline HpsErr_t ButtonContext_setFunctionContext(ButtonContext_t* button, void* function_context_ptr)
{
    HpsErr_t error_state = ERR_SUCCESS;
    bool success = true;

    if(NULL == button)
    {
        error_state = ERR_NULLPTR;
        success = false;
    }

    if( true == success)
    {
        button->function_context = function_context_ptr;
    }

    return error_state;
}

// on press functions on the transition into BUTTON_STATE_JUST_PRESSED
static inline HpsErr_t ButtonContext_setOnPress(ButtonContext_t* button,
                        void* on_press_param_ptr, ButtonGenericFunction_t generic_funcptr)
{
    HpsErr_t error_state = ERR_SUCCESS;
    bool success = true;

    if(NULL == button)
    {
        error_state = ERR_NULLPTR;
        success = false;
    }

    if(true == success)
    {
        button->on_press_param_ptr = on_press_param_ptr;
        button->on_press_funcptr = generic_funcptr;
    }

    return error_state;
}

// on press functions on the transition into BUTTON_STATE_JUST_RELEASED
static inline HpsErr_t ButtonContext_setOnRelease(ButtonContext_t* button,
                        void* on_release_param_ptr, ButtonGenericFunction_t generic_funcptr)
{
    HpsErr_t error_state = ERR_SUCCESS;
    bool success = true;

    if(NULL == button)
    {
        error_state = ERR_NULLPTR;
        success = false;
    }

    if(true == success)
    {
        button->on_release_param_ptr = on_release_param_ptr;
        button->on_release_funcptr = generic_funcptr;
    }

    return error_state;
}

// on press functions on the transition into BUTTON_STATE_HELD
static inline HpsErr_t ButtonContext_setOnHold(ButtonContext_t* button,
                        void* on_hold_param_ptr, ButtonGenericFunction_t generic_funcptr)
{
    HpsErr_t error_state = ERR_SUCCESS;
    bool success = true;

    if(NULL == button)
    {
        error_state = ERR_NULLPTR;
        success = false;
    }

    if(true == success)
    {
        button->on_hold_param_ptr =on_hold_param_ptr;
        button->on_hold_funcptr = generic_funcptr;
    }

    return error_state;
}



#endif /*L1_HAL__BUTTON_CONTEXT_H_*/
