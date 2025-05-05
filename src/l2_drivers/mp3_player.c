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

 #include "l2_drivers/mp3_player.h"


 //Initialise MP3 Player
 HpsErr_t MP3Player_initialise(MP3Player_t** context_dptr, uint32_t* base)
 {

 	// Error checking base
 	if (!pointerIsAligned(base, sizeof(unsigned int))) return ERR_ALIGNMENT;
 
 	MP3Player_t* context_ptr = *context_dptr;
 
 	//  Initialising GPIO for i2c communications
 	HPSGPIOCtx_t* gpio;
 	HpsErr_t status = HPS_GPIO_initialise(LSC_BASE_ARM_GPIO, ARM_GPIO_DIR, ARM_GPIO_I2C_GENERAL_MUX, 0, &gpio);
 	if(ERR_IS_ERROR(status)) return status;
 
 	//  Initialising i2c protocol to configure external audio driver
 	HPSI2CCtx_t*  hpsi2c;
 	status = HPS_I2C_initialise(LSC_BASE_I2C_GENERAL, I2C_SPEED_STANDARD, &hpsi2c);
 	if (ERR_IS_ERROR(status)) return status;

 	//  Initialising IP core audio driver
 	status = WM8731_initialise(base, &hpsi2c->i2c, &context_ptr->audio_driver);
    if (ERR_IS_ERROR(status)) return status;

 	//  Clearing FIFO for further reading
 	status = WM8731_clearFIFO(context_ptr->audio_driver, true,true);
 	if (ERR_IS_ERROR(status)) return status;

	 context_ptr->song_player->play = true;
	 context_ptr->song_player->step_size = 1;
	 context_ptr->song_player->current_step = 0;
	 context_ptr->song_player->size = song_arcade_size;
	 context_ptr->song_player->data_ptr = song_arcade;
	 context_ptr->song_player->volume = 50;

 	return ERR_SUCCESS;
 }
 
