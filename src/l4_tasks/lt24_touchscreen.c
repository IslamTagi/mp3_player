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
    TOUCHSCREEN_DIR_REG &= ~(1 << ADC_PENIRQN_BIT); // set ADC direction bit as LOW (INPUT). This turns on the touchscreen
}

bool Touchscreen_isPressed(void)
{
    uint32_t reg_value = TOUCHSCREEN_REG;
    return !(reg_value & (1 << ADC_PENIRQN_BIT));   // read ADC_PENIRQN_BIT
}

uint16_t touchscreen_read_channel(uint8_t command)
{
    uint16_t result = 0;

    TOUCHSCREEN_REG &= ~(1 << ADC_CSN); // cs low, begin spi communication

    TOUCHSCREEN_REG |= (1 << ADC_CSN); // cs high, end spi communication

}

uint16_t Touchscreen_readX(void);
uint16_t Touchscreen_readY(void);
