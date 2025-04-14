# Coding Style for Embedded Bare-Metal C Software

## Revision History

| Author    | Date          | Changes                       |
| ---       | ---           | ---                           |
| Islam     | 06.04.2025    | Standardizing coding style    |

## Table of Contents

1. [Arm Settings](#arm-settings)  
2. [Variable Naming Conventions](#variable-naming-conventions)  
3. [Formatting Conventions](#formatting-conventions)  
4. [Coding Style](#coding-style)  
5. [File Header Templates](#file-header-templates)  
6. [Include Guards](#include-guards)  
7. [File Pair Example](#file-pair-example)  

## Arm Settings

Tabs should be converted to spaces of size 4.
Steps:

- Go to `Window` -> 'Preferences' -> 'General' -> 'Editors' -> `Text Editors`
- Select `Insert spaces for tabs`
- Make sure `Displayed tab width:` is equal to 4
- Click `Apply and Close`
- Go to `Window` -> `Preferences` -> `C/C++` -> `Code Style` -> `Formatter`
- Make sure it is set to K&R then click on `Edit...`
- Change the `Tab policy` to `Spaces only`, with a Tab and Indentation size of 4
- Rename the style to K&R Spaces then  press `Apply`


## Variable Naming Conventions

All variables should be named in *Full*, ie no abbreviations aside from `_ptr` and `_t` for a pointer and type respectively.

| Variable Type | Convention            | Example                   | Rule                                                  |
| ---           | ---                   | ---                       |---                                                    |
| Struct Type   | PascalCase_t          | `StructName_t`            | All types denoted with `_t`                           |
| Pointer       | snake_case_ptr        | `base_ptr`                | All pointers are variables with `_ptr`  or `_funcptr` for functions|
| Variables     | snake_case            | `base_address`            | All variables named in full                           |
| Private       | _{convention}         | `_variable_name`          | Private variables/functions start with a `_`          |
| Functions     | PascalCase_camelCase  | `StructType_functionName` | All functions belonging to type denoted accordingly   |
| Definitions   | CAPS_LOCK             | `BASE_OFFSET`             | All defines in capitals include macros/xmacros        |

## Formatting Conventions

Logic statements( `for` `if` `else` `switch` `while`) should be on isolated lines. `if` statements should put the compared variable on the **right hand side** of equivalent statements, for example:

```c
if (true == compared_variable)
{
    // if logic
}
else
{
    // else logic
}

for (int i=0; i<=4; i++)
{
    // for logic (notice spacing between statement_1; statement_2)
}
```

## Coding Style

All functions created need to only have one return. Workarounds for breaking out of a function can be seen in the following example:

A **BAD EXAMPLE** like:

```c
HpsErr_t HPS_Timer_getInterruptFlag(PrivateTimerContext_t* private_timer_context_ptr, bool auto_clear) {
    HpsErr_t error_state = DriverContextValidate(private_timer_context_ptr);
    if (ERR_IS_ERROR(error_state)) return error_state; // AVOID RETURNING EARLY
    bool flag_set = private_timer_context_ptr->base[HPS_TIMER_INTERRUPT] & _BV(HPS_TIMER_INTERRUPT_FLAG);
    if (flag_set && auto_clear) {
        _HPS_Timer_clearInterruptFlag(private_timer_context_ptr);
    }
    return flag_set ? ERR_TRUE : ERR_FALSE;
}
```

can be corrected by doing:

```c
HpsErr_t PrivateTimerContext_checkOverflow(PrivateTimerContext_t* private_timer_context_ptr, bool auto_clear)
{
    HpsErr_t error_state = DriverContextValidate(private_timer_context_ptr);

    // ONLY RUNNING IF SUCCESS --> Avoided returning early but skipped code
    if(ERR_SUCCESS == error_state)
    {
        bool flag_set = (true == (*private_timer_context_ptr->private_timer.interrupt_ptr & BIT_MASK));
        if(true == flag_set)
        {
            error_state = ERR_TRUE;
        }
        else
        {
            error_state = ERR_FALSE;
        }

        if(true == auto_clear)
        {
            *private_timer_context_ptr->private_timer.interrupt_ptr = 0x1;
        }
    }
    
    return error_state;
}
```

## File Header Templates

The following outlines a template header that can be used. In this example, a module called `ExampleModule` in a file `ExampleModule.v` should look like:

```c
/* 
 * File Name
 * ------------------------------
 * Description: 
 * *small description of file*
 *
 * Author: Author Name
 *
 * Change Log:
 *
 * Date       | Changes
 * -----------+----------------------------------
 * DD.MM.YYYY | *revision changes*
 *
 */
```

## Include Guards

Include guards should express the folder name, followed by the file name.
For example a file in l2_drivers/ called button_manager.h will have a guard like:

```h
#ifndef L2_DRIVERS__BUTTON_MANAGER_H_
#define L2_DRIVERS__BUTTON_MANAGER_H_

#endif /*L2_DRIVERS__BUTTON_MANAGER_H_*/
```

where the structure is:

```h
// peep the double _ between the folder name and file name
#ifndef FOLDER_NAME__FILE_NAME_H_
#define FOLDER_NAME__FILE_NAME_H_

#endif /*FOLDER_LEVEL__FILE_NAME_H_*/

```

## File Pair Example

In the following, refer to comments in the code to see use of aforementioned coding style
A header file like this:

```h
/* 
 * Private Timer Driver
 * ------------------------------
 * Description: 
 * Driver for the Private Timer in the DE1-SoC
 * Computer
 *
 * Author: Islam Mohamed
 *
 * Change Log:
 *
 * Date       | Changes
 * -----------+----------------------------------
 * 31.03.2025 | Creation of driver
 *
 */

#ifndef DE1SOC_PRIVATE_TIMER_H_
#define DE1SOC_PRIVATE_TIMER_H_

#include <stdint.h>
#include <stdbool.h>
#include "Util/driver_timer.h"
#include "Util/error.h"

#define TIMER_BASE_LOAD_OFFSET      0x00/sizeof(uint32_t) // definitions in CAPS_LOCK

typedef union 
{
    uint32_t register_value;
    struct {
        uint8_t timer_enable    : 1;  // snake case variable
        /* rest of memory unused*/
    } parameters;
} PrivateTimerControl_t; // type being defined with PascaleCase_t

typedef struct
{
    volatile uint32_t* base_address_ptr; // pointer being defined as with _ptr
    volatile uint32_t* load_ptr; 
    PrivateTimerControl_t control;
    TimerMode timer_mode; // variable being named according to type
} PrivateTimer_t;

typedef struct
{
    DrvCtx_t header;
    volatile uint32_t* base_address;
    TimerCtx_t timer_context;
    PrivateTimer_t private_timer;
} PrivateTimerContext_t;

// public function belonging to PrivateTimerContext_t starts with PrivateTimerContext --> function name is initialise
HpsErr_t PrivateTimerContext_initialise(void* base_address, 
                                        PrivateTimerControl_t control_register, uint32_t load_value,
                                        PrivateTimerContext_t** ptr_private_timer_context_ptr);
```

with a complementary source file

```c
/* 
 * Private Timer Driver
 * ------------------------------
 * Description: 
 * Driver for the Private Timer in the DE1-SoC
 * Computer
 *
 * Author: Islam Mohamed
 *
 * Change Log:
 *
 * Date       | Changes
 * -----------+----------------------------------
 * 31.03.2025 | Creation of driver
 *
 */

#include "de1soc_private_timer.h"
#include "Util/bit_helpers.h"
 
// private function starting with _ --> of type PrivateTimer_t
void _PrivateTimer_initialise(PrivateTimer_t* private_timer_ptr, volatile uint32_t* base_address)
{
    private_timer_ptr->base_address_ptr = base_address;
    private_timer_ptr->load_ptr         = base_address + TIMER_BASE_LOAD_OFFSET;
}

// public function
HpsErr_t PrivateTimerContext_initialise(void* base_address, 
                                        PrivateTimerControl_t control_register, uint32_t load_value,
                                        PrivateTimerContext_t** ptr_private_timer_context_ptr)
{
    bool success = true;
    HpsErr_t error_state = ERR_SUCCESS;

    if(NULL == base_address && true == success)
    {
        error_state = ERR_NULLPTR;
        success = false;
    }
     
    if(false == pointerIsAligned(base_address, sizeof(unsigned int))
        && true == success)
    {
        error_state = ERR_ALIGNMENT;
        success = false;
    }
    
    if(true == success)
    {
        error_state = DriverContextAllocateWithCleanup(ptr_private_timer_context_ptr, &_PrivateTimerContext_cleanup);
        success = (false == ERR_IS_ERROR(error_state));
    }

    if(true == success)
    {
        // pointer being defined with _ptr
        PrivateTimerContext_t* private_timer_context_ptr = *ptr_private_timer_context_ptr;
        private_timer_context_ptr->base_address = (volatile uint32_t*)base_address;
        private_timer_context_ptr->timer_context.ctx = private_timer_context_ptr;

        // function pointer should be called enable_funcptr but given in another file
        private_timer_context_ptr->timer_context.enable         = (TimerEnableFunc_t)&PrivateTimerContext_enable;
        
        _PrivateTimer_initialise(&private_timer_context_ptr->private_timer, private_timer_context_ptr->base_address);
        
        DriverContextSetInit(private_timer_context_ptr); // unchanged because setup in another file
    }

    return error_state; // use of single return
}
```
