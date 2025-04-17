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

size_t _ButtonManager_getNumber(ButtonManager_t button_manager)
{
    return button_manager.button_number;
}

void ButtonManager_initialise(ButtonManager_t* button_manager_ptr, size_t button_number, ButtonContext_t* button_context_dptr[])
{
    button_manager_ptr->button_number = button_number;
    for(size_t i=0; i<button_number;i++)
    {
       button_manager_ptr->button_context_ptr[i] = button_context_dptr[i];
    }
}
