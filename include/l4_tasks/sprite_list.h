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

#define OPTION_TEXT_Y_OFFSET    35
#define OPTION_TEXT_Y_START     100

#define OPTION_MODE_TEXT_X_START 50
#define OPTION_TEXT_X_OFFSET    70

#define SONG_BAR_LENGTH         200
#define VOLUME_BAR_WIDTH        166


#define AUDIO_MODE_WORD_HEIGHT  13
#define STEREO_WORD_WIDTH       55
#define MONO_WORD_WIDTH         49


#define AUDIO_MODE_SELECTOR_WIDTH   63
#define AUDIO_MODE_SELECTOR_HEIGHT  32

#define AUDIO_MODE_WORD_X_CENTRE   88
#define AUDIO_MODE_WORD_Y_CENTRE   181
#define AUDIO_MODE_WORD_X_OFFSET   65

#define STEREO_WORD_X_POS       AUDIO_MODE_WORD_X_CENTRE-STEREO_WORD_WIDTH/2
#define STEREO_WORD_Y_POS       AUDIO_MODE_WORD_Y_CENTRE-AUDIO_MODE_WORD_HEIGHT/2

#define MONO_WORD_X_POS       AUDIO_MODE_WORD_X_CENTRE+AUDIO_MODE_WORD_X_OFFSET-STEREO_WORD_WIDTH/2
#define MONO_WORD_Y_POS       AUDIO_MODE_WORD_Y_CENTRE-AUDIO_MODE_WORD_HEIGHT/2

#define STANDARD_X_OFFSET   20

#define COVER_X_OFFSET      56
#define COVER_Y_OFFSET      45
#define COVER_HEIGHT      160
#define COVER_WIDTH      130




// image_name, x_pos, y_pos, width, height
#define SPRITE_TYPES(X) \
    X(SELECTOR_SPRITE,          STANDARD_X_OFFSET,                     OPTION_TEXT_Y_START-3,           200, 40) \
    X(MARIO_COVER_SPRITE,       COVER_X_OFFSET,                        COVER_Y_OFFSET,                           COVER_WIDTH, COVER_HEIGHT) \
    X(DOLBY_COVER_SPRITE,       COVER_X_OFFSET,                        COVER_Y_OFFSET,                           COVER_WIDTH, COVER_HEIGHT) \
    X(PINKFLOYD_COVER_SPRITE,   COVER_X_OFFSET,                        COVER_Y_OFFSET,                           COVER_WIDTH, COVER_HEIGHT) \
    X(STATIONARY_SONG_BAR,      STANDARD_X_OFFSET,                          320-40-50,                  200, 5) \
    X(MOVING_SONG_BAR,          STANDARD_X_OFFSET,                          320-40-50,                  200, 5) \
    X(BALL_SONG_BAR,            STANDARD_X_OFFSET,                          320-40-53,                  10, 10) \
    X(VOLUME_WORD,              STANDARD_X_OFFSET,                         OPTION_TEXT_Y_START,                        116, 26) \
    X(MODE_AUDIO,               STANDARD_X_OFFSET,                         OPTION_TEXT_Y_START+OPTION_TEXT_Y_OFFSET,   200, 26) \
    X(MODE_SELECTOR,            OPTION_MODE_TEXT_X_START-2,               174,                          130, 40) \
    X(STEREO_MONO,              OPTION_MODE_TEXT_X_START,                 174,                          130, 40) \
    X(VOLUME_SYMBOL_SPRITE,     80,                                       101,                          80, 64) \
    X(VOLUME_BAR_SPRITE,        STANDARD_X_OFFSET,                                       188,                          200, 40) \
    X(VOLUME_MOVING_BAR,        37,                                       188,             VOLUME_BAR_WIDTH, 40) \
    X(SEMIBALL_VOLUME,          STANDARD_X_OFFSET,                                       188,                          200, 40) \
    X(VOLUME_TITLE_SPRITE,      50,                                       25,                           137, 40) \
    X(MODIFY_TITLE_SPRITE,      10,                                        10,                          180, 40) \
    X(BACK_ARROW_SPRITE,        10,                                       270,                           40, 40) \
    X(SONG_LIST_TITLE_SPRITE,   10,                                       10,                           206, 42) \
    X(PLAY_SONG_SPRITE,         95,                                   320-70,                            50, 50) \
    X(PAUSE_SONG_SPRITE,        95,                                      320-70,                   50, 50) \
    X(FORWARD_10_S_SPRITE,      240-20-50,                            320-40-25,                   50, 40) \
    X(BACK_10_S_SPRITE,         STANDARD_X_OFFSET,                                320-40-25,                   50, 40) \
    X(MARIO_SONG,               STANDARD_X_OFFSET*2,                      OPTION_TEXT_Y_START+6,                  133, 22) \
    X(DOLBY_ATMOS,              STANDARD_X_OFFSET*2,    OPTION_TEXT_Y_START+OPTION_TEXT_Y_OFFSET+7,                  174, 22) \
    X(PINK_FLOYD,               STANDARD_X_OFFSET*2,    OPTION_TEXT_Y_START+2*OPTION_TEXT_Y_OFFSET+5,                121, 22) \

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
