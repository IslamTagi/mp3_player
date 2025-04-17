/* 
 * Button Manager
 * ------------------------------
 * Description: 
 * Driver for several buttons with isolated tasks
 *
 * Author: Islam Mohamed
 *
 * Change Log:
 *
 * Date       | Changes
 * -----------+----------------------------------
 * 17.04.2025 | Creation of button manager
 *
*/

#include "l2_drivers/button_manager.h"

size_t _ButtonManager_getNumberButtons(ButtonManager_t button_manager)
{
    return button_manager.button_number;
}

size_t _ButtonManager_getNumberStates(ButtonManager_t button_manager)
{
    return button_manager.state_number;
}

void _ButtonManager_setFunctionContext(ButtonManager_t* button_manager_ptr, uint32_t button_id, void* function_context_ptr)
{
    if(button_id < _ButtonManager_getNumberButtons(*button_manager_ptr))
    {
        button_manager_ptr->button_context_ptr[button_id]->function_context = function_context_ptr;
    }
}

void _ButtonManager_setButtonStateFunction(ButtonManager_t* button_manager_ptr, uint32_t button_id, uint32_t state_id,
                                            ButtonFunctions_t* button_funcptr)
{
    if(button_id < _ButtonManager_getNumberButtons(*button_manager_ptr)
        && state_id < _ButtonManager_getNumberStates(*button_manager_ptr))
    {
        button_manager_ptr->button_functions[button_id][state_id] = button_funcptr;
    }
}

void _ButtonManager_setCurrentState(ButtonManager_t* button_manager_ptr, uint32_t* current_state_ptr)
{
    if(*current_state_ptr < _ButtonManager_getNumberStates(*button_manager_ptr))
    {
        button_manager_ptr->current_state_ptr = current_state_ptr;        
    }
}

void ButtonManager_initialise(ButtonManager_t* button_manager_ptr, 
                            size_t button_number, size_t state_number,
                            ButtonContext_t* button_context_ptr[])
{
    button_manager_ptr->button_number = button_number;
    button_manager_ptr->state_number = state_number;
    *button_manager_ptr->current_state_ptr = 0;

    for(size_t i=0; i<button_number;i++)
    {
       button_manager_ptr->button_context_ptr[i] = button_context_ptr[i];
    }
}

void ButtonManager_setAllFunctionContext(ButtonManager_t* button_manager_ptr, void* function_context_ptr)
{
    for(size_t i=0; i<_ButtonManager_getNumberButtons(*button_manager_ptr);i++)
    {
        _ButtonManager_setFunctionContext(button_manager_ptr, i, function_context_ptr);
    }
}

void ButtonManager_initialiseButtonFunctionList(ButtonManager_t* button_manager_ptr,
                    uint32_t button_id, ButtonFunctions_t* button_functions)
{
    for(size_t i=0; i<_ButtonManager_getNumberStates(*button_manager_ptr);i++)
    {
        _ButtonManager_setButtonStateFunction(button_manager_ptr, button_id, i, &button_functions[i]);
    }
}

void ButtonManager_setCurrentState(ButtonManager_t* button_manager_ptr, uint32_t* current_state_ptr)
{
    _ButtonManager_setCurrentState(button_manager_ptr, current_state_ptr);
}

void ButtonManager_updateButtonFunctions(ButtonManager_t* button_manager_ptr, void* function_param_ptr,
                                        uint32_t current_time, ButtonState_t* button_state)
{
    uint32_t system_state = *button_manager_ptr->current_state_ptr;

    for (uint8_t i = 0; i < _ButtonManager_getNumberButtons(*button_manager_ptr); i++)
    {
        ButtonContext_t* button_context_ptr = button_manager_ptr->button_context_ptr[i];
        ButtonContext_setOnPress(button_context_ptr,
            function_param_ptr,
            button_manager_ptr->button_functions[i][system_state]->press_funcptr);
        ButtonContext_setOnRelease(button_context_ptr,
            function_param_ptr,
            button_manager_ptr->button_functions[i][system_state]->release_funcptr);
        ButtonContext_setOnHold(button_context_ptr,
            function_param_ptr,
            button_manager_ptr->button_functions[i][system_state]->hold_funcptr);
        ButtonContext_getState(button_context_ptr,
            current_time,
            button_state); //TODO (IT): get state outside to handle errors --> individual button state
            
    }
}
