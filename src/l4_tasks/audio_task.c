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

#include "Util/bit_helpers.h"
#include "l4_tasks/audio_task.h"

#define TOTAL_NUMBER_OF_HARMONICS	2

float harmonics[][2] = 
{
    {400.0, 1}
};

TransportControl_t PLAY_LEFT = 
{
    .play = ON,
    .right_speaker = OFF,
    .left_speaker = ON
};

TransportControl_t PLAY_RIGHT = 
{
    .play = ON,
    .right_speaker = ON,
    .left_speaker = OFF
};

TransportControl_t PLAY_STEREO = 
{
    .play = ON,
    .right_speaker = ON,
    .left_speaker = ON
};

TransportControl_t TURN_OFF = 
{
    .play = OFF,
    .right_speaker = OFF,
    .left_speaker = OFF
};

HpsErr_t status;
_Bool fifo_space_available;
SineGenerator_t*  sine_generator_ptr;



void AudioTask_start(void* task_context_ptr, void* data_context_ptr)
{
	/*
    SineGenerator_initialise(&sine_generator_ptr, LSC_BASE_AUDIOCODEC, sizeof(harmonics)/sizeof(harmonics[0]));
    
    status = SineGenerator_createNotes(sine_generator_ptr, harmonics);
    SineGenerator_editNote(sine_generator_ptr, 400.0, PLAY_STEREO);
    //SineGenerator_editNote(sine_generator_ptr, 1800.0, PLAY_STEREO);
     *
     */


}

void AudioTask_execute(void* task_context_ptr, void* data_context_ptr)
{
    status = SineGenerator_isFifoSpaceAvailable(sine_generator_ptr, &fifo_space_available);

    //If there is space in the write FIFO for both channels:
    if (fifo_space_available)
    {
        //SineGenerator_play(sine_generator_ptr);
    	WM8731_writeSample(sine_generator_ptr->audio, 8388608, 8388608);
    }


}

void AudioTask_stop(void* task_context_ptr, void* data_context_ptr)
{
}

void AudioTask_cleanup(void* task_context_ptr, void* data_context_ptr)
{
}
