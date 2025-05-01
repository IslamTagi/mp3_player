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

#ifndef L4_TASKS__SPRITE_LIST_H_
#define L4_TASKS__SPRITE_LIST_H_

#include "Util/bit_helpers.h"


#define SPRITE_TYPES(X) \
    X(karim, 0, 0, 277, 240) \
    X(mono, 0, 320-250, 185, 250) \
    X(trio, 0, 0, 135, 240) \
    X(islamAndMe, 0, 0, 143, 320) \

#define GENERATE_SPRITE_ENUM(PascalName, x_pos, y_pos, width, height) SPRITE_TYPES_##PascalName,

typedef enum
{
    SPRITE_TYPES(GENERATE_SPRITE_ENUM)
    SPRITE_TYPES_COUNT
} SpriteTypes_t;

typedef struct
{
    const uint16_t* pixel_ptr;
    uint32_t x_pos;
    uint32_t y_pos;
    uint32_t width;
    uint32_t height;
} Sprite_t;

typedef struct
{
    Sprite_t* sprite_ptr;
    size_t sprite_count;
} SpriteList_t;

extern SpriteList_t sprite_list;

#endif /*L5_APPLICATION__TASK_LIST_H_*/
