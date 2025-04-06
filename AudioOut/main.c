/*
 * DE1-SoC Standard Tone Generator
 *
 * Driver to generate sinusoidal tone waveform, with
 * configurable parameters (Volume, pitch)
 *
 */

#include "Util/watchdog.h"
#include "Util/macros.h"
#include "DE1SoC_Addresses/DE1SoC_Addresses.h"
#include "DE1SoC_WM8731/DE1SoC_WM8731.h"
#include "HPS_GPIO/HPS_GPIO.h"
#include "FPGA_PIO/FPGA_PIO.h"
#include "HPS_PrivateTimer.h"
#include <stdlib.h>
#include <math.h>
#include "SineGenerator/SineGenerator.h"

float harmonics[][2] = {
		{440.0f, 1.0f},
		{880.0f, 1.0f},
		{1200.0f, 1.0f}
};

//Debugging Function (brought from labs 2.2 and 3.1 - ELEC5620)
void exitOnFail(HpsErr_t status){
    if (ERR_IS_ERROR(status)) {
    	exit((int)status);
    }
}


//
// Main Function
// =============
int main(void) {
	sine_generator*  sine_generator_ptr;
    //Initialise Drivers
    exitOnFail(sine_generator_initialise(LSC_BASE_AUDIOCODEC, &sine_generator_ptr, 3));

    //  Preparing variables for audio
    //WM8731_clearFIFO(audio, true,true);
    unsigned int sampleRate;
    //WM8731_getSampleRate(audio, &sampleRate);

    //  Creating notes
// sine_tone tone_1 = standard_tone(400, 2);
    // sine_tone tone_2 = standard_tone(4000, 2);

    while (1) {
        //Always check the FIFO Space before writing to the left/right channel pointers
    	unsigned int space;
    	HpsErr_t status;
    	//WM8731_getFIFOSpace(audio, &space);

        //If there is space in the write FIFO for both channels:
        if (space > 0) {

        	status = sine_generator_create_notes(sine_generator_ptr, harmonics, 3);

            // Output tone to left and right channels.
            // WM8731_writeSample(audio, play_tone(&tone_1), play_tone(&tone_2));

        	//WM8731_writeSample(audio, play_tone(&tone_1), play_tone(&tone_1));
        	//WM8731_writeSample(audio, play_tone(&tone_2), play_tone(&tone_2));
        }

        //Finally reset the watchdog.
        ResetWDT();
    }
}
