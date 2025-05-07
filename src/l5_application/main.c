/* 
 * Audio Player
 * ------------------------------
 * Description: 
 * An audio player with a built in song library
 * and interactive audio options (volume, stereo/mono)
 * through a friendly user interface
 *
 * Authors: Abdelkarim Deesi, Islam Mohamed, Ryan Jamal, Sergio Lopez Rubio
 *
 */

#include "DE1SoC_Addresses/DE1SoC_Addresses.h"
#include "Util/driver_timer.h"
#include "l1_hal/de1soc_private_timer.h"
#include "l5_application/task_list.h"
#include "l5_application/data_model_definition.h"

//Main Function
int main(void)
{

    PrivateTimerControl_t timer_control =
    {
        .parameters.timer_enable = 0b1,
        .parameters.auto_reload = 0b1
    };
    PrivateTimerContext_t* private_timer_context_ptr;
    uint32_t current_time_value = 0;
    PrivateTimerContext_initialise(LSC_BASE_PRIV_TIM, timer_control, UINT32_MAX, &private_timer_context_ptr);

    Timer_getTime(&private_timer_context_ptr->timer_context, &current_time_value);

    // initialise tasks
    TaskManager_initialise(&task_list);

    /* Main Run Loop */
    while(1)
    {
        Timer_getTime(&private_timer_context_ptr->timer_context, &current_time_value);
        data_model.time.current = current_time_value;

        TaskManager_execute(&task_list, current_time_value);

        // reset timer overflow
        Timer_checkOverflow(&private_timer_context_ptr->timer_context, true);

    }

    TaskManager_stopAll(&task_list);
    TaskManager_cleanupAll(&task_list);
}
