/* 
 * LCD LT24 Driver
 * ------------------------------
 * Description: 
 * Driver for the Private Timer in the DE1-SoC
 * Computer
 *
 * Author: Sergio Lopez Rubio
 *
 * Change Log:
 *
 * Date       | Changes
 * -----------+----------------------------------
 * 06.04.2025 | Creation of driver
 *
 */

#ifndef DE1SOC_PRIVATE_TIMER_H_
#define DE1SOC_PRIVATE_TIMER_H_

#include <stdint.h>
#include <stdbool.h>
#include "Util/driver_timer.h"
#include "Util/error.h"

#define TIMER_BASE_LOAD_OFFSET      0x00/sizeof(uint32_t)
#define TIMER_BASE_VALUE_OFFSET     0x04/sizeof(uint32_t)
#define TIMER_BASE_CONTROL_OFFSET   0x08/sizeof(uint32_t)
#define TIMER_BASE_INTERRUPT_OFFSET 0x0C/sizeof(uint32_t)

#define BIT_MASK                    0x1
#define PERIPHCLK                   300u

/*
typedef union 
{
    // ARM A9 Private Timer Control Register
    uint32_t register_value;
    struct {
        uint8_t timer_enable    : 1;  // enables timer to decrease normally
        uint8_t auto_reload     : 1;  // 0b0 for one shot mode, 0b1 for auto-reload once counter reach 0
        uint8_t irq_enable      : 1;  // if 0b1 interrupt id 29 is set as pending when event flag set
        uint8_t unk_sbzp        : 5;
        uint8_t prescaler       : 8;  // prescaler for modifying clock
    } parameters;
} PrivateTimerControl_t;

typedef struct
{
	// ARM A9 Private Timer Registers
    volatile uint32_t* base_address_ptr;
    volatile uint32_t* load_ptr;
    volatile uint32_t* value_ptr;
    volatile uint32_t* control_ptr;
    volatile uint32_t* interrupt_ptr;
    // Parameters of control register
    PrivateTimerControl_t control;
    TimerMode timer_mode;
} PrivateTimer_t;

typedef struct
{
    DrvCtx_t header;
    volatile uint32_t* base_address;
    TimerCtx_t timer_context;
    PrivateTimer_t private_timer;
} PrivateTimerContext_t;
*/
typedef union 
{
    // ARM A9 Private Timer Control Register
    uint32_t register_value;
    struct 
    {
        struct
        {
            struct
            {
                uint32_t data   : 16;   // Bits 0–15: pixel data
                uint32_t wr_n   : 1;    // Write Enable (active low). Data is written into the LCD on a rising edge. 
                uint32_t rs     : 1;    // 
                uint32_t rd_n   : 1;    // Read Enable (active low). Data is read from the LCD on a rising edge
                uint32_t cs_n   : 1;    // Chip Select (active low) Interface is enabled when low.
            } command_data;

            uint32_t reset_n    : 1;    // Reset (active low). Module resets when low
            uint32_t lcd_on     : 1;    // LCD Backlight Enable. Illuminated when high
            uint32_t reserved   : 1;    // nothing 
            uint32_t lcd_hw_opt : 1;    // Bit 23
        } pio;
        uint32_t unused_touch   : 8;
    } parameters;
} LT24DisplayPIO_t;

LT24DisplayPIO_t lt24display_pio;
lt24display_pio.parameters.pio.command_data.wrn;

typedef struct
{
	// ARM A9 Private Timer Registers
    volatile uint32_t* base_address_ptr;
    volatile uint32_t* load_ptr;
    volatile uint32_t* value_ptr;
    volatile uint32_t* control_ptr;
    volatile uint32_t* interrupt_ptr;
    // Parameters of control register
    LT24DisplayPIO_t pio;
} LT24Display_t;

typedef struct
{
    DrvCtx_t header;
    volatile uint32_t* base_address;//hhh
    GpioCtx_t* gpio_context;
} LT24DisplayContext_t;

/* -----------------------------*/
HpsErr_t PrivateTimerContext_initialise(void* base_address, 
                                        PrivateTimerControl_t control_register, uint32_t load_value,
                                        PrivateTimerContext_t** ptr_private_timer_context_ptr);

// timer driver functions
HpsErr_t PrivateTimerContext_enable(PrivateTimerContext_t* private_timer_context_ptr, uint32_t fraction);
HpsErr_t PrivateTimerContext_disable(PrivateTimerContext_t* private_timer_context_ptr);
HpsErr_t PrivateTimerContext_getLoad(PrivateTimerContext_t* private_timer_context_ptr, uint32_t* load_value);
HpsErr_t PrivateTimerContext_getTime(PrivateTimerContext_t* private_timer_context_ptr, uint32_t* time);
HpsErr_t PrivateTimerContext_getRate(PrivateTimerContext_t* private_timer_context_ptr, uint32_t prescalar, uint32_t* rate);
HpsErr_t PrivateTimerContext_getMode(PrivateTimerContext_t* private_timer_context_ptr, TimerMode* mode);
HpsErr_t PrivateTimerContext_configure(PrivateTimerContext_t* private_timer_context_ptr, TimerMode mode, 
                                    uint32_t prescalar, uint32_t load_value);
HpsErr_t PrivateTimerContext_checkOverflow(PrivateTimerContext_t* private_timer_context_ptr, bool auto_clear);


#endif /*DE1SOC_PRIVATE_TIMER_H_*/
