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

#ifndef TOUCHSCREEN_H
#define TOUCHSCREEN_H

#include <stdint.h>
#include <stdbool.h>

#define TOUCHSCREEN_BASE 0xFF200060
#define TOUCHSCREEN_DIR  0xFF200064 // ADC direction bits


/* LCD PIO interface is 32-bits, bits 24-31 relate to the touchscreen
* 31-30: empty
* 29: ADC_PEMIRQON
* 28: ADC_DOUT
* 27: ADC_BUSY
* 26: ADC_DIN
* 25: ADC_CSn
* 24: ADC_DCLK
*/

#define ADC_CLK          24
#define ADC_CSN          25
#define ADC_DIN          26
#define ADC_DOUT         28
#define ADC_PENIRQN_BIT  29

#define TOUCHSCREEN_REG (*(volatile uint32_t*)TOUCHSCREEN_BASE)
#define TOUCHSCREEN_DIR_REG (*(volatile uint32_t*)TOUCHSCREEN_DIR)

void Touchscreen_init(void);
bool Touchscreen_isPressed(void);
uint16_t Touchscreen_readChannel(uint8_t command);
uint16_t Touchscreen_readX(void);
uint16_t Touchscreen_readY(void);

#endif
