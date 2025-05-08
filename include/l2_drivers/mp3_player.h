/*
 * MP3 Player Driver
 * ------------------------------
 * Description:
 *
 * A driver to play MP3 files through the driver for the WM8731 Audio Controller
 *
 * Author: Ryan Jamal
 *
 * Change Log:
 *
 * Date       | Changes
 * -----------+-------------------------------
 * 03/05/2025 | Set up initial file
 *
 */

#ifndef L2_DRIVERS__MP3_PLAYER_H_
#define L2_DRIVERS__MP3_PLAYER_H_


#include "HPS_GPIO/HPS_GPIO.h"
#include "DE1SoC_WM8731/DE1SoC_WM8731.h"
#include "HPS_I2C/HPS_I2C.h"
#include "FPGA_PIO/FPGA_PIO.h"
#include "Util/error.h"
#include "DE1SoC_Addresses/DE1SoC_Addresses.h"
#include "resources/songs/short_mario.h"
#include "resources/songs/short_surround.h"
#include "resources/songs/short_pink_floyd.h"

#define SAMPLING_FREQUENCY 48000    // 48kHz sampling frequency
#define UPDATE_PLAY_BAR_INTERVAL 1  // interval for updating display in seconds

typedef struct 
{
    bool        play;
    uint32_t    step_size;
    uint32_t    current_second;
    uint32_t    total_seconds;
    uint8_t     volume;
    uint8_t     selected;
} SongPlayer_t;

typedef struct {
    WM8731Ctx_t*    audio_driver;
    const int32_t  (*song_ptr)[2];
    uint32_t        local_song_selected;
    uint32_t        array_total_size;
    bool            local_stereo; 
    uint8_t         local_step_size;
    uint32_t        local_current_step;
    uint8_t         local_volume;
    bool            song_finished;
} MP3Player_t;

//Initialise MP3 Player
HpsErr_t MP3Player_initialise(MP3Player_t** context_dptr, uint32_t* base);
HpsErr_t MP3Player_playSong(MP3Player_t* context_ptr, bool* one_second_passed_ptr);
HpsErr_t MP3Player_setStereo(MP3Player_t* context_ptr, bool stereo);
HpsErr_t MP3Player_setStepSize(MP3Player_t* context_ptr, uint32_t step_size);
HpsErr_t MP3Player_setCurrentStep(MP3Player_t* context_ptr, uint32_t current_step);
HpsErr_t MP3Player_setVolume(MP3Player_t* context_ptr, uint8_t volume);
HpsErr_t MP3Player_getSongFinished(MP3Player_t* context_ptr, bool *song_finished_ptr);
HpsErr_t MP3Player_incrementSong(MP3Player_t* context_ptr);
HpsErr_t MP3Player_changeSong(MP3Player_t* context_ptr, uint32_t song_selected);

#endif /*L2_DRIVERS__MP3_PLAYER_H_*/
