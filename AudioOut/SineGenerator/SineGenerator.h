#ifndef SineGenerator_t_H_
#define SineGenerator_t_H_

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
 * A driver to generate sine wave at different frequencies and amplitudes, and play them
 * through the driver for the WM8731 Audio Controller
 *
 * Author: Ryan Jamal
 *
 * Change Log:
 *
 * Date       | Changes
 * -----------+-------------------------------
 * 04/04/2025 | Set up initial file
 * 06/04/2025 | Introduced transport control functions
 *
 */


typedef struct {
	double frequency;
	double amplitude;

} SineWave_t;

typedef struct {
	SineWave_t* waveform;
	double inc;
	double phase;
	_Bool play;
	_Bool right, left;

} SineTone_t;

typedef struct {
	WM8731Ctx_t* audio;
	SineTone_t** tones;
	unsigned int total_number_of_frequencies;
	double total_amplitude;
} SineGenerator_t;

//Initialise Sine Generator
// - base is memory-mapped address of audio controller data interface
// - If base is NULL, provides access to the I2C configuration interface only.
// - i2c is a generic I2C driver instance used to configure the controller.
HpsErr_t SineGenerator_t_initialise( void* base, SineGenerator_t** context_dptr, unsigned int total_number_of_frequencies);

//Check if driver initialised
// - Returns true if driver previously initialised
// - WM8731_initialise() must be called if false.
_Bool SineGenerator_t_isInitialised( SineGenerator_t* ctx );

//  Function to create notes for the sine-generator
HpsErr_t SineGenerator_t_create_notes(SineGenerator_t* context_ptr, float (*harmonics_array)[2]);

void standard_tone(double frequency, double amplitude, SineTone_t** tone_return);

void play(SineGenerator_t* generator_ptr);

void edit_note(SineGenerator_t* generator_ptr, double frequency, _Bool play, _Bool left, _Bool right);

void toggle_note(SineGenerator_t* generator_ptr, double frequency);

_Bool fifo_space_available(SineGenerator_t* generator_ptr);

void _calculate_total_amplitude(SineGenerator_t* generator_ptr);

#endif
