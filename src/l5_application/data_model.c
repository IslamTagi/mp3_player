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


SystemState_t DataModel_getSystemState(DataModel_t data_model)
{
    return data_model.system_state;
}

void DataModel_setSystemState(DataModel_t* data_model_ptr, SystemState_t system_state)
{
    data_model_ptr->system_state = system_state;
}

void DataModel_singleIncrementVolume(DataModel_t* data_model_ptr)
{
    if (data_model_ptr->song.player.volume < 100)
    {
        data_model_ptr->song.player.volume += 1;
    }
    else
    {
        data_model_ptr->song.player.volume = 100; // Default to 100 if the volume exceeds the limit
    }
}

void DataModel_singleDecrementVolume(DataModel_t* data_model_ptr)
{
    if (data_model_ptr->song.player.volume > 0)
    {
        data_model_ptr->song.player.volume -= 1;
    }
    else
    {
        data_model_ptr->song.player.volume = 0; // Default to 0 if the volume goes below the limit
    }
}

void DataModel_multiIncrementVolume(DataModel_t* data_model_ptr)
{
    // TODO: implement logic
}

void DataModel_multiDecrementVolume(DataModel_t* data_model_ptr)
{
    // TODO: implement logic
}

void DataModel_setVolume(DataModel_t* data_model_ptr, uint8_t volume)
{
    data_model_ptr->song.player.volume = volume;
}
void DataModel_pauseSong(DataModel_t* data_model_ptr)
{
    // TODO: pending approval
    data_model_ptr->song.player.play = false;
}

void DataModel_playSong(DataModel_t* data_model_ptr)
{
    // TODO: pending approval
    data_model_ptr->song.player.play = true;
}

bool DataModel_getSongPlaying(DataModel_t* data_model_ptr)
{
    return data_model_ptr->song.player.play;
}

void DataModel_skipSong(DataModel_t* data_model_ptr)
{
    // TODO: implement logic
}

void DataModel_restartSong(DataModel_t* data_model_ptr)
{
    // TODO: implement logic
}

void DataModel_forwardJump(DataModel_t* data_model_ptr)
{
    data_model_ptr->song.player.current_step += 410000;
    //  TODO: add error handling for overflow
}

void DataModel_backwardJump(DataModel_t* data_model_ptr)
{
    data_model_ptr->song.player.current_step -= 410000;
    //  TODO: add error handling for overflow
}

SystemState_t DataModel_getMenuOption(DataModel_t* data_model)
{
    // TODO: implement logic
}

void DataModel_setMenuOption(DataModel_t* data_model_ptr)
{
    // TODO: implement logic
}

void DataModel_nextMenuOption(DataModel_t* data_model_ptr)
{
    // TODO: implement logic
}

void DataModel_previousMenuOption(DataModel_t* data_model_ptr)
{
    // TODO: implement logic
}
void DataModel_continuousNextMenuOption(DataModel_t* data_model_ptr)
{
    // TODO: implement logic
}

void DataModel_continuousPreviousMenuOption(DataModel_t* data_model_ptr)
{
    // TODO: implement logic
}
