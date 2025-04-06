/*
 * Sine Generator Driver
 * ------------------------------
 * Description:
 *
 * Driver for the WM8731 Audio Controller in the Leeds SoC Computer
 *
 * A driver to easily generate a sine wave at different frequencies and amplitudes
 *
 * Author: Ryan Jamal
 *
 * Change Log:
 *
 * Date       | Changes
 * -----------+-------------------------------
 * 04/04/2025 | Set up initial file
 *
 */

#include "SineGenerator.h"


//Initialise Sine Generator
// - base is memory-mapped address of audio controller data interface
// - If base is NULL, provides access to the I2C configuration interface only.
// - i2c is a generic I2C driver instance used to configure the controller.
HpsErr_t sine_generator_initialise( void* base, sine_generator** pCtx, unsigned int number_of_frequencies) {

	// Allocating  memory for the sine_generator struct
	*pCtx = calloc(1, sizeof(sine_generator));
	if (*pCtx == NULL) return ERR_ALLOCFAIL;

	//  Allocating an array for all the sine-tones
	(*(*pCtx)->tones) = calloc(number_of_frequencies, sizeof(sine_tone));
	if (*(*pCtx)->tones == NULL) return ERR_ALLOCFAIL;

	(*pCtx)->number_of_frequencies = number_of_frequencies;

	HPSGPIOCtx_t* gpio;
	HPS_GPIO_initialise(LSC_BASE_ARM_GPIO, ARM_GPIO_DIR, ARM_GPIO_I2C_GENERAL_MUX, 0, &gpio);

	//  Initialising i2c protocol to configure external driver
	HPSI2CCtx_t*  hpsi2c;
	HpsErr_t status = HPS_I2C_initialise(LSC_BASE_I2C_GENERAL, I2C_SPEED_STANDARD, &hpsi2c);
	if (ERR_IS_ERROR(status)) return status;

	//  Initialising IP core audio driver
	status = WM8731_initialise(base, &hpsi2c->i2c, &((*pCtx)->audio));
	if (ERR_IS_ERROR(status)) return status;

	WM8731_clearFIFO((*pCtx)->audio, true,true);

	return ERR_SUCCESS;
}


//Check if driver initialised
// - Returns true if driver previously initialised
// - WM8731_initialise() must be called if false.
_Bool sine_generator_isInitialised( sine_generator* ctx){
	return DriverContextCheckInit(ctx->audio);
}

//  Function to create notes for the sine-generator
HpsErr_t sine_generator_create_notes(sine_generator* pCtx, float (*harmonics)[2]){

	float frequency;
	float amplitude;

	for (int i = 0; i < pCtx->number_of_frequencies; i++) {
	    float frequency = harmonics[i][0];
	    float amplitude = harmonics[i][1];
	    standard_tone(frequency, amplitude, &(pCtx->tones[i]));
	}

	//  Calculating total amplitude for scaling
	_calculate_total_amplitude(pCtx);

	return ERR_SUCCESS;
}

void standard_tone(double frequency, double amplitude, sine_tone** tone_ret){

	//  Create waveform according to given parameters
	sine_wave* wave = calloc(1, sizeof(sine_wave));
		wave->frequency = frequency;
		wave->amplitude = amplitude * 8388608;

	//  Given the waveform, initialise the parameters needed to run the audio CODEC
	//  right: play on right side of speaker
	//  left:  play on left side of speaker
	//  inc:   step size of NCO
	//  phase: current phase of NCO
	sine_tone* tone = calloc(1, sizeof(sine_tone));
	tone->waveform = wave;
	tone->play = 0;
	tone->right = 1;
	tone->left = 1;
	tone->inc = wave->frequency * M_2PI / 48000.0;
	tone->phase = 0;

	*tone_ret = tone;
}

void play(sine_generator* generator_ptr) {
	signed int left_sample = 0;
	signed int right_sample = 0;

	double scaled_amplitude = 0;

	for (int i = 0; i < generator_ptr->number_of_frequencies; i++) {
		sine_tone* tone = generator_ptr->tones[i];

		if (tone->play) {
			tone->phase += tone->inc;

			if (tone->phase >= M_2PI) {
				tone->phase -= M_2PI;
			}

			signed int sample = (signed int)(tone->waveform->amplitude * sin(tone->phase));

			if (tone->left)  left_sample  += sample;
			if (tone->right) right_sample += sample;
		}
	}

	WM8731_writeSample(generator_ptr->audio, left_sample, right_sample);
}

void edit_note(sine_generator* generator_ptr, double frequency, _Bool play, _Bool left, _Bool right){

	for (int i = 0; i < generator_ptr->number_of_frequencies; i++) {

			sine_tone* tone = generator_ptr->tones[i];

			if(tone->waveform->frequency == frequency){
				tone->play = play;
				tone->left = left;
				tone->right = right;
			}
	}
}


void toggle_note(sine_generator* generator_ptr, double frequency) {

	for (int i = 0; i < generator_ptr->number_of_frequencies; i++) {

		sine_tone* tone = generator_ptr->tones[i];

		if(tone->waveform->frequency == frequency){
			tone->play = !tone->play;
		}
	}
}


 _Bool fifo_space_available(sine_generator* generator_ptr) {

	unsigned int space;

	WM8731_getFIFOSpace(generator_ptr->audio, &space);

	//If there is space in the write FIFO for both channels:
	if (space > 0) {return 1;}
	else {return 0;}
}

void _calculate_total_amplitude(sine_generator* generator_ptr) {

	double total_amplitude = 0;

	for (int i = 0; i < generator_ptr->number_of_frequencies; i++) {
		sine_tone* tone = generator_ptr->tones[i];
			total_amplitude += tone->waveform->amplitude;
		}

	generator_ptr->total_amplitude = total_amplitude;
}

