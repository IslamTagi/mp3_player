#ifndef SineGenerator_t_H_
#define SineGenerator_t_H_

#include "Util/macros.h"
#include <math.h>
#include "DE1SoC_WM8731/DE1SoC_WM8731.h"
#include "HPS_I2C/HPS_I2C.h"
#include "Util/error.h"
#include "DE1SoC_Addresses/DE1SoC_Addresses.h"
#include "HPS_GPIO/HPS_GPIO.h"

#define ON 	1
#define OFF	0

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
	_Bool play;
	_Bool left_speaker;
	_Bool right_speaker;
} TransportControl_t;

typedef struct {
	double frequency;
	double amplitude;

} SineWave_t;

//  inc:   step size of NCO
//  phase: current phase of NCO
typedef struct {
	SineWave_t* waveform;
	double inc;
	double phase;
	TransportControl_t* tranport_control;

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
HpsErr_t SineGenerator_initialise( void* base, SineGenerator_t** context_dptr, unsigned int total_number_of_frequencies);

//Check if driver initialised
// - Returns true if driver previously initialised
// - WM8731_initialise() must be called if false.
_Bool SineGenerator_isInitialised( SineGenerator_t* ctx );

//  Function to create notes for the sine-generator
HpsErr_t SineGenerator_createNotes(SineGenerator_t* context_ptr, float (*harmonics_array)[2]);

void _SineGenerator_createStandardTone(double frequency, double amplitude, SineTone_t** tone_return);

void SineGenerator_play(SineGenerator_t* generator_ptr);

void SineGenerator_editNote(SineGenerator_t* generator_ptr, double frequency, TransportControl_t transport_control);

void SineGenerator_toggleNote(SineGenerator_t* generator_ptr, double frequency);

_Bool SineGenerator_isFifoSpaceAvailable(SineGenerator_t* generator_ptr);

void SineGenerator_calculateTotalAmplitude(SineGenerator_t* generator_ptr);

#endif
