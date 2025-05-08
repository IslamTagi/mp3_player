/*
 * Data Model
 * ------------------------------
 * Description:
 * The data model is used to describe overall system state, as well as share information between tasks/applications
 * This is not meant to store task specific information, but rather system information that needs to be used by applications independently
 *
 * Example:
 * Would not share button state for pause/play, but would share audio state of PAUSED, PLAYING
 *
 * Authors: Abdelkarim Deesi, Islam Mohamed
 *
 * Change Log:
 *
 * Date       | Changes
 * -----------+----------------------------------
 * 04.05.2025 | Creation of Data Model Functions
 *
*/

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "l5_application/data_model.h"

#define SAMPLING_FREQUENCY 48000
#define PREVIOUS_SONG_BUFFER_S 3
#define MAX_VOLUME 10


void _DataModel_setSystemStateVolume(DataModel_t* data_model_ptr)
{
    data_model_ptr->system_state.current_state = SYSTEM_STATE_VOLUME;

    //  Update screen flag
    data_model_ptr->display.update_display = true;
}

void _DataModel_toggleAudioMode(DataModel_t* data_model_ptr)
{
    uint8_t index = (uint8_t)data_model_ptr->song.stereo;
    data_model_ptr->song.stereo = (++index)%AUDIO_MODE_COUNT;

    //  Update screen flag
    data_model_ptr->display.update_display = true;
}

ModifyOptionFunc_t modify_options[MODIFY_LIST_SIZE] = {_DataModel_setSystemStateVolume, _DataModel_toggleAudioMode};

SystemState_t DataModel_getSystemState(DataModel_t data_model)
{
    return data_model.system_state.current_state;
}

void DataModel_setSystemState(DataModel_t* data_model_ptr, SystemState_t system_state)
{
	data_model_ptr->system_state.previous_state = data_model_ptr->system_state.current_state;
    data_model_ptr->system_state.current_state = system_state;

    //  Update screen flag
    data_model_ptr->display.update_display = true;
}

SystemState_t DataModel_getModifyStateIndex(DataModel_t data_model)
{
    return data_model.system_state.modify_options_index;
}

void DataModel_setModifyStateIndex(DataModel_t* data_model_ptr, uint8_t modify_state)
{
    data_model_ptr->system_state.modify_options_index = modify_state;

    //  Update screen flag
    data_model_ptr->display.update_display = true;
}

SongLibrary_t DataModel_getLibraryStateIndex(DataModel_t data_model)
{
    return data_model.system_state.library_options_index;
}

void DataModel_setLibraryStateIndex(DataModel_t* data_model_ptr, SongLibrary_t library_index)
{
    data_model_ptr->system_state.library_options_index = library_index;

    //  Update screen flag
    data_model_ptr->display.update_display = true;
}

AudioMode_t DataModel_getAudioMode(DataModel_t data_model)
{
    return data_model.song.stereo;
}

void DataModel_audioModeStereo(DataModel_t* data_model_ptr)
{
    data_model_ptr->song.stereo = true;

    //  Update screen flag
    data_model_ptr->display.update_display = true;
}

void DataModel_audioModeMono(DataModel_t* data_model_ptr)
{
    data_model_ptr->song.stereo = false;

    //  Update screen flag
    data_model_ptr->display.update_display = true;
}

void DataModel_pauseSong(DataModel_t* data_model_ptr)
{
    data_model_ptr->song.play = false;

    //  Update screen flag
    data_model_ptr->display.update_display = true;
}

void DataModel_playSong(DataModel_t* data_model_ptr)
{
    data_model_ptr->song.play = true;

    //  Update screen flag
    data_model_ptr->display.update_display = true;
}

bool DataModel_getSongPlaying(DataModel_t data_model)
{
    return data_model.song.play;
}

SongLibrary_t DataModel_getCurrentSong(DataModel_t data_model)
{
    return data_model.song.selected;
}

void DataModel_skipSong(DataModel_t* data_model_ptr)
{
    data_model_ptr->song.selected = (++data_model_ptr->song.selected)%SONG_LIBRARY_COUNT;

    //  Update screen flag
    data_model_ptr->display.update_display = true;
}

void DataModel_previousSong(DataModel_t* data_model_ptr)
{
    int32_t new_song = data_model_ptr->song.selected - 1;

    if (new_song < 0) {
        data_model_ptr->song.selected = SONG_LIBRARY_COUNT - 1;
    }
    else {
        data_model_ptr->song.selected = (uint8_t)new_song;
    }

    //  Update screen flag
    data_model_ptr->display.update_display = true;
}

void DataModel_restartSong(DataModel_t* data_model_ptr)
{
    if(data_model_ptr->song.current_step <= SAMPLING_FREQUENCY*PREVIOUS_SONG_BUFFER_S)
    {
        DataModel_previousSong(data_model_ptr);
    }
    data_model_ptr->song.current_step = 0;

    //  Update screen flag
    data_model_ptr->display.update_display = true;

}

void DataModel_setSong(DataModel_t* data_model_ptr, SongLibrary_t song)
{
    data_model_ptr->song.selected = song;

    //  Update screen flag
    data_model_ptr->display.update_display = true;
}

uint32_t DataModel_getCurrentStep(DataModel_t data_model)
{
    return data_model.song.current_step;
}

uint32_t DataModel_getTotalSteps(DataModel_t data_model)
{
    return data_model.song.total_steps;
}


uint8_t DataModel_getVolume(DataModel_t data_model)
{
    return data_model.song.volume;
}

uint8_t DataModel_getMaxVolume(DataModel_t data_model)
{
    return MAX_VOLUME;
}

void DataModel_changeVolume(DataModel_t* data_model_ptr, signed int volume)
{
    signed int new_volume = (signed int)data_model_ptr->song.volume + volume;

    if (new_volume < 0)
    {
        data_model_ptr->song.volume = 0;
    }
    else if (new_volume > MAX_VOLUME)
    {
        data_model_ptr->song.volume = MAX_VOLUME;
    }
    else
    {
        data_model_ptr->song.volume = new_volume;
    }

    //  Update screen flag
    data_model_ptr->display.update_display = true;
}

void DataModel_changeStep(DataModel_t* data_model_ptr, signed int second)
{
    int32_t index = second * SAMPLING_FREQUENCY;
    if(data_model_ptr->song.current_step+index < 0)
    {
        index = -data_model_ptr->song.current_step;
    }

    if(data_model_ptr->song.current_step+index > data_model_ptr->song.total_steps)
    {
        index = data_model_ptr->song.total_steps - data_model_ptr->song.current_step;
    }
    data_model_ptr->song.current_step += index;

    //  Update screen flag
    data_model_ptr->display.update_display = true;
}


void DataModel_setTotalSteps(DataModel_t* data_model_ptr, uint32_t total_steps)
{
    data_model_ptr->song.total_steps = total_steps;

    //  Update screen flag
    data_model_ptr->display.update_display = true;
}