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
#include "l2_drivers/sprite.h"

// Dimensions for the LCD screen
#define SCREEN_WIDTH 240
#define SCREEN_HEIGHT 320

// image_name, x_pos, y_pos, width, height
#define SPRITE_TYPES(X) \
    X(IDLE_BACKGROUND,          0,                   0,                  240, 320) \
    X(MARIO_COVER_SPRITE,       56,                  45,                 130, 160) \
    X(SONG_BAR_SPRITE_2,        20,                  SCREEN_HEIGHT-40-50, 200, 15) \
    X(MODIFY_BACKGROUND,        0,                   0,                  240, 320) \
    X(LIST_BACKGROUND,          0,                   0,                  240, 320) \
    X(MODE_BACKGROUND,          0,                   0,                  240, 320) \
    X(VOLUME_BACKGROUND,        0,                   0,                  240, 320) \
    X(MODES_SPRITE,             44,                  72,                  106, 60) \
    X(MODIFY_SPRITE,            44,                  72,                  116, 60) \
    X(SONG_LIST_SPRTE,          44,                  72,                  140, 92) \
    X(SELECTOR_SPRITE,          44,                  72,                  140, 92) \

/* 
    X(TEN_S_BACK_SPRITE,        20,                  SCREEN_HEIGHT-40-20,  50, 40) \
    X(TEN_S_FORWARD_SPRITE,     SCREEN_WIDTH-50-20,  SCREEN_HEIGHT-40-20,  50, 40) \
    X(PLAY_SONG_SPRITE,         SCREEN_WIDTH/2-20-5, SCREEN_HEIGHT-45-20,  50, 50) \
    X(SONG_BAR_SPRITE_2,        20,                  SCREEN_HEIGHT-40-50, 200, 15) \
    X(SUPER_MARIO_SONG_SPRITE,  45,                  45,                 150, 150) \
    X(SONG_BAR_SPRITE,          20,                  SCREEN_HEIGHT-40-40, 200, 10) \
    X(karim, 0, 0, 277, 240) \
    X(mono, 0, 320-185, 250, 185) \
    X(trio, 0, 0, 135, 240) \
    X(islamAndMe, 0, 0, 143, 320) \
*/

#define GENERATE_SPRITE_ENUM(PascalName, x_pos, y_pos, width, height) SPRITE_TYPES_##PascalName,

typedef enum
{
    SPRITE_TYPES(GENERATE_SPRITE_ENUM)
    SPRITE_TYPES_COUNT
} SpriteTypes_t;

typedef struct
{
    Sprite_t* sprite_ptr;
    size_t sprite_count;
} SpriteList_t;

extern SpriteList_t sprite_list;

#endif /*L5_APPLICATION__TASK_LIST_H_*/
