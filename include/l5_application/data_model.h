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
 * 15.04.2025 | Isolated Data model definition
 * 12.04.2025 | Creation of Data Model
 *
*/

#ifndef L5_APPLICATION__DATA_MODEL_H_
#define L5_APPLICATION__DATA_MODEL_H_

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "l5_application/application_context.h"

// breaking coding conventions to match xmacro requirements
typedef struct
{
    struct
    {
        uint32_t current;
    } time;
    struct
    {
        LEDShift_t* direction;
    } led;

    ButtonState_t button_state;
    
} DataModel_t;

#endif /*L5_APPLICATION__DATA_MODEL_H_*/
