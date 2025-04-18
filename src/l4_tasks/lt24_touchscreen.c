/*
 * LT24 Touchscreen
 * ------------------------------
 * Description:
 * Initializing the touchscreen to be used as the method of user interaction with system
 *
 * Author: Abdelkarim Deesi
 *
 * Change Log:
 *
 * Date       | Changes
 * -----------+----------------------------------
 * 18.04.2025 | Creation of lt24 touchscreen
 *
*/

#include "l4_tasks/lt24_touchscreen.h"

void Touchscreen_init(void)
{
    TOUCHSCREEN_DIR_REG &= ~(1 << ADC_PENIRQN_BIT); // set ADC direction bit as LOW (INPUT)
}

bool Touchscreen_isPressed(void)
{
    uint32_t reg_value = TOUCHSCREEN_REG;
    return !(reg_value & (1 << ADC_PENIRQN_BIT));   // read ADC_PENIRQn_BIT
}
