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

#ifndef L1_HAL__DE1SOC_BUTTONS_H_
#define L1_HAL__DE1SOC_BUTTONS_H_

#include <stdint.h>
#include <stdbool.h>
#include "Util/error.h"
#include "l1_hal/button_context.h"

typedef struct
{
	// Button Register
    volatile uint32_t* base_address_ptr;
    volatile uint32_t* load_ptr; // extra register for compatibility with multi-register controllers
    uint32_t shift; // acts as user friendly mask
    uint32_t last_pressed;
    ButtonState_t state;
} PushButton_t;

// typedef struct
// {
//     DrvCtx_t header;
//     volatile uint32_t* base_address;
//     ButtonContext_t button_context;
//     PushButton_t push_button;
// } PushButtonContext_t;

// TODO (IT): Remove
void _PushButton_initialise(PushButton_t* push_button_ptr, volatile uint32_t* base_address_ptr);
bool _PushButton_configure(PushButton_t* push_button_ptr, uint32_t button_select);
ButtonState_t ButtonContext_getState(PushButton_t* push_button_ptr, uint32_t current_time);


#endif /*L1_HAL__DE1SOC_BUTTONS_H_*/
