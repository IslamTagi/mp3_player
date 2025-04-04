/*
 * DE1-SoC Audio Example
 *
 * Generates a sinusoidal tone waveform
 * Writes stereo audio to the CODEC (LINE OUT)
 *
 *  Created on: 03 Feb 2018
 *  Updated on: 11 Feb 2024
 */

#include "Util/watchdog.h"
#include "Util/macros.h"
#include "DE1SoC_Addresses/DE1SoC_Addresses.h"
#include "DE1SoC_WM8731/DE1SoC_WM8731.h"
#include "HPS_GPIO/HPS_GPIO.h"
#include "HPS_I2C/HPS_I2C.h"
#include "FPGA_PIO/FPGA_PIO.h"
#include "HPS_PrivateTimer.h"

//Include Floating Point Math Libraries
#include <math.h>

//Debugging Function (same as last lab)
#include <stdlib.h>
void exitOnFail(HpsErr_t status){
    if (ERR_IS_ERROR(status)) {
        exit((int)status); //Add breakpoint here to catch failure
    }
}

//
// Main Function
// =============
int main(void) {
    //Drivers
    FPGAPIOCtx_t* leds;
    WM8731Ctx_t*  audio;
    HPSGPIOCtx_t* gpio;
    HPSI2CCtx_t*  hpsi2c;
    HPSTimerCtx_t* timer;
    //Initialise Drivers
    exitOnFail(FPGA_PIO_initialise(LSC_BASE_RED_LEDS,LSC_CONFIG_RED_LEDS, &leds));
    exitOnFail(HPS_GPIO_initialise(LSC_BASE_ARM_GPIO, ARM_GPIO_DIR, ARM_GPIO_I2C_GENERAL_MUX, 0, &gpio));
    exitOnFail(HPS_I2C_initialise(LSC_BASE_I2C_GENERAL, I2C_SPEED_STANDARD, &hpsi2c));
    exitOnFail(WM8731_initialise(LSC_BASE_AUDIOCODEC, &hpsi2c->i2c, &audio));
    exitOnFail(HPS_Timer_initialise(LSC_BASE_PRIV_TIM, &timer));

    //  Configuring and enabling timer
    exitOnFail(HPS_Timer_configure(timer, TIMER_MODE_EVENT, 0, UINT32_MAX));
    exitOnFail(HPS_Timer_enable(timer, 0));

    //Clear both FIFOs
    WM8731_clearFIFO(audio, true,true);
    //Initialise Phase Accumulator
    unsigned int sampleRate;
    WM8731_getSampleRate(audio, &sampleRate);
    // Calculate the phase increment based on desired frequency - e.g. 440Hz
    double inc   = 440.0 * M_2PI / sampleRate;
    // Pick desired amplitude (e.g. 2^23). WARNING: If too high = deafening!
    double ampl  = 3*8388608.0;
    // Initialise phase accumulator.
    double phase = 0.0;
    // Primary function while loop
    signed int audio_sample = 0;

    unsigned int time_tracker_a = 0;
    unsigned int time_tracker_b = 0;
    unsigned int time_difference = 0;
    double		 time_difference_seconds = 0.0;

    while (1) {
        //Always check the FIFO Space before writing to the left/right channel pointers
    	unsigned int space;
    	WM8731_getFIFOSpace(audio, &space);
        //Debugging - display FIFO space on red LEDs.
        FPGA_PIO_setOutput(leds, space, UINT32_MAX);

        HPS_Timer_getTime(timer, &time_tracker_a);

        //If there is space in the write FIFO for both channels:
        if (space > 0) {
            //Increment the phase
            phase = phase + inc;
            //Ensure phase is wrapped to range 0 to 2Pi (range of sin function)
            while (phase >= M_2PI) {
                phase = phase - M_2PI;
            }
            // Calculate next sample of the output tone.
            audio_sample = (signed int)( ampl * sin( phase ) );
            // Output tone to left and right channels.
            WM8731_writeSample(audio, audio_sample, audio_sample);
        }

        HPS_Timer_getTime(timer, &time_tracker_b);
        time_difference = time_tracker_a - time_tracker_b;
        HPS_convertToSeconds(timer, time_difference, &time_difference_seconds);

        //Finally reset the watchdog.
        ResetWDT();
    }
}
