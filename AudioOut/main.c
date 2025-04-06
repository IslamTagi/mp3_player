/*
 * DE1-SoC Standard Tone Generator
 *
 * Driver to generate sinusoidal tone waveform, with
 * configurable parameters (Volume, pitch)
 *
 */

#include "Util/watchdog.h"
#include <stdlib.h>
#include "SineGenerator/SineGenerator.h"

float harmonics[][2] = {
		{440.0f, 4},
		{1200.0, 4}
};

//Debugging Function (brought from labs 2.2 and 3.1 - ELEC5620)
void exitOnFail(HpsErr_t status){
    if (ERR_IS_ERROR(status)) {
    	exit((int)status);
    }
}


int main(void) {
	SineGenerator_t*  sine_generator_ptr;
	//HPSTimerCtx_t* timer;

    exitOnFail(SineGenerator_initialise(LSC_BASE_AUDIOCODEC, &sine_generator_ptr, 2));

    HpsErr_t status;
    status = SineGenerator_createNotes(sine_generator_ptr, harmonics);

    TransportControl_t transport_control = {
        .play = ON,
        .right_speaker = ON,
        .left_speaker = ON
    };

    SineGenerator_editNote(sine_generator_ptr, 440.0, transport_control);
    SineGenerator_editNote(sine_generator_ptr, 1200.0, transport_control);

    while (1) {

        //If there is space in the write FIFO for both channels:
        if (SineGenerator_isFifoSpaceAvailable(sine_generator_ptr)) {
        	SineGenerator_play(sine_generator_ptr);
        }

        //Reset the watchdog.
        ResetWDT();
    }
}
