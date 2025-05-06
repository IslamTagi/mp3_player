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
 * Author: Abdelkarim Deesi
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

#define MODIFY_LIST_SIZE 2
// #define LIBRARY_LIST_SIZE 3

SystemState_t modify_options[MODIFY_LIST_SIZE] = {SYSTEM_STATE_VOLUME, SYSTEM_STATE_AUDIO_MODE};
// LibraryState_t library_options[LIBRARY_LIST_SIZE] = {LIBRARY_STATE_SONG_1, LIBRARY_STATE_SONG_2, LIBRARY_STATE_SONG_3};

SystemState_t DataModel_getSystemState(DataModel_t data_model)
{
    return data_model.system_state.current_state;
}

void DataModel_setSystemState(DataModel_t* data_model_ptr, SystemState_t system_state)
{
    data_model_ptr->system_state.current_state = system_state;
}

SystemState_t DataModel_getModifyStateIndex(DataModel_t data_model)
{
    return data_model.system_state.modify_options_index;
}

void DataModel_setModifyStateIndex(DataModel_t* data_model_ptr, SystemState_t modify_state)
{
    data_model_ptr->system_state.modify_options_index = modify_state;
}

SystemState_t DataModel_getLibraryStateIndex(DataModel_t data_model)
{
    return data_model.system_state.library_options_index;
}

void DataModel_setLibraryStateIndex(DataModel_t* data_model_ptr, SystemState_t library_state)
{
    data_model_ptr->system_state.library_options_index = library_state;
}

void DataModel_pauseSong(DataModel_t* data_model_ptr)
{
    data_model_ptr->song.play = false;
}

void DataModel_playSong(DataModel_t* data_model_ptr)
{
    data_model_ptr->song.play = true;
}

bool DataModel_getSongPlaying(DataModel_t* data_model_ptr)
{
    return data_model_ptr->song.play;
}

void DataModel_skipSong(DataModel_t* data_model_ptr)
{
    // TODO: approve
    data_model_ptr->song.selected += 1;
}

void DataModel_previousSong(DataModel_t* data_model_ptr)
{
    // TODO: approve
    data_model_ptr->song.selected -= 1;
}

void DataModel_restartSong(DataModel_t* data_model_ptr)
{
    // TODO: approve
    data_model_ptr->song.current_second = 0;
}


void DataModel_setSong(DataModel_t* data_model_ptr, uint8_t song)
{
    // TODO: approve
    data_model_ptr->song.selected = song;
}

void DataModel_changeVolume(DataModel_t* data_model_ptr, signed int volume)
{
    signed int new_volume = (signed int)data_model_ptr->song.volume + volume;

    if (new_volume < 0)
    {
        data_model_ptr->song.volume = 0;
    }
    else if (new_volume > 10)
    {
        data_model_ptr->song.volume = 10;
    }
    else
    {
        data_model_ptr->song.volume = new_volume;
    }
}

void DataModel_changeSecond(DataModel_t* data_model_ptr, signed int second)
{
    data_model_ptr->song.current_second += second * 48000;
    //  TODO: add error handling for overflow
}
