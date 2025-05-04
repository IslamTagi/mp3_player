/* 
 * Application Context
 * ------------------------------
 * Description: 
 * Structure outlining all task contexts that need to get started.
 * These can be empty structs of their type or filled based on requirements
 * Definitions should include minimum information, as most of the task should be initialised within the start block of the task
 * This is mostly for setting registers etc that the tasks should not be hardcoding, including task parameters
 *
 * Author: Islam Mohamed
 *
 * Change Log:
 *
 * Date       | Changes
 * -----------+----------------------------------
 * 12.04.2025 | Creation of application context
 *
*/

#ifndef L5_APPLICATION__APPLICATION_CONTEXT_H_
#define L5_APPLICATION__APPLICATION_CONTEXT_H_

#include "DE1SoC_Addresses/DE1SoC_Addresses.h"
#include "l4_tasks/led_task.h"
#include "l4_tasks/audio_task.h"
#include "l4_tasks/button_task.h"
#include "l4_tasks/display_task.h"

// breaking coding conventions to match xmacro requirements
static LEDTask_t ApplicationContext_LED =
{
    .base_address_ptr = (uint32_t*)LSC_BASE_RED_LEDS,

};

static AudioTask_t ApplicationContext_Audio =
{
    .base_address_ptr = (uint32_t*)LSC_BASE_AUDIOCODEC,

};

static ButtonTask_t ApplicationContext_Button =
{
    .base_address_ptr = (uint32_t*)LSC_BASE_KEYS,

};

static DisplayTask_t ApplicationContext_Display =
{
    .gpio_address_ptr = (uint8_t*)LSC_BASE_GPIO_JP1,
    .screen_address_ptr = (uint32_t*)LSC_BASE_LT24HWDATA,
};

#endif /*L5_APPLICATION__APPLICATION_CONTEXT_H_*/
