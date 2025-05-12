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

    // Updating all the values in the data model with the values from the audio task
	data_model_ptr->song.play = true;
	data_model_ptr->song.current_step = 0;
	data_model_ptr->song.total_steps = context_ptr->mp3_player_ptr->array_total_size;
	data_model_ptr->song.volume = context_ptr->mp3_player_ptr->local_volume;
    data_model_ptr->song.selected = 0;

    data_model_ptr->audio_task_ptr = context_ptr;
}

void AudioTask_execute(void* task_context_ptr, void* data_context_ptr)
{
    
    HpsErr_t status;

    AudioTask_t* audio_task_ptr = (AudioTask_t*)task_context_ptr; 
    DataModel_t* data_model_ptr = (DataModel_t*)data_context_ptr;

    uint32_t fifo_space_available;
    status = WM8731_getFIFOSpace(audio_task_ptr->mp3_player_ptr->audio_driver, &fifo_space_available);
    
    status = MP3Player_setCurrentStep(audio_task_ptr->mp3_player_ptr, data_model_ptr->song.current_step);
    status = MP3Player_setStereo(audio_task_ptr->mp3_player_ptr, data_model_ptr->song.stereo);
    //  Playing song if data model "play" is true
    if (data_model_ptr->song.play && fifo_space_available > 96)
    {

        //  booleans to check if one second passed and if display needs to be updated
        bool one_second_passed = false;
        bool update_display = false;

        //  Checking if song selected in data model is different from the one in the audio task
        //  If so, change the song in the audio task and update the data model
        if (audio_task_ptr->mp3_player_ptr->local_song_selected != data_model_ptr->song.selected)
        {
            //  Change song in audio task
            status = MP3Player_changeSong(audio_task_ptr->mp3_player_ptr, data_model_ptr->song.selected);
            data_model_ptr->song.total_steps = audio_task_ptr->mp3_player_ptr->array_total_size;
        }

        //  Checking if volume in data model is different from the one in the audio task
        if (audio_task_ptr->mp3_player_ptr->local_volume != data_model_ptr->song.volume) {
            status = MP3Player_setVolume(audio_task_ptr->mp3_player_ptr, data_model_ptr->song.volume);
        }

        status = MP3Player_playSong(audio_task_ptr->mp3_player_ptr, &one_second_passed);

        bool song_finished = false;
        MP3Player_getSongFinished(audio_task_ptr->mp3_player_ptr, &song_finished);
        if(true == song_finished)
        {
            MP3Player_incrementSong(audio_task_ptr->mp3_player_ptr);
            data_model_ptr->song.total_steps = audio_task_ptr->mp3_player_ptr->array_total_size;
            update_display = true;
        }

        // Update data model with new song information
        data_model_ptr->song.current_step = audio_task_ptr->mp3_player_ptr->local_current_step;
        data_model_ptr->song.selected = audio_task_ptr->mp3_player_ptr->local_song_selected;

        // Update display if one second passed or if song finished
        if (update_display)
        {
            data_model_ptr->display.update_display = update_display;
        }
        data_model_ptr->display.priority_update_display = one_second_passed;
    }
}

void AudioTask_stop(void* task_context_ptr, void* data_context_ptr)
{
}

void AudioTask_cleanup(void* task_context_ptr, void* data_context_ptr)
{
}
