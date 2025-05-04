/* 
 * Sprite List
 * ------------------------------
 * Description: 
 * Description of all available sprites
 *
 * Author: Islam Mohamed
 *
 * Change Log:
 *
 * Date       | Changes
 * -----------+----------------------------------
 * 01.05.2025 | Creation of sprite list
 *
*/

#include "resources/images.h"
#include "l4_tasks/sprite_list.h"

#define DEFINE_SPRITE(PascalName, x_position, y_position, sprite_width, sprite_height) \
{ \
    .pixel_ptr  = PascalName, \
    .x_pos      = x_position, \
    .y_pos      = y_position, \
    .width      = sprite_width, \
    .height     = sprite_height, \
},

Sprite_t _sprite_array[] =
{
    SPRITE_TYPES(DEFINE_SPRITE)
};

/*
assertion to ensure _task_array size == TASK_TYPES_COUNT
initialising _task_array with the given size breaks this assertion and so
it is initialised a variable length array
*/ 
_Static_assert(
    SPRITE_TYPES_COUNT == (sizeof(_sprite_array) / sizeof(_sprite_array[0])),
    "SPRITE_TYPES_COUNT does not match _task_array size"
);

SpriteList_t sprite_list =
{
    .sprite_ptr = (Sprite_t*)_sprite_array,
    .sprite_count = SPRITE_TYPES_COUNT
};
