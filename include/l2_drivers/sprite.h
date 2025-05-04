/* 
 * Sprite Manager
 * ------------------------------
 * Description: 
 * Header file with the necessary functions to perform image layering
 *
 * Authors: Sergio Lopez Rubio, Islam Mohamed
 *
 * Change Log:
 *
 * Date       | Changes
 * -----------+----------------------------------------
 * 01.05.2025 | Abstracted layering information into task
 * 13.04.2025 | Adjusted function names to follow wiki
 *
 */

#ifndef L2_DRIVERS__SPRITE_H_
#define L2_DRIVERS__SPRITE_H_

typedef struct
{
    const uint16_t* pixel_ptr;
    uint32_t x_pos;
    uint32_t y_pos;
    uint32_t width;
    uint32_t height;
} Sprite_t;

#endif /*L2_DRIVERS__SPRITE_H_*/
 
