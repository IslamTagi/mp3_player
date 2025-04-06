#ifndef SINE_GENERATOR_H_
#define SINE_GENERATOR_H_

#include "Util/macros.h"
#include <math.h>
#include "DE1SoC_WM8731/DE1SoC_WM8731.h"
#include "HPS_I2C/HPS_I2C.h"
#include "Util/error.h"
#include "DE1SoC_Addresses/DE1SoC_Addresses.h"
#include "HPS_GPIO/HPS_GPIO.h"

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

typedef struct {
	double frequency;
	double amplitude;

} sine_wave;

typedef struct {
	sine_wave* waveform;
	double inc;
	double phase;
	_Bool play;
	_Bool right, left;

} sine_tone;

typedef struct {
	WM8731Ctx_t* audio;
	sine_tone** tones;
	unsigned int number_of_frequencies;
	double total_amplitude;
} sine_generator;

//Initialise Sine Generator
// - base is memory-mapped address of audio controller data interface
// - If base is NULL, provides access to the I2C configuration interface only.
// - i2c is a generic I2C driver instance used to configure the controller.
HpsErr_t sine_generator_initialise( void* base, sine_generator** pCtx, unsigned int number_of_frequencies);

//Check if driver initialised
// - Returns true if driver previously initialised
// - WM8731_initialise() must be called if false.
_Bool sine_generator_isInitialised( sine_generator* ctx );

//  Function to create notes for the sine-generator
HpsErr_t sine_generator_create_notes(sine_generator* pCtx, float (*harmonics)[2]);

void standard_tone(double frequency, double amplitude, sine_tone** tone_ret);

void play(sine_generator* generator_ptr);

void edit_note(sine_generator* generator_ptr, double frequency, _Bool play, _Bool left, _Bool right);

void toggle_note(sine_generator* generator_ptr, double frequency);

_Bool fifo_space_available(sine_generator* generator_ptr);

void _calculate_total_amplitude(sine_generator* generator_ptr);

#endif
