#ifndef L2_DRIVERS__SINE_GENERATOR_H_
#define L2_DRIVERS__SINE_GENERATOR_H_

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
	int32_t samples_index;
	int32_t samples_size;
    signed int* audio_samples[1000];
} SineTone_t;

typedef struct {
	WM8731Ctx_t* audio;
	SineTone_t** tones;
	unsigned int total_number_of_frequencies;
	double total_amplitude;
	_Bool rendered;
} SineGenerator_t;

//Initialise Sine Generator
HpsErr_t SineGenerator_initialise(SineGenerator_t** context_dptr, void* base, unsigned int total_number_of_frequencies);

//Check if driver initialised
HpsErr_t SineGenerator_isInitialised( SineGenerator_t* ctx );

/*  Function to create notes for the sine-generator
 *  Takes a 2D array containing all the harmonics that will be played at some point during runtime
 *  The first element is the frequency and the second element is the amplitude
 */
HpsErr_t SineGenerator_createNotes(SineGenerator_t* context_ptr, float (*harmonics_array)[2]);

/*  Creates a standard sine-tone given a frequency and amplitude
 *  Returns sine-tone to tone_return parameter
 */
HpsErr_t _SineGenerator_createStandardTone(double frequency, double amplitude, SineTone_t** tone_return);

//  Plays the next increment for every sine-tone that has transport control "play" set to "ON"
HpsErr_t SineGenerator_play(SineGenerator_t* generator_ptr);

/*  A function that edits an initiated note
 *  The note is indexed by its frequency, and its attributes are edited according to a transport control structure
 */
HpsErr_t SineGenerator_editNote(SineGenerator_t* generator_ptr, double frequency, TransportControl_t transport_control);

//  A function to simplify the toggling of a note - no transport control structure required
HpsErr_t SineGenerator_toggleNote(SineGenerator_t* generator_ptr, double frequency);

//  Checks if FIFO space is available for writing
HpsErr_t SineGenerator_isFifoSpaceAvailable(SineGenerator_t* generator_ptr, _Bool* space_available_ptr);

//  Calculates total amplitudes across all signals for to allow scaling volume
HpsErr_t SineGenerator_calculateTotalAmplitude(SineGenerator_t* generator_ptr);

#endif /*L2_DRIVERS__SINE_GENERATOR_H_*/
