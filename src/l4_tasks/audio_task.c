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
#include "l5_application/data_model.h"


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
//    status = MP3Player_initialise(&(context_ptr->mp3_player_ptr), context_ptr->base_address_ptr);
//    status = WM8731_getSampleRate(context_ptr->audio, &sampleRate);

}

void AudioTask_execute(void* task_context_ptr, void* data_context_ptr)
{
//    AudioTask_t* context_ptr = (AudioTask_t*)task_context_ptr;
//    SineTone_t* tone = context_ptr->sine_tone;
//    WM8731Ctx_t* audio_driver = context_ptr->audio;
//
//    // Check if the FIFO is empty
//    unsigned int fifo_space_available;
//    status = WM8731_getFIFOSpace(audio_driver, &fifo_space_available);
//
//    if (fifo_space_available) {
//    	unsigned int idx = tone->samples_index;
//
//		WM8731_writeSample(context_ptr->audio,*tone->audio_samples[idx], *tone->audio_samples[idx]);
//
//		tone->samples_index = (tone->samples_index + 1) % tone->samples_size;
//    }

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
