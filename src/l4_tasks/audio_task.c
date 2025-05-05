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
    context_ptr->mp3_player_ptr = (MP3Player_t*)calloc(1, sizeof(MP3Player_t));
    context_ptr->mp3_player_ptr->song_player = (SongPlayer_t*)calloc(1, sizeof(SongPlayer_t));

    status = MP3Player_initialise(&(context_ptr->mp3_player_ptr), context_ptr->base_address_ptr);

    bool mp3_type_initialised = !(context_ptr->mp3_player_ptr == NULL);
	bool audio_driver_initialised = !(context_ptr->mp3_player_ptr->audio_driver == NULL);

	// Check if the FIFO is empty
	uint32_t fifo_space_available;
	status = WM8731_getFIFOSpace(context_ptr->mp3_player_ptr->audio_driver, &fifo_space_available);

    // TODO: Initialise songplayer in datamodel

	uint32_t breakpoint = 0;

}

void AudioTask_execute(void* task_context_ptr, void* data_context_ptr)
{

	HpsErr_t status;

    AudioTask_t* context_ptr = (AudioTask_t*)task_context_ptr; 
    DataModel_t* data_model_ptr = (DataModel_t*)data_context_ptr;


    bool mp3_type_initialised = !(context_ptr->mp3_player_ptr == NULL);
    bool audio_driver_initialised = !(context_ptr->mp3_player_ptr->audio_driver == NULL);

    // Check if the FIFO is empty
    uint32_t fifo_space_available;
    status = WM8731_getFIFOSpace(context_ptr->mp3_player_ptr->audio_driver, &fifo_space_available);

    uint32_t breakpoint = 0;

    /*
    if (fifo_space_available) {

    	unsigned int idx = context_ptr->mp3_player_ptr->song_player->current_step;
        unsigned int step_size = context_ptr->mp3_player_ptr->song_player->step_size;


        for (unsigned int i = 0; i < fifo_space_available; i++) {
            
            // unsigned int left_sample = context_ptr->mp3_player_ptr->song_player->data_ptr[idx][0];
            // unsigned int right_sample = context_ptr->mp3_player_ptr->song_player->data_ptr[idx][1];

            unsigned int left_sample = song_arcade[idx][0];
            unsigned int right_sample = song_arcade[idx][1];

		    WM8731_writeSample(context_ptr->mp3_player_ptr->audio_driver, left_sample, right_sample);

            idx += step_size;

            context_ptr->mp3_player_ptr->song_player->current_step = idx % context_ptr->mp3_player_ptr->song_player->size;
        }
        */
    /*
	while (1) {

		unsigned int idx = context_ptr->mp3_player_ptr->song_player->current_step;
		unsigned int step_size = context_ptr->mp3_player_ptr->song_player->step_size;

		uint32_t fifo_space_available;
		status = WM8731_getFIFOSpace(context_ptr->mp3_player_ptr->audio_driver, &fifo_space_available);

		if (fifo_space_available) {

			for (unsigned int i = 0; i < fifo_space_available; i++) {

				unsigned int left_sample = song_arcade[idx][0];
				unsigned int right_sample = song_arcade[idx][1];

				WM8731_writeSample(context_ptr->mp3_player_ptr->audio_driver, left_sample, right_sample);

				idx += step_size;

				context_ptr->mp3_player_ptr->song_player->current_step = idx % context_ptr->mp3_player_ptr->song_player->size;
				ResetWDT();
			}
		}
	} */
}

void AudioTask_stop(void* task_context_ptr, void* data_context_ptr)
{
}

void AudioTask_cleanup(void* task_context_ptr, void* data_context_ptr)
{
}
