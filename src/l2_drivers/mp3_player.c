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

#define MAX_AUDIO_CODEC_VOLUME 107
#define MIN_AUDIO_CODEC_VOLUME 47

#define MAX_DATA_MODEL_VOLUME 10
#define MIN_DATA_MODEL_VOLUME 0

const uint32_t (*song_arrays[])[2] = {
	short_mario_song,
	short_surround_song
};

const uint32_t song_sizes[] = {
	SHORT_MARIO_SIZE,
	SHORT_SURROUND_SIZE
};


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

	context_ptr->song_ptr = song_arrays[1];
	context_ptr->array_total_size = song_sizes[1];
	context_ptr->local_current_step = 0;
	context_ptr->local_volume = MAX_DATA_MODEL_VOLUME;
	context_ptr->local_step_size = 1;

	MP3Player_setVolume(context_ptr, context_ptr->local_volume);

 	return ERR_SUCCESS;
 }
 
 HpsErr_t MP3Player_playSong(MP3Player_t* context_ptr) {

	HpsErr_t status;

	 // Check if the FIFO is empty
	 uint32_t fifo_space_available;
	 status = WM8731_getFIFOSpace(context_ptr->audio_driver, &fifo_space_available);

	if (fifo_space_available) {

		unsigned int idx = context_ptr->local_current_step;

		for (unsigned int i = 0; i < fifo_space_available; i++) {

			unsigned int right_sample = context_ptr->song_ptr[idx][0];
			unsigned int left_sample = context_ptr->song_ptr[idx][1];

			WM8731_writeSample(context_ptr->audio_driver, left_sample, right_sample);
			idx = (idx + context_ptr->local_step_size) % context_ptr->array_total_size;
		}
		context_ptr->local_current_step = idx;
	}

	return ERR_SUCCESS;
 }


 HpsErr_t MP3Player_setCurrentStep(MP3Player_t* context_ptr, uint32_t current_step) {
	context_ptr->local_current_step = current_step;

	return ERR_SUCCESS;
 }

 HpsErr_t MP3Player_setVolume(MP3Player_t* context_ptr, uint8_t volume) {

	uint32_t scaled_volume = MIN_AUDIO_CODEC_VOLUME + (uint32_t)volume * 6;

	WM8731_writeRegister(context_ptr->audio_driver, WM8731_REG_LEFTOUTCNTRL, scaled_volume);
	WM8731_writeRegister(context_ptr->audio_driver, WM8731_REG_RIGHTOUTCNTRL, scaled_volume);

	context_ptr->local_volume = volume;
	
	return ERR_SUCCESS;

 }


