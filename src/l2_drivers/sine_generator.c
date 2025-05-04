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

#include "l2_drivers/sine_generator.h"


// //Initialise Sine Generator
// HpsErr_t SineGenerator_initialise(SineGenerator_t** context_dptr, void* base, unsigned int total_number_of_frequencies) {

// 	if (context_dptr == NULL) return ERR_NULLPTR;
// 	*context_dptr = calloc(1, sizeof(SineGenerator_t));
// 	if (*context_dptr == NULL) return ERR_ALLOCFAIL;

// 	// Error checking base
// 	if (!pointerIsAligned(base, sizeof(unsigned int))) return ERR_ALIGNMENT;

// 	SineGenerator_t* context = *context_dptr;

// 	//  Allocating an array for all the sine-tones
// 	(*context_dptr)->tones = calloc(total_number_of_frequencies, sizeof(SineTone_t*));
// 	if ((*context_dptr)->tones == NULL) return ERR_ALLOCFAIL;

// 	//  Saving total number of frequencies in the harmonics array
// 	(*context_dptr)->total_number_of_frequencies = total_number_of_frequencies;

// 	//  Initialising GPIO for i2c communications
// 	HPSGPIOCtx_t* gpio;
// 	HpsErr_t status = HPS_GPIO_initialise(LSC_BASE_ARM_GPIO, ARM_GPIO_DIR, ARM_GPIO_I2C_GENERAL_MUX, 0, &gpio);
// 	if(ERR_IS_ERROR(status)) return status;

// 	//  Initialising i2c protocol to configure external audio driver
// 	HPSI2CCtx_t*  hpsi2c;
// 	status = HPS_I2C_initialise(LSC_BASE_I2C_GENERAL, I2C_SPEED_STANDARD, &hpsi2c);
// 	if (ERR_IS_ERROR(status)) return status;

// 	//  Initialising IP core audio driver
// 	status = WM8731_initialise(base, &hpsi2c->i2c, &((*context_dptr)->audio));
// 	if (ERR_IS_ERROR(status)) return status;


// 	//  Clearing FIFO for further reading
// 	status = WM8731_clearFIFO((*context_dptr)->audio, true,true);
// 	if (ERR_IS_ERROR(status)) return status;

// 	return ERR_SUCCESS;
// }


// //Check if driver initialised
// HpsErr_t SineGenerator_isInitialised( SineGenerator_t* context){
// 	return DriverContextCheckInit(context->audio);
// }

// /*  Function to create notes for the sine-generator
//  *  Takes a 2D array containing all the harmonics that will be played at some point during runtime
//  *  The first element is the frequency and the second element is the amplitude
//  */
// HpsErr_t SineGenerator_createNotes(SineGenerator_t* context_ptr, float (*harmonics_array)[2]){

// 	HpsErr_t status;

// 	float frequency;
// 	float amplitude;

// 	//  Loops through each (frequency, amplitude) set in the harmonics array and creates a corresponding sine-tone
// 	for (int i = 0; i < context_ptr->total_number_of_frequencies; i++)
// 	{
// 	    float frequency = harmonics_array[i][0];
// 	    float amplitude = harmonics_array[i][1];

// 	    status = _SineGenerator_createStandardTone(frequency, amplitude, &(context_ptr->tones[i]));
// 	    if(ERR_IS_ERROR(status)) return status;
// 	}

// 	//  Calculating total amplitude for scaling
// 	status = SineGenerator_calculateTotalAmplitude(context_ptr);
// 	if(ERR_IS_ERROR(status)) return status;

// 	return ERR_SUCCESS;
// }


// /*  Creates a standard sine-tone given a frequency and amplitude
//  *  Returns sine-tone to tone_return parameter
//  */
// HpsErr_t _SineGenerator_createStandardTone(double frequency, double amplitude, SineTone_t** tone_return){

// 	//  Allocating memory for sine-wave structure and initialising values
// 	SineWave_t* wave = calloc(1, sizeof(SineWave_t));
// 	if (wave == NULL) return ERR_ALLOCFAIL;
// 	wave->frequency = frequency;
// 	wave->amplitude = amplitude * 8388608;

// 	//  Allocating memory for sine-wave structure and initialising values
// 	SineTone_t* tone = calloc(1, sizeof(SineTone_t));
// 	if (tone == NULL) return ERR_ALLOCFAIL;
// 	tone->waveform = wave;
// 	tone->tranport_control = calloc(1, sizeof(TransportControl_t));
// 	tone->tranport_control->play = 0;
// 	tone->tranport_control->right_speaker = 1;
// 	tone->tranport_control->left_speaker = 1;
// 	tone->inc = wave->frequency * M_2PI / 48000.0;
// 	tone->phase = 0;

