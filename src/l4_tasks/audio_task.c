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


    status = WM8731_writeRegister(context_ptr->audio, WM8731_REG_DGTLPATHCNTRL, 0x04); // Change to 44.1kHz sample rate to match MP3
    status = WM8731_clearFIFO(context_ptr->audio, true,true); // Clear both FIFOs
    status = WM8731_getSampleRate(context_ptr->audio, &sampleRate);

    SineTone_t* tone = context_ptr->sine_tone;
    tone->inc = M_2PI *  20 / 1000; // Calculate phase increment based on desired frequency
    tone->phase = 0.0; // Initialize phase accumulator
    tone->samples_index = 0; // Initialize sample index
    tone->samples_size = 1000; // Set sample size

    for (int i = 0; i < tone->samples_size; i++)
    {
        // Allocate memory for each audio sample
        tone->audio_samples[i] = malloc(sizeof(unsigned int));
        if (tone->audio_samples[i] == NULL) {
            exit(EXIT_FAILURE);
        }
        
        signed int audio_sample = (signed int)((1 << 23) * sin(tone->phase));
        *(tone->audio_samples[i]) = audio_sample;

        tone->phase += tone->inc; // Increment phase
    }

}

void AudioTask_execute(void* task_context_ptr, void* data_context_ptr)
{
    AudioTask_t* context_ptr = (AudioTask_t*)task_context_ptr;
    SineTone_t* tone = context_ptr->sine_tone;

    // Check if the FIFO is empty
    unsigned int fifo_space_available;
    status = WM8731_getFIFOSpace(context_ptr->audio, &fifo_space_available);

    if (fifo_space_available) {
    	unsigned int idx = tone->samples_index;

		WM8731_writeSample(context_ptr->audio,*tone->audio_samples[idx], *tone->audio_samples[idx]);

		tone->samples_index = (tone->samples_index + 1) % tone->samples_size;
    }

    /*
    do{
        unsigned int idx = tone->samples_index;

        WM8731_writeSample(context_ptr->audio,*tone->audio_samples[idx], *tone->audio_samples[idx]);
        
        tone->samples_index = (tone->samples_index + 1) % tone->samples_size;

        WM8731_getFIFOSpace(context_ptr->audio, &fifo_space_available);


    } while (fifo_space_available > 0); */
}

void AudioTask_stop(void* task_context_ptr, void* data_context_ptr)
{
}

void AudioTask_cleanup(void* task_context_ptr, void* data_context_ptr)
{
}
