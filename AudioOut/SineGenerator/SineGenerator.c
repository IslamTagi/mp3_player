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
HpsErr_t SineGenerator_initialise( void* base, SineGenerator_t** context_dptr, unsigned int total_number_of_frequencies) {

	// Allocating  memory for the SineGenerator_t struct
	*context_dptr = calloc(1, sizeof(SineGenerator_t));
	if (*context_dptr == NULL) return ERR_ALLOCFAIL;

	//  Allocating an array for all the sine-tones
	(*(*context_dptr)->tones) = calloc(total_number_of_frequencies, sizeof(SineTone_t));
	if (*(*context_dptr)->tones == NULL) return ERR_ALLOCFAIL;

	(*context_dptr)->total_number_of_frequencies = total_number_of_frequencies;

	HPSGPIOCtx_t* gpio;
	HPS_GPIO_initialise(LSC_BASE_ARM_GPIO, ARM_GPIO_DIR, ARM_GPIO_I2C_GENERAL_MUX, 0, &gpio);

	//  Initialising i2c protocol to configure external driver
	HPSI2CCtx_t*  hpsi2c;
	HpsErr_t status = HPS_I2C_initialise(LSC_BASE_I2C_GENERAL, I2C_SPEED_STANDARD, &hpsi2c);
	if (ERR_IS_ERROR(status)) return status;

	//  Initialising IP core audio driver
	status = WM8731_initialise(base, &hpsi2c->i2c, &((*context_dptr)->audio));
	if (ERR_IS_ERROR(status)) return status;

	WM8731_clearFIFO((*context_dptr)->audio, true,true);

	return ERR_SUCCESS;
}


//Check if driver initialised
// - Returns true if driver previously initialised
// - WM8731_initialise() must be called if false.
_Bool SineGenerator_isInitialised( SineGenerator_t* ctx){
	return DriverContextCheckInit(ctx->audio);
}

//  Function to create notes for the sine-generator
HpsErr_t SineGenerator_createNotes(SineGenerator_t* context_ptr, float (*harmonics_array)[2]){

	float frequency;
	float amplitude;

	for (int i = 0; i < context_ptr->total_number_of_frequencies; i++) {
	    float frequency = harmonics_array[i][0];
	    float amplitude = harmonics_array[i][1];
	    _SineGenerator_createStandardTone(frequency, amplitude, &(context_ptr->tones[i]));
	}

	//  Calculating total amplitude for scaling
	SineGenerator_calculateTotalAmplitude(context_ptr);

	return ERR_SUCCESS;
}

void _SineGenerator_createStandardTone(double frequency, double amplitude, SineTone_t** tone_return){

	SineWave_t* wave = calloc(1, sizeof(SineWave_t));
	wave->frequency = frequency;
	wave->amplitude = amplitude * 8388608;

	SineTone_t* tone = calloc(1, sizeof(SineTone_t));
	tone->waveform = wave;

	tone->tranport_control = calloc(1, sizeof(TransportControl_t));
	tone->tranport_control->play = 0;
	tone->tranport_control->right_speaker = 1;
	tone->tranport_control->left_speaker = 1;

	tone->inc = wave->frequency * M_2PI / 48000.0;
	tone->phase = 0;

	*tone_return = tone;
}


void SineGenerator_play(SineGenerator_t* generator_ptr) {
	signed int left_sample = 0;
	signed int right_sample = 0;

	double scaled_amplitude = 0;

	for (int i = 0; i < generator_ptr->total_number_of_frequencies; i++) {
		SineTone_t* tone = generator_ptr->tones[i];

		if (tone->tranport_control->play) {
			tone->phase += tone->inc;

			if (tone->phase >= M_2PI) {
				tone->phase -= M_2PI;
			}

			signed int sample = (signed int)(tone->waveform->amplitude * sin(tone->phase));

			if (tone->tranport_control->left_speaker)  left_sample  += sample;
			if (tone->tranport_control->right_speaker) right_sample += sample;
		}
	}

	WM8731_writeSample(generator_ptr->audio, left_sample, right_sample);
}

void SineGenerator_editNote(SineGenerator_t* generator_ptr, double frequency, TransportControl_t transport_control){

	for (int i = 0; i < generator_ptr->total_number_of_frequencies; i++) {

			SineTone_t* tone = generator_ptr->tones[i];

			if(tone->waveform->frequency == frequency){
				tone->tranport_control->play = transport_control.play;
				tone->tranport_control->left_speaker = transport_control.left_speaker;
				tone->tranport_control->right_speaker = transport_control.right_speaker;
			}
	}
}


void SineGenerator_toggleNote(SineGenerator_t* generator_ptr, double frequency) {

	for (int i = 0; i < generator_ptr->total_number_of_frequencies; i++) {

		SineTone_t* tone = generator_ptr->tones[i];

		if(tone->waveform->frequency == frequency){
			tone->tranport_control->play = !tone->tranport_control->play;
		}
	}
}


_Bool SineGenerator_isFifoSpaceAvailable(SineGenerator_t* generator_ptr) {

	unsigned int space;

	WM8731_getFIFOSpace(generator_ptr->audio, &space);

	//If there is space in the write FIFO for both channels:
	if (space > 0) {return 1;}
	else {return 0;}
}

void SineGenerator_calculateTotalAmplitude(SineGenerator_t* generator_ptr) {

	double total_amplitude = 0;

	for (int i = 0; i < generator_ptr->total_number_of_frequencies; i++) {
		SineTone_t* tone = generator_ptr->tones[i];
			total_amplitude += tone->waveform->amplitude;
		}

	generator_ptr->total_amplitude = total_amplitude;
}

