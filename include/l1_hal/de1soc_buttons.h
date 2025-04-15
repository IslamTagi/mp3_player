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
 * 14.04.2025 | Creation of driver
 *
*/

#ifndef L1_HAL__DE1SOC_BUTTONS_H_
#define L1_HAL__DE1SOC_BUTTONS_H_

#include <stdint.h>
#include <stdbool.h>
#include "Util/driver_timer.h"
#include "Util/error.h"

typedef enum
{
	BUTTON_STATE_UNDEFINED = -1,
	BUTTON_STATE_JUST_PRESSED,
	BUTTON_STATE_PRESSED,
	BUTTON_STATE_HELD,
	BUTTON_STATE_JUST_RELEASED,
	BUTTON_STATE_RELEASED,
} ButtonState_t;

typedef struct
{
	// Button Register
    volatile uint32_t* base_address_ptr;
    volatile uint32_t* load_ptr; // extra register for compatibility with multi-register controllers
    uint32_t shift; // acts as user friendly mask
    uint32_t last_pressed;
    ButtonState_t state;
} PushButton_t;

typedef struct
{
	// TODO (IT): Generalised button interface
} ButtonContext_t;

typedef struct
{
    DrvCtx_t header;
    volatile uint32_t* base_address;
    ButtonContext_t button_context;
    PushButton_t push_button;
} PushButtonContext_t;

#endif /*L1_HAL__DE1SOC_BUTTONS_H_*/
