/* 
 * Private Timer Driver
 * ------------------------------
 * Description: 
 * Driver for the Private Timer in the DE1-SoC
 * Computer
 *
 * Author: Islam Mohamed
 *
 * Change Log:
 *
 * Date       | Changes
 * -----------+----------------------------------
 * 31.03.2025 | Creation of driver
 *
*/

#ifndef L1_HAL__DE1SOC_PRIVATE_TIMER_H_
#define L1_HAL__DE1SOC_PRIVATE_TIMER_H_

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
        /* rest of memory unused*/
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


#endif /*L1_HAL__DE1SOC_PRIVATE_TIMER_H_*/
