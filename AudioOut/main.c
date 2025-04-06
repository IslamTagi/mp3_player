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
#include "HPS_PrivateTimer.h"

float harmonics[][2] = {
		{440.0f, 0.5},
		{1200.0, 0.5}
};

//Debugging Function (brought from labs 2.2 and 3.1 - ELEC5620)
void exitOnFail(HpsErr_t status){
    if (ERR_IS_ERROR(status)) {
    	exit((int)status);
    }
}


int main(void) {
	sine_generator*  sine_generator_ptr;
	//HPSTimerCtx_t* timer;

    exitOnFail(sine_generator_initialise(LSC_BASE_AUDIOCODEC, &sine_generator_ptr, 2));
    //exitOnFail(HPS_Timer_initialise(LSC_BASE_PRIV_TIM, &timer));
	//exitOnFail(HPS_Timer_configure(timer, TIMER_MODE_EVENT, 0, UINT32_MAX));
	//exitOnFail(HPS_Timer_enable(timer, 0));

    /*
    unsigned int time_tracker_a = 0;
    unsigned int time_tracker_b = 0;
    unsigned int time_difference = 0;
    double		 time_difference_seconds = 0.0; */

    HpsErr_t status;
    status = sine_generator_create_notes(sine_generator_ptr, harmonics);

    //HPS_Timer_getTime(timer, &time_tracker_a);

    edit_note(sine_generator_ptr, 440.0, 1, 1, 1);
    edit_note(sine_generator_ptr, 1200.0, 1, 1, 1);

    while (1) {

        //If there is space in the write FIFO for both channels:
        if (fifo_space_available(sine_generator_ptr)) {
        	play(sine_generator_ptr);
        }

        int a;
        /*
        HPS_Timer_getTime(timer, &time_tracker_b);
		time_difference = time_tracker_a - time_tracker_b;
		HPS_convertToSeconds(timer, time_difference, &time_difference_seconds);

		if(time_difference_seconds >= 2.0f){
			time_tracker_a = time_tracker_b;
			toggle_note(sine_generator_ptr, 440.0);
		}*/

        //Reset the watchdog.
        ResetWDT();
    }
}
