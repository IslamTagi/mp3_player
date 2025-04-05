#ifndef SINE_GENERATOR_H_
#define SINE_GENERATOR_H_

#include <stdbool.h>
#include "Util/macros.h"
#include <math.h>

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
	sine_wave waveform;
	double inc;
	double phase;
	_Bool right, left;

} sine_tone;

sine_tone custom_tone(double frequency, double amplitude, _Bool left, _Bool right, unsigned int sampleRate);

sine_tone standard_tone(double frequency, double amplitude);

signed int play_tone(sine_tone* tone);

#endif
