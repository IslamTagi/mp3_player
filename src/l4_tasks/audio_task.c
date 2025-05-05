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
#include "resources/songs/8bit_arcade.h"
#include "Util/Watchdog.h"


//Drivers

void AudioTask_start(void* task_context_ptr, void* data_context_ptr)
{

	HpsErr_t status;

    AudioTask_t* context_ptr = (AudioTask_t*)task_context_ptr;
    DataModel_t* data_model_ptr = (DataModel_t*)data_context_ptr;
    context_ptr->mp3_player_ptr = (MP3Player_t*)calloc(1, sizeof(MP3Player_t));

    status = MP3Player_initialise(&(context_ptr->mp3_player_ptr), context_ptr->base_address_ptr);

    bool mp3_type_initialised = !(context_ptr->mp3_player_ptr == NULL);
	bool audio_driver_initialised = !(context_ptr->mp3_player_ptr->audio_driver == NULL);

	// Check if the FIFO is empty
	uint32_t fifo_space_available;
	status = WM8731_getFIFOSpace(context_ptr->mp3_player_ptr->audio_driver, &fifo_space_available);

	uint32_t sample_rate;
    status = WM8731_getSampleRate(context_ptr->mp3_player_ptr->audio_driver, &sample_rate);

	data_model_ptr->song.play = true;
	data_model_ptr->song.step_size = 1;
	data_model_ptr->song.current_second = 0;
	data_model_ptr->song.total_seconds = song_arcade_size/sample_rate;
	data_model_ptr->song.volume = 50;
    data_model_ptr->song.selected = 0;

    context_ptr->mp3_player_ptr->array_step_size = 1;
    context_ptr->mp3_player_ptr->array_total_size = song_arcade_size;
    context_ptr->mp3_player_ptr->current_step = 0;

    // TODO set the pointer to the song data
    // context_ptr->mp3_player_ptr->(*data_ptr)[2];

}

void AudioTask_execute(void* task_context_ptr, void* data_context_ptr)
{
    /*
	HpsErr_t status;

    AudioTask_t* context_ptr = (AudioTask_t*)task_context_ptr; 
    DataModel_t* data_model_ptr = (DataModel_t*)data_context_ptr;

    // Check if the FIFO is empty
    uint32_t fifo_space_available;
    status = WM8731_getFIFOSpace(context_ptr->mp3_player_ptr->audio_driver, &fifo_space_available);

    if (fifo_space_available) {

    	unsigned int idx = context_ptr->mp3_player_ptr->current_step;

        for (unsigned int i = 0; i < fifo_space_available; i++) {

            unsigned int left_sample = song_arcade[idx][0];
            unsigned int right_sample = song_arcade[idx][1];

		    WM8731_writeSample(context_ptr->mp3_player_ptr->audio_driver, left_sample, right_sample);
            idx = (idx + context_ptr->mp3_player_ptr->array_step_size) % context_ptr->mp3_player_ptr->array_total_size;

        }

        context_ptr->mp3_player_ptr->current_step = idx;
        
    }
    */ 
}

void AudioTask_stop(void* task_context_ptr, void* data_context_ptr)
{
}

void AudioTask_cleanup(void* task_context_ptr, void* data_context_ptr)
{
}
