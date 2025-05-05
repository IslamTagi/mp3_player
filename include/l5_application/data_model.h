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
#include "l2_drivers/mp3_player.h"
#include "l5_application/application_context.h"


typedef enum
{
    SYSTEM_STATE_IDLE,
    SYSTEM_STATE_MODIFY,
    SYSTEM_STATE_LIBRARY,
    SYSTEM_STATE_VOLUME,
    SYSTEM_STATE_COUNT
} SystemState_t;

typedef struct
{
    struct
    {
        uint32_t current;
    } time;
    struct
    {
        SongPlayer_t player;
        bool        play;
        bool        stereo;
        uint32_t    step_size;
        uint32_t    current_second;
        uint32_t    total_seconds;
        uint8_t     volume;
        uint8_t     selected;
    } song;
    struct
    {
        LEDShift_t* direction;
        bool clear_leds;
        bool fill_leds;
    } led;
    struct
    {
        //  TODO: ask Islam about this
        bool increment_direction;
        uint8_t layers_shown;
    } display;

    SystemState_t system_state;

} DataModel_t;

void DataModel_setSystemState(DataModel_t* data_model_ptr, SystemState_t system_state);
SystemState_t DataModel_getSystemState(DataModel_t data_model);

void DataModel_forwardJump(DataModel_t* data_model_ptr);
void DataModel_backwardJump(DataModel_t* data_model_ptr);
void DataModel_incrementVolume(DataModel_t* data_model_ptr);
void DataModel_decrementVolume(DataModel_t* data_model_ptr);

#endif /*L5_APPLICATION__DATA_MODEL_H_*/
