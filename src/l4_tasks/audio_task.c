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

#include "l4_tasks/audio_task.h"

// Global Variables
HpsErr_t status;
_Bool fifo_space_available;
unsigned int sampleRate;
double inc;
double ampl;
double phase;

//Drivers

void AudioTask_start(void* task_context_ptr, void* data_context_ptr)
{
    AudioTask_t* context_ptr = (AudioTask_t*)task_context_ptr;

    //Initialise Drivers
    HPS_GPIO_initialise(LSC_BASE_ARM_GPIO, ARM_GPIO_DIR, ARM_GPIO_I2C_GENERAL_MUX, 0, &context_ptr->gpio);
    HPS_I2C_initialise(LSC_BASE_I2C_GENERAL, I2C_SPEED_STANDARD, &context_ptr->hpsi2c);
    WM8731_initialise(LSC_BASE_AUDIOCODEC, &context_ptr->hpsi2c->i2c, &context_ptr->audio);

    status = WM8731_clearFIFO(context_ptr->audio, true,true); // Clear both FIFOs
    status = WM8731_getSampleRate(context_ptr->audio, &sampleRate);

    
    context_ptr->inc = M_2PI *  20 / 1000; // Calculate phase increment based on desired frequency
    context_ptr->phase = 0.0; // Initialize phase accumulator
    context_ptr->samples_index = 0; // Initialize sample index
    context_ptr->samples_size = 1000; // Set sample size

    for (int i = 0; i < context_ptr->samples_size; i++)
    {
        context_ptr->audio_samples[i] = malloc(sizeof(unsigned int)); // Allocate memory for audio samples
        if (context_ptr->audio_samples[i] == NULL) {
            exit(EXIT_FAILURE);
        }
        
        signed int audio_sample = (signed int)((1 << 23) * sin(context_ptr->phase));
        *(context_ptr->audio_samples[i]) = audio_sample;

        context_ptr->phase += context_ptr->inc; // Increment phase
    }

}

void AudioTask_execute(void* task_context_ptr, void* data_context_ptr)
{
    AudioTask_t* context_ptr = (AudioTask_t*)task_context_ptr;

    // Check if the FIFO is empty
    unsigned int fifo_space_available;
    status = WM8731_getFIFOSpace(context_ptr->audio, &fifo_space_available);

    do{
        unsigned int idx = context_ptr->samples_index;

        WM8731_writeSample(context_ptr->audio,*context_ptr->audio_samples[idx], *context_ptr->audio_samples[idx]);
        
        context_ptr->samples_index = (context_ptr->samples_index + 1) % context_ptr->samples_size;

        WM8731_getFIFOSpace(context_ptr->audio, &fifo_space_available);


    } while (fifo_space_available > 0);
}

void AudioTask_stop(void* task_context_ptr, void* data_context_ptr)
{
}

void AudioTask_cleanup(void* task_context_ptr, void* data_context_ptr)
{
}
