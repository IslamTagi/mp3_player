/* 
 * Data Model Definition
 * ------------------------------
 * Description: 
 * Isolated data model reference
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
 * 15.04.2025 | Creation of Data Model Definition
 *
*/

#ifndef L5_APPLICATION__DATA_MODEL_DEFINITION_H_
#define L5_APPLICATION__DATA_MODEL_DEFINITION_H_

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "l5_application/data_model.h"

extern DataModel_t data_model;

#endif /*L5_APPLICATION__DATA_MODEL_DEFINITION_H_*/
