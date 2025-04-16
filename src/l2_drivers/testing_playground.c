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
     double inc   =  M_2PI * 440.0 / sampleRate;
     double absolute_inc   = M_2PI * 9.166 / 1000;
     // Pick desired amplitude (e.g. 2^23). WARNING: If too high = deafening!
     double ampl  = 3*8388608.0;
     // Initialise phase accumulator.
     double phase = 0.0;
     double absolute_phase = 0.0;
     double sine_phase = 0.0;
     // Primary function while loop
     signed int audio_sample = 0;
     signed int audio_sample_2 = 0;
 
 
     int i_2 = 0;
 
     signed int audio_samples[1000];
 
     for (int i = 0; i < 1000; i++){
         audio_samples[i] = (signed int)( ampl * sin( i * absolute_inc ) );
     }
 
 
 
     while (1) {
         //Always check the FIFO Space before writing to the left/right channel pointers
         unsigned int space;
         WM8731_getFIFOSpace(audio, &space);
         //Debugging - display FIFO space on red LEDs.
         FPGA_PIO_setOutput(leds, space, UINT32_MAX);
 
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
 
 
             audio_sample_2 = audio_samples[i_2];
 
             //WM8731_writeSample(audio, 8388608, 8388608);
 
 
             WM8731_writeSample(audio, audio_sample, audio_sample);
 
 
             i_2 = (i_2 + 1) % 1000;
 
         }
 
         //Finally reset the watchdog.
         ResetWDT();
     }
 }
 