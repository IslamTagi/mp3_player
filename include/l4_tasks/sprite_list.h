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
#define SCREEN_WIDTH    240
#define SCREEN_HEIGHT   320

#define SONG_BAR_X          20
#define SONG_BAR_Y          230
#define SONG_BAR_BALL_Y     SONG_BAR_Y-3
#define SONG_BAR_BALL_HEIGHT     10
#define SONG_BAR_WIDTH      200

#define OPTION_TEXT_Y_OFFSET    35
#define OPTION_TEXT_Y_START     100

#define OPTION_MODE_TEXT_X_START    50
#define OPTION_MODE_TEXT_Y_START    174
#define OPTION_TEXT_X_OFFSET        70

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

#define COVER_X_OFFSET   56
#define COVER_Y_OFFSET   45
#define COVER_HEIGHT     160
#define COVER_WIDTH      130

#define SONG_BAR_Y_OFFSET     90
#define SONG_BALL_Y_OFFSET    3

#define SELECTOR_WIDTH   200
#define SELECTOR_HEIGHT  40

#define PLAY_PAUSE_X_OFFSET  95

#define TITLES_X_OFFSET  10

#define TEN_S_WIDTH  50
#define TEN_S_HEIGHT 40

#define VOLUME_ 40

// image_name, x_pos, y_pos, width, height
#define SPRITE_TYPES(X) \
    X(SELECTOR_SPRITE,          STANDARD_X_OFFSET,                             OPTION_TEXT_Y_START-3,                          SELECTOR_WIDTH, SELECTOR_HEIGHT) \
    X(MARIO_COVER_SPRITE,       COVER_X_OFFSET,                                COVER_Y_OFFSET,                                 COVER_WIDTH, COVER_HEIGHT) \
    X(DOLBY_COVER_SPRITE,       COVER_X_OFFSET,                                COVER_Y_OFFSET,                                 COVER_WIDTH, COVER_HEIGHT) \
    X(PINKFLOYD_COVER_SPRITE,   COVER_X_OFFSET,                                COVER_Y_OFFSET,                                 COVER_WIDTH, COVER_HEIGHT) \
    X(STATIONARY_SONG_BAR,      STANDARD_X_OFFSET,                             SONG_BAR_Y,                                     SONG_BAR_WIDTH, 5) \
    X(MOVING_SONG_BAR,          SONG_BAR_X,                                    SONG_BAR_Y,                                     SONG_BAR_WIDTH, 5) \
    X(BALL_SONG_BAR,            STANDARD_X_OFFSET,                             SONG_BAR_BALL_Y,                                10, SONG_BAR_BALL_HEIGHT) \
    X(VOLUME_WORD,              STANDARD_X_OFFSET,                             OPTION_TEXT_Y_START,                            116, 26) \
    X(MODE_AUDIO,               STANDARD_X_OFFSET,                             OPTION_TEXT_Y_START+OPTION_TEXT_Y_OFFSET,       200, 26) \
    X(MODE_SELECTOR,            OPTION_MODE_TEXT_X_START-2,                    OPTION_MODE_TEXT_Y_START,                       130, 40) \
    X(STEREO_MONO,              OPTION_MODE_TEXT_X_START,                      OPTION_MODE_TEXT_Y_START,                       130, 40) \
    X(VOLUME_SYMBOL_SPRITE,     80,                                            101,                                            80, 64) \
    X(VOLUME_BAR_SPRITE,        STANDARD_X_OFFSET,                             188,                                            200, 40) \
    X(VOLUME_MOVING_BAR,        37,                                            188,                                            VOLUME_BAR_WIDTH, 40) \
    X(SEMIBALL_VOLUME,          STANDARD_X_OFFSET,                             188,                                            200, 40) \
    X(VOLUME_TITLE_SPRITE,      50,                                            25,                                             137, 40) \
    X(MODIFY_TITLE_SPRITE,      TITLES_X_OFFSET,                               10,                                             180, 40) \
    X(BACK_ARROW_SPRITE,        10,                                            270,                                            40, 40) \
    X(SONG_LIST_TITLE_SPRITE,   TITLES_X_OFFSET,                               10,                                             206, 42) \
    X(PLAY_SONG_SPRITE,         PLAY_PAUSE_X_OFFSET,                           SCREEN_HEIGHT-70,                               50, 50) \
    X(PAUSE_SONG_SPRITE,        PLAY_PAUSE_X_OFFSET,                           SCREEN_HEIGHT-70,                               50, 50) \
    X(FORWARD_10_S_SPRITE,      SCREEN_WIDTH-STANDARD_X_OFFSET-TEN_S_WIDTH,    SCREEN_HEIGHT-TEN_S_HEIGHT-25,                  TEN_S_WIDTH, TEN_S_HEIGHT) \
    X(BACK_10_S_SPRITE,         STANDARD_X_OFFSET,                             SCREEN_HEIGHT-TEN_S_HEIGHT-25,                  50, 40) \
    X(MARIO_SONG,               STANDARD_X_OFFSET*2,                           OPTION_TEXT_Y_START+6,                          133, 22) \
    X(DOLBY_ATMOS,              STANDARD_X_OFFSET*2,                           OPTION_TEXT_Y_START+OPTION_TEXT_Y_OFFSET+7,     174, 22) \
    X(PINK_FLOYD,               STANDARD_X_OFFSET*2,                           OPTION_TEXT_Y_START+2*OPTION_TEXT_Y_OFFSET+5,   121, 22) \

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
