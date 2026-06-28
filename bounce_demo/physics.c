/**
 * @file   physics.c
 * @brief  Ball physics implementation — no SDL2 dependency.
 *
 * Isolated here so tests can link against the physics without pulling
 * in SDL2 or main().
 */

#include "physics.h"

/**
 * @brief  Update ball position and reflect off window walls.
 * @param x   Ball centre x (pixels), modified in place.
 * @param y   Ball centre y (pixels), modified in place.
 * @param vx  Horizontal velocity (pixels/frame), modified in place.
 * @param vy  Vertical velocity (pixels/frame), modified in place.
 * @param r   Ball radius in pixels.
 * @param w   Window width in pixels.
 * @param h   Window height in pixels.
 */
void update_ball(float *x, float *y, float *vx, float *vy, int r, int w, int h) {
    *x += *vx;
    *y += *vy;
    if (*x - r < 0 || *x + r > w) *vx = -*vx;
    if (*y - r < 0 || *y + r > h) *vy = -*vy;
}
