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
 * Authors: Islam Mohamed, Abdelkarim Deesi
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
#define SECOND_STEP 3
#define MODIFY_LIST_SIZE 2

typedef enum
{
    SONG_LIBRARY_MARIO,
    SONG_LIBRARY_SURROUND,
    SONG_LIBRARY_PINK_FLOYD,
    SONG_LIBRARY_COUNT
} SongLibrary_t;

typedef enum
{
    SYSTEM_STATE_IDLE,
    SYSTEM_STATE_MODIFY,
    SYSTEM_STATE_LIBRARY,
    SYSTEM_STATE_VOLUME,
    SYSTEM_STATE_COUNT
} SystemState_t;

typedef enum
{
    AUDIO_MODE_MONO,
    AUDIO_MODE_STEREO,
    AUDIO_MODE_COUNT
} AudioMode_t;

typedef struct
{
    struct
    {
        uint32_t current;
    } time;

    struct
    {
        bool        play;               //  bool (true or false):       if true play song; else pause song
        AudioMode_t        stereo;             //  bool (true or false):       if true play song in stereo; else mono
        // uint32_t    step_size;          //  int (-10 or 1 or 10): 		step size and direction of song; |1| is normal, |10| is 10 seconds
        uint32_t    current_step;       //  int (0, 1, 2, ...):         current second of song
        uint32_t    total_steps;        //  int (0, 1, 2, ...):         total seconds of song
        uint8_t     volume;             //  int (0 - 10):               volume percentage of song
        SongLibrary_t selected;         //  int (0, 1, 2, ...):         index of selected song in the library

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
        bool update_display;
        bool priority_update_display;
    } display;
    struct
    {
        uint8_t modify_options_index;        // refers to the MODIFY option that we are hovering over
        SongLibrary_t library_options_index; // refers to the option LIBRARY option that we are hovering over
        SystemState_t previous_state;
        SystemState_t current_state;
    } system_state;

    AudioTask_t* audio_task_ptr;

} DataModel_t;

typedef void (*ModifyOptionFunc_t)(DataModel_t*);

extern ModifyOptionFunc_t modify_options[MODIFY_LIST_SIZE];

// get/set state
SystemState_t DataModel_getSystemState(DataModel_t data_model);
void DataModel_setSystemState(DataModel_t* data_model_ptr, SystemState_t system_state);

// get/set indexes
SystemState_t DataModel_getModifyStateIndex(DataModel_t data_model);
void DataModel_setModifyStateIndex(DataModel_t* data_model_ptr, uint8_t system_state);
SongLibrary_t DataModel_getLibraryStateIndex(DataModel_t data_model);
void DataModel_setLibraryStateIndex(DataModel_t* data_model_ptr, SongLibrary_t library_index);
AudioMode_t DataModel_getAudioMode(DataModel_t data_model);

// audio mode
void DataModel_audioModeStereo(DataModel_t* data_model_ptr);
void DataModel_audioModeMono(DataModel_t* data_model_ptr);

// interact with song
void DataModel_pauseSong(DataModel_t* data_model_ptr);
void DataModel_playSong(DataModel_t* data_model_ptr);
bool DataModel_getSongPlaying(DataModel_t data_model);
SongLibrary_t DataModel_getCurrentSong(DataModel_t data_model);
void DataModel_skipSong(DataModel_t* data_model_ptr);
void DataModel_previousSong(DataModel_t* data_model_ptr);
void DataModel_restartSong(DataModel_t* data_model_ptr);
void DataModel_setSong(DataModel_t* data_model_ptr, SongLibrary_t song);
uint32_t DataModel_getCurrentStep(DataModel_t data_model);
uint32_t DataModel_getTotalSteps(DataModel_t data_model);
void DataModel_setTotalSteps(DataModel_t* data_model_ptr, uint32_t total_steps);

// volume and step for forward/rewind
uint8_t DataModel_getVolume(DataModel_t data_model);
uint8_t DataModel_getMaxVolume(DataModel_t data_model);
void DataModel_changeVolume(DataModel_t* data_model_ptr, signed int volume);
void DataModel_changeStep(DataModel_t* data_model_ptr, signed int second);

#endif /*L5_APPLICATION__DATA_MODEL_H_*/
