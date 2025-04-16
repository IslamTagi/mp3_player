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

#include "Util/bit_helpers.h"
#include "Util/error.h"
#include "DE1SoC_Addresses/DE1SoC_Addresses.h"
#include "l2_drivers/sine_generator.h"
#include <stdint.h>

typedef struct
{
    volatile uint32_t* base_address_ptr;
} AudioTask_t;

void AudioTask_start(void* task_context_ptr, void* data_context_ptr);
void AudioTask_execute(void* task_context_ptr, void* data_context_ptr);
void AudioTask_stop(void* task_context_ptr, void* data_context_ptr);
void AudioTask_cleanup(void* task_context_ptr, void* data_context_ptr);

#endif /*l4_TASKS__LED_TASK_H_*/
