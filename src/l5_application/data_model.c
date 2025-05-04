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


void DataModel_setSystemState(DataModel_t* data_model_ptr, SystemState_t system_state)
{
    data_model_ptr->system_state = system_state;
}

SystemState_t DataModel_getSystemState(DataModel_t data_model)
{
    return data_model.system_state;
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

void DataModel_incrementVolume(DataModel_t* data_model_ptr)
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

void DataModel_decrementVolume(DataModel_t* data_model_ptr) 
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