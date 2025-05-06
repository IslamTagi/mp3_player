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
 * Author: Islam Mohamed & Abdelkarim Deesi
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

#define VOLUME_SINGLE_STEP 1
#define VOLUME_LARGE_STEP 10
#define SECOND_STEP 10
#define MODIFY_LIST_SIZE 2
#define LIBRARY_LIST_SIZE 3

typedef enum
{
    SYSTEM_STATE_IDLE,
    SYSTEM_STATE_MODIFY,
    SYSTEM_STATE_LIBRARY,
    SYSTEM_STATE_VOLUME,
    SYSTEM_STATE_AUDIO_MODE,
    SYSTEM_STATE_COUNT
} SystemState_t;

/*
typedef enum
{
    LIBRARY_STATE_SONG_1,
    LIBRARY_STATE_SONG_2,
    LIBRARY_STATE_SONG_3,
    LIBRARY_STATE_COUNT
} LibraryState_t;
*/
extern SystemState_t modify_options[MODIFY_LIST_SIZE];
// extern LibraryState_t library_options[LIBRARY_LIST_SIZE];

typedef struct
{
    struct
    {
        uint32_t current;
    } time;

    struct
    {
        bool        play;               //  bool (true or false):       if true play song; else pause song
        bool        stereo;             //  bool (true or false):       if true play song in stereo; else mono
        uint32_t    step_size;          //  int (-10 or 1 or 10): 		step size and direction of song; |1| is normal, |10| is 10 seconds
        uint32_t    current_second;     //  int (0, 1, 2, ...):         current second of song
        uint32_t    total_seconds;      //  int (0, 1, 2, ...):         total seconds of song
        uint8_t     volume;             //  int (0 - 100):              volume percentage of song
        uint8_t     selected;           //  int (0, 1, 2, ...):         index of selected song in the library
    } song;

    struct
    {
        LEDShift_t* direction;
        bool clear_leds;
        bool fill_leds;
    } led;

    struct
    {
        bool increment_direction;
        uint8_t layers_shown;
    } display;
    struct
    {
        uint8_t modify_options_index;
        uint32_t library_options_index;
        SystemState_t previous_state;
        SystemState_t current_state;
    } system_state;

} DataModel_t;

SystemState_t DataModel_getSystemState(DataModel_t data_model);
void DataModel_setSystemState(DataModel_t* data_model_ptr, SystemState_t system_state);
SystemState_t DataModel_getModifyStateIndex(DataModel_t data_model);
void DataModel_setModifyStateIndex(DataModel_t* data_model_ptr, SystemState_t system_state);
//SystemState_t DataModel_getLibraryStateIndex(DataModel_t* data_model_ptr);
//void DataModel_setLibraryStateIndex(DataModel_t* data_model_ptr, SystemState_t system_state);

// interact with song
void DataModel_pauseSong(DataModel_t* data_model_ptr);
void DataModel_playSong(DataModel_t* data_model_ptr);
bool DataModel_getSongPlaying(DataModel_t* data_model_ptr);
void DataModel_skipSong(DataModel_t* data_model_ptr);
void DataModel_previousSong(DataModel_t* data_model_ptr);
void DataModel_restartSong(DataModel_t* data_model_ptr);
void DataModel_setSong(DataModel_t* data_model_ptr, SystemState_t song);
void DataModel_changeVolume(DataModel_t* data_model_ptr, signed int volume);
void DataModel_changeSecond(DataModel_t* data_model_ptr, signed int second);
void DataModel_setSong(DataModel_t* data_model_ptr, uint8_t song);

#endif /*L5_APPLICATION__DATA_MODEL_H_*/
