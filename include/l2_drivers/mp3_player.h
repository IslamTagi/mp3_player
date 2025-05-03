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
#include "Util/error.h"
#include "DE1SoC_Addresses/DE1SoC_Addresses.h"

typedef struct {
    WM8731Ctx_t* audio;
} MP3Player_t;

//Initialise MP3 Player
HpsErr_t MP3Player_initialise(MP3Player_t** context_dptr, void* base);

#endif /*L2_DRIVERS__MP3_PLAYER_H_*/