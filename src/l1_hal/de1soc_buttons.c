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

#define MAX_BUTTONS 4
#define PUSH_BUTTON_BASE_LOAD_OFFSET 0x00/sizeof(uint32_t)
#define HOLD_TIME 1000u //TODO (IT): Modify 

#include "Util/bit_helpers.h"
#include "l1_hal/de1soc_buttons.h"

void _PushButton_initialise(PushButton_t* push_button_ptr, volatile uint32_t* base_address_ptr)
{
    push_button_ptr->base_address_ptr = base_address_ptr;
    push_button_ptr->load_ptr = base_address_ptr + PUSH_BUTTON_BASE_LOAD_OFFSET;
}

bool _PushButton_configure(PushButton_t* push_button_ptr, uint32_t button_select)
{
    bool success = true;
    if(button_select <= MAX_BUTTONS)
    {
        push_button_ptr->shift = button_select-1; //shift by 0 for button 1
        push_button_ptr->state = BUTTON_STATE_UNDEFINED;
    }
    else
    {
        success = false;
    }
    return success;
}

// TODO (IT): make function pointer of ButtonContext_t
bool _PushButton_getIsPressed(PushButton_t* push_button_ptr)
{
    return *push_button_ptr->load_ptr & (0b1 << push_button_ptr->shift); // get button state for current button
}

// TODO (IT): move logic to ButtonContext_t
bool _PushButton_getState(PushButton_t* push_button_ptr, uint32_t current_time)
{
    ButtonState_t new_state = BUTTON_STATE_UNDEFINED; // set if does not match one of conditions
    static ButtonState_t previous_state = BUTTON_STATE_UNDEFINED;

    bool currently_pressed = _PushButton_getIsPressed(push_button_ptr);
    uint32_t time_elapsed = push_button_ptr->last_pressed - current_time;
    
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
            }
            else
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
        push_button_ptr->last_pressed = current_time;
    }

    push_button_ptr->state = new_state;
    previous_state = new_state;

    return new_state;
}
