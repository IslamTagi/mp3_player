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
#include "HPS_I2C/HPS_I2C.h"
#include "FPGA_PIO/FPGA_PIO.h"
#include "HPS_PrivateTimer.h"
#include <stdlib.h>
#include <math.h>
#include "SineGenerator/SineGenerator.h"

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
    WM8731Ctx_t*  audio;
    HPSGPIOCtx_t* gpio;
    HPSI2CCtx_t*  hpsi2c;
    HPSTimerCtx_t* timer;
    //Initialise Drivers
    exitOnFail(HPS_GPIO_initialise(LSC_BASE_ARM_GPIO, ARM_GPIO_DIR, ARM_GPIO_I2C_GENERAL_MUX, 0, &gpio));
    exitOnFail(HPS_I2C_initialise(LSC_BASE_I2C_GENERAL, I2C_SPEED_STANDARD, &hpsi2c));
    exitOnFail(WM8731_initialise(LSC_BASE_AUDIOCODEC, &hpsi2c->i2c, &audio));
    exitOnFail(HPS_Timer_initialise(LSC_BASE_PRIV_TIM, &timer));

    //  Configuring and enabling timer
    exitOnFail(HPS_Timer_configure(timer, TIMER_MODE_EVENT, 0, UINT32_MAX));
    exitOnFail(HPS_Timer_enable(timer, 0));

    //  Preparing variables for audio
    WM8731_clearFIFO(audio, true,true);
    unsigned int sampleRate;
    WM8731_getSampleRate(audio, &sampleRate);

    //  Creating notes
// sine_tone tone_1 = standard_tone(400, 2);
    // sine_tone tone_2 = standard_tone(4000, 2);

    while (1) {
        //Always check the FIFO Space before writing to the left/right channel pointers
    	unsigned int space;
    	WM8731_getFIFOSpace(audio, &space);

        //If there is space in the write FIFO for both channels:
        if (space > 0) {


            // Output tone to left and right channels.
            // WM8731_writeSample(audio, play_tone(&tone_1), play_tone(&tone_2));

        	//WM8731_writeSample(audio, play_tone(&tone_1), play_tone(&tone_1));
        	//WM8731_writeSample(audio, play_tone(&tone_2), play_tone(&tone_2));
        }

        //Finally reset the watchdog.
        ResetWDT();
    }
}
