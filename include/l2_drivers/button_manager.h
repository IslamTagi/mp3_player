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

#include "l1_hal/de1soc_buttons.h"

typedef struct
{
    size_t button_number;
    ButtonContext_t* button_context_ptr[DEFAULT_MAX_BUTTONS];
} ButtonManager_t;

void ButtonManager_initialise(ButtonManager_t* button_manager_ptr, size_t button_number, ButtonContext_t* button_context_ptr[]);


#endif /*L2_DRIVERS__BUTTON_MANAGER_H_*/
