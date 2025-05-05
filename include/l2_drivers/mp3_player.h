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
#include "resources/songs/8bit_arcade.h"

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
    uint32_t        array_step_size;
    uint32_t        array_total_size;
    uint32_t        current_step; 
    uint32_t        (*data_ptr)[2];
} MP3Player_t;

//Initialise MP3 Player
HpsErr_t MP3Player_initialise(MP3Player_t** context_dptr, uint32_t* base);
HpsErr_t MP3Player_play(MP3Player_t* context_ptr);
HpsErr_t MP3Player_setStepSize(MP3Player_t* context_ptr);
HpsErr_t MP3Player_setSong(MP3Player_t* context_ptr);
HpsErr_t MP3Player_executeSong(MP3Player_t* context_ptr, bool* song_finished);

#endif /*L2_DRIVERS__MP3_PLAYER_H_*/