// 	*tone_return = tone;

// 	return ERR_SUCCESS;
// }

// //  Plays the next increment for every sine-tone that has transport control "play" set to "ON"
// HpsErr_t SineGenerator_play(SineGenerator_t* generator_ptr) {

// 	signed int left_sample = 0;
// 	signed int right_sample = 0;

// 	//  Loops through each frequency available and sums their total contribution to the next sample
// 	if(false == generator_ptr->rendered)
// 	{
			
// 	}
// 	for (int i = 0; i < generator_ptr->total_number_of_frequencies; i++)
// 	{
// 		SineTone_t* tone = generator_ptr->tones[i];

// 		//  Checks if transport control "play" is set to "ON"
// 		if (tone->tranport_control->play)
// 		{

// 			//  Calculates the next increment of the NCO
// 			tone->phase += tone->inc;

// 			//  Modulo statement for phase
// 			if (tone->phase >= M_2PI)
// 			{
// 				tone->phase -= M_2PI;
// 			}

// 			//  Sample is written to the left and/or right speaker, depending on transport control attributes
// 			signed int sample = (signed int)(tone->waveform->amplitude * sin(tone->phase));

// 			if (tone->tranport_control->left_speaker)  left_sample  += sample;
// 			if (tone->tranport_control->right_speaker) right_sample += sample;
// 		}
// 	}

// 	//  Sample is written to the left and right speakers
// 	HpsErr_t status = WM8731_writeSample(generator_ptr->audio, left_sample, right_sample);

// 	return status;
// }

// /*  A function that edits an initiated note
//  *  The note is indexed by its frequency, and its attributes are edited according to a transport control structure
//  */
// HpsErr_t SineGenerator_editNote(SineGenerator_t* generator_ptr, double frequency, TransportControl_t transport_control){

// 	if (frequency < 0) return ERR_OUTRANGE;

// 	//  Loops through each frequency and updating the relevant note
// 	for (int i = 0; i < generator_ptr->total_number_of_frequencies; i++)
// 	{

// 			SineTone_t* tone = generator_ptr->tones[i];

// 			//  Indexing the note
// 			if(tone->waveform->frequency == frequency)
// 			{
// 				tone->tranport_control->play = transport_control.play;
// 				tone->tranport_control->left_speaker = transport_control.left_speaker;
// 				tone->tranport_control->right_speaker = transport_control.right_speaker;

// 				return ERR_SUCCESS;
// 			}
// 	}

// 	//  Returns ERR_NOTFOUND only if the above if-statement fails - I.e. frequency was not found
// 	return ERR_NOTFOUND;
// }


// //  A function to simplify the toggling of a note - no transport control structure required
// HpsErr_t SineGenerator_toggleNote(SineGenerator_t* generator_ptr, double frequency) {

// 	if (frequency < 0) return ERR_OUTRANGE;

// 	//  Indexes the frequency and toggles it
// 	for (int i = 0; i < generator_ptr->total_number_of_frequencies; i++)
// 	{

// 		SineTone_t* tone = generator_ptr->tones[i];

// 		if(tone->waveform->frequency == frequency)
// 		{
// 			tone->tranport_control->play = !tone->tranport_control->play;

// 			return ERR_SUCCESS;
// 		}
// 	}

// 	//  Returns ERR_NOTFOUND only if the above if-statement fails - I.e. frequency was not found
// 	return ERR_NOTFOUND;
// }

// //  Checks if FIFO space is available for writing
// HpsErr_t SineGenerator_isFifoSpaceAvailable(SineGenerator_t* generator_ptr, _Bool* space_available_ptr) {

// 	unsigned int space;

// 	WM8731_getFIFOSpace(generator_ptr->audio, &space);

// 	if (space > 0)
// 	{
// 		*space_available_ptr = 1;
// 	}
// 	else
// 	{
// 		*space_available_ptr = 0;
// 	}

// 	return ERR_SUCCESS;
// }

// //  Calculates total amplitudes across all signals for to allow scaling volume
// HpsErr_t SineGenerator_calculateTotalAmplitude(SineGenerator_t* generator_ptr) {

// 	double total_amplitude = 0;

// 	//  Loops through each frequency and adds the amplitude to an accumulator
// 	for (int i = 0; i < generator_ptr->total_number_of_frequencies; i++)
// 	{
// 		SineTone_t* tone = generator_ptr->tones[i];
// 			total_amplitude += tone->waveform->amplitude;
// 	}

// 	//  Sets the total_amplitude attribute for the sine generator
// 	generator_ptr->total_amplitude = total_amplitude;

// 	return ERR_SUCCESS;
// }

