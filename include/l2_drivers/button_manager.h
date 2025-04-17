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

#ifndef L2_DRIVERS__BUTTON_MANAGER_H_
#define L2_DRIVERS__BUTTON_MANAGER_H_

#define DEFAULT_MAX_BUTTONS 10
#define DEFAULT_MAX_STATES 20

#include "l1_hal/de1soc_buttons.h"


typedef struct
{
    uint32_t system_state;
    ButtonGenericFunction_t press_funcptr;
    ButtonGenericFunction_t release_funcptr;
    ButtonGenericFunction_t hold_funcptr;
} ButtonFunctions_t;

typedef struct
{
    size_t button_number;
    size_t state_number;
    uint32_t* current_state_ptr;
    ButtonContext_t* button_context_ptr[DEFAULT_MAX_BUTTONS];
    ButtonFunctions_t* button_functions[DEFAULT_MAX_BUTTONS][DEFAULT_MAX_STATES];
} ButtonManager_t;

void ButtonManager_initialise(ButtonManager_t* button_manager_ptr, 
                            size_t button_number, size_t state_number,
                            ButtonContext_t* button_context_ptr[]);
void ButtonManager_setAllFunctionContext(ButtonManager_t* button_manager_ptr, void* function_context_ptr);

void ButtonManager_initialiseButtonFunctionList(ButtonManager_t* button_manager_ptr,
                                        uint32_t button_id, ButtonFunctions_t* button_functions[]);

void ButtonManager_setCurrentState(ButtonManager_t* button_manager_ptr, uint32_t* current_state_ptr);

void ButtonManager_updateButtonFunctions(ButtonManager_t* button_manager_ptr, void* function_parm_ptr,
    uint32_t current_time, ButtonState_t* button_state);

#endif /*L2_DRIVERS__BUTTON_MANAGER_H_*/
