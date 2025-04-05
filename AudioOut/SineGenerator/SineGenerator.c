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

sine_tone custom_tone(double frequency, double amplitude, _Bool left, _Bool right, unsigned int sampleRate) {

	sine_tone tone = {
			.waveform.frequency = frequency,
			.waveform.amplitude = amplitude*8388608.0,
			.right = right,
			.left = left};

	tone.inc = tone.waveform.frequency * M_2PI / (double)sampleRate;
	tone.phase = 0;

	return tone;
}

sine_tone standard_tone(double frequency, double amplitude){
	sine_tone tone = {
				.waveform.frequency = frequency,
				.waveform.amplitude = amplitude*8388608.0,
				.right = true,
				.left = true};

		tone.inc = tone.waveform.frequency * M_2PI / 48000.0;
		tone.phase = 0;

		return tone;
}

signed int play_tone(sine_tone* tone){

	tone->phase = tone->phase + tone->inc;

	while (tone->phase >= M_2PI) {
		tone->phase = tone->phase - M_2PI;
	}

	return (signed int)( tone->waveform.amplitude * sin( tone->phase ));

}
