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
HpsErr_t sine_generator_initialise( void* base, I2CCtx_t* i2c, sine_generator** pCtx) {

	HpsErr_t status = WM8731_initialise(base, i2c, &(*pCtx)->audio);
	if (ERR_IS_ERROR(status)) return status;

	(*pCtx)->tone->waveform->amplitude = 0;
	(*pCtx)->tone->waveform->frequency = 0;
	(*pCtx)->tone->inc 				   = 0;
	(*pCtx)->tone->phase 			   = 0;
	(*pCtx)->tone->right 			   = 1;
	(*pCtx)->tone->left 			   = 1;

	return ERR_SUCCESS;
}


//  Function to configure sine-generator
HpsErr_t sine_generator_configure( void* base, I2CCtx_t* i2c, sine_generator** pCtx);

//Check if driver initialised
// - Returns true if driver previously initialised
// - WM8731_initialise() must be called if false.
bool sine_generator_isInitialised( sine_generator* ctx);


sine_tone custom_tone(double frequency, double amplitude, _Bool left, _Bool right, unsigned int sampleRate) {

	//  Create waveform according to given parameters
	sine_wave* wave = calloc(1, sizeof(sine_wave));
	wave->frequency = frequency;
	wave->amplitude = amplitude * 8388608.0;

	//  Given the waveform, initialise the parameters needed to run the audio CODEC
	//  right: play on right side of speaker
	//  left:  play on left side of speaker
	//  inc:   step size of NCO
	//  phase: current phase of NCO
	sine_tone tone = {
			.waveform = wave,
			.right = right,
			.left = left};

	tone.inc = tone.waveform->frequency * M_2PI / (double)sampleRate;
	tone.phase = 0;

	return tone;
}

sine_tone standard_tone(double frequency, double amplitude){

	//  Create waveform according to given parameters
	sine_wave* wave = calloc(1, sizeof(sine_wave));
		wave->frequency = frequency;
		wave->amplitude = amplitude * 8388608.0;

	//  Given the waveform, initialise the parameters needed to run the audio CODEC
	//  right: play on right side of speaker
	//  left:  play on left side of speaker
	//  inc:   step size of NCO
	//  phase: current phase of NCO
	sine_tone tone = {
				.waveform = wave,
				.right = 1,
				.left = 1};

		tone.inc = tone.waveform->frequency * M_2PI / 48000.0;
		tone.phase = 0;

		return tone;
}

signed int play_tone(sine_tone* tone){

	tone->phase = tone->phase + tone->inc;

	while (tone->phase >= M_2PI) {
		tone->phase = tone->phase - M_2PI;
	}

	return (signed int)( tone->waveform->amplitude * sin( tone->phase ));

}
