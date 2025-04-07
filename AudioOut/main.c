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

#define TOTAL_NUMBER_OF_HARMONICS	2

float harmonics[][2] = {
		// {1200.0f, 1},
		{1800.0, 1},
		{2400.0, 1},
        
		//{880.0, 0.33}
};

TransportControl_t PLAY_LEFT = {
        .play = ON,
        .right_speaker = OFF,
        .left_speaker = ON
    };

TransportControl_t PLAY_RIGHT = {
        .play = ON,
        .right_speaker = ON,
        .left_speaker = OFF
    };

TransportControl_t PLAY_STEREO = {
        .play = ON,
        .right_speaker = ON,
        .left_speaker = ON
    };

TransportControl_t TURN_OFF = {
        .play = OFF,
        .right_speaker = OFF,
        .left_speaker = OFF
    };

//Debugging Function (brought from labs 2.2 and 3.1 - ELEC5620)
void exitOnFail(HpsErr_t status){
    if (ERR_IS_ERROR(status)) {
    	exit((int)status);
    }
}


int main(void) {
	SineGenerator_t*  sine_generator_ptr;

    exitOnFail(SineGenerator_initialise(LSC_BASE_AUDIOCODEC, &sine_generator_ptr, sizeof(harmonics)/sizeof(harmonics[0])));

    HpsErr_t status;
    status = SineGenerator_createNotes(sine_generator_ptr, harmonics);

    SineGenerator_editNote(sine_generator_ptr, 1200.0, PLAY_STEREO);
    SineGenerator_editNote(sine_generator_ptr, 1800.0, PLAY_STEREO);

    _Bool fifo_space_available;


    while (1) {

    	status = SineGenerator_isFifoSpaceAvailable(sine_generator_ptr, &fifo_space_available);

        //If there is space in the write FIFO for both channels:
        if (fifo_space_available)
        {
        	SineGenerator_play(sine_generator_ptr);
        }

        ResetWDT();
    }
}
