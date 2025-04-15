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

typedef enum
{
	BUTTON_STATE_UNDEFINED = -1,
	BUTTON_STATE_RELEASED,
	BUTTON_STATE_JUST_RELEASED,
	BUTTON_STATE_JUST_PRESSED,
	BUTTON_STATE_PRESSED,
	BUTTON_STATE_HELD,
} ButtonState_t;

typedef struct
{
	// TODO (IT): Generalised button interface
} ButtonContext_t;


#endif /*L1_HAL__BUTTON_CONTEXT_H_*/
