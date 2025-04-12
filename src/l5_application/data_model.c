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
 * Author: Islam Mohamed
 *
 * Change Log:
 *
 * Date       | Changes
 * -----------+----------------------------------
 * 12.04.2025 | Creation of Data Model
 *
*/

#include "l5_application/data_model.h"

// static DataModel_t data_model;

// DataModel_t* DataModel_getDataModel(void)
// {
//     return &data_model;
// }