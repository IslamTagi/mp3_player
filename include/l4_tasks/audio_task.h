/* 
 * Audio Task
 * ------------------------------
 * Description: 
 * Processes audio data and sends it to the audio driver for playback.
 *
 * Author: Ryan Jamal
 *
 * Change Log:
 *
 * Date       | Changes
 * -----------+----------------------------------
 * 14.04.2025 | Creation of audio task
 *
*/

#ifndef L4_TASKS__AUDIO_TASK_H_
#define L4_TASKS__AUDIO_TASK_H_

#include "Util/watchdog.h"
#include "Util/macros.h"
#include "DE1SoC_Addresses/DE1SoC_Addresses.h"
#include "DE1SoC_WM8731/DE1SoC_WM8731.h"
#include "HPS_GPIO/HPS_GPIO.h"
#include "HPS_I2C/HPS_I2C.h"
#include "FPGA_PIO/FPGA_PIO.h"
#include <math.h>
#include <stdlib.h>
#include "Util/bit_helpers.h"
#include "Util/error.h"
#include "DE1SoC_Addresses/DE1SoC_Addresses.h"
#include "l2_drivers/sine_generator.h"
#include <stdint.h>

typedef struct
{
    WM8731Ctx_t*  audio;
    HPSGPIOCtx_t* gpio;
    HPSI2CCtx_t*  hpsi2c;
    volatile uint32_t* base_address_ptr;
    double inc;
    double phase;
    int32_t samples_index;
    int32_t samples_size;
    signed int* audio_samples[1000];
} AudioTask_t;

void AudioTask_start(void* task_context_ptr, void* data_context_ptr);
void AudioTask_execute(void* task_context_ptr, void* data_context_ptr);
void AudioTask_stop(void* task_context_ptr, void* data_context_ptr);
void AudioTask_cleanup(void* task_context_ptr, void* data_context_ptr);

#endif /*l4_TASKS__LED_TASK_H_*/
