/* 
 * Button Task
 * ------------------------------
 * Description: 
 * Controls states based on read button states
 *
 * Author: Islam Mohamed & Abdelkarim Deesi
 *
 * Change Log:
 *
 * Date       | Changes
 * -----------+----------------------------------
 * 14.04.2025 | Creation of button task
 *
*/

#ifndef L4_TASKS__BUTTON_TASK_H_
#define L4_TASKS__BUTTON_TASK_H_

#include "Util/bit_helpers.h"
#include "Util/error.h"
#include "l1_hal/de1soc_buttons.h"
#include "l2_drivers/button_manager.h"

#define NUM_BUTTONS 4

typedef struct
{
    uint32_t* base_address_ptr;
    PushButtonContext_t* push_button_context_ptr[NUM_BUTTONS];
    ButtonManager_t button_manager;
    
} ButtonTask_t;

// modify and library options lists
HpsErr_t _ButtonTask_nextModifyOption(ButtonTask_t* button_task_ptr, void* data_context_ptr);
HpsErr_t _ButtonTask_selectModifyOption(ButtonTask_t* button_task_ptr, void* data_context_ptr);
HpsErr_t _ButtonTask_nextLibraryOption(ButtonTask_t* button_task_ptr, void* data_context_ptr);
HpsErr_t _ButtonTask_selectLibraryOption(ButtonTask_t* button_task_ptr, void* data_context_ptr);

// audio mode
HpsErr_t _ButtonTask_toggleAudioModeState(void* task_context_ptr, void* data_context_ptr);
HpsErr_t _ButtonTask_selectAudioModeOption(ButtonTask_t* button_task_ptr, void* data_context_ptr);

// leds
HpsErr_t _ButtonTask_toggleLedDirection(void* task_context_ptr, void* data_context_ptr);
HpsErr_t _ButtonTask_clearLeds(ButtonTask_t* button_task_ptr, void* data_context_ptr);
HpsErr_t _ButtonTask_fillLeds(ButtonTask_t* button_task_ptr, void* data_context_ptr);
HpsErr_t _ButtonTask_IncrementLayers(ButtonTask_t* button_task_ptr, void* data_context_ptr);
HpsErr_t _ButtonTask_ToggletLayerIncrementDirection(void* task_context_ptr, void* data_context_ptr);

// set system states
HpsErr_t _ButtonTask_setSystemStateIdle(void* task_context_ptr, void* data_context_ptr);
HpsErr_t _ButtonTask_setSystemStateModify(void* task_context_ptr, void* data_context_ptr);
HpsErr_t _ButtonTask_setSystemStateLibrary(void* task_context_ptr, void* data_context_ptr);

// pause/play
HpsErr_t _ButtonTask_togglePausePlayState(void* task_context_ptr, void* data_context_ptr);

// volume
HpsErr_t _ButtonTask_singleIncrementVolume(void* task_context_ptr, void* data_context_ptr);
HpsErr_t _ButtonTask_largeIncrementVolume(void* task_context_ptr, void* data_context_ptr);
HpsErr_t _ButtonTask_singleDecrementVolume(void* task_context_ptr, void* data_context_ptr);
HpsErr_t _ButtonTask_largeDecrementVolume(void* task_context_ptr, void* data_context_ptr);

// interact with song
HpsErr_t _ButtonTask_fastForward(void* task_context_ptr, void* data_context_ptr);
HpsErr_t _ButtonTask_rewind(void* task_context_ptr, void* data_context_ptr);
HpsErr_t _ButtonTask_skipSong(void* task_context_ptr, void* data_context_ptr);
HpsErr_t _ButtonTask_restartSong(void* task_context_ptr, void* data_context_ptr);

void ButtonTask_start(void* task_context_ptr, void* data_context_ptr);
void ButtonTask_execute(void* task_context_ptr, void* data_context_ptr);
void ButtonTask_stop(void* task_context_ptr, void* data_context_ptr);
void ButtonTask_cleanup(void* task_context_ptr, void* data_context_ptr);

#endif /*L4_TASKS__BUTTON_TASK_H_*/
