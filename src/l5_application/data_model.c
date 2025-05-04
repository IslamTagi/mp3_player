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

