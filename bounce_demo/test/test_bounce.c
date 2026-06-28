/**
 * @file   test_bounce.c
 * @brief  Unit tests for bounce_demo physics logic.
 *
 * SDL2 rendering is not tested here — it is visual and cannot be
 * meaningfully asserted in a unit test. Instead, we isolate and test
 * update_ball(), which contains all the physics logic, by declaring
 * a matching prototype and linking against the same logic.
 *
 * Tests cover:
 * - Normal movement (no wall contact).
 * - Left wall reflection.
 * - Right wall reflection.
 * - Top wall reflection.
 * - Bottom wall reflection.
 * - Corner reflection (both axes flip simultaneously).
 */

#include "unity.h"
#include <math.h>

#include "../physics.h"

void setUp(void)    {}
void tearDown(void) {}

/** Ball moves by (vx, vy) each frame when no wall is hit. */
void test_normal_movement(void) {
    float x = 100, y = 100, vx = 4, vy = 3;
    update_ball(&x, &y, &vx, &vy, 10, 800, 600);
    TEST_ASSERT_FLOAT_WITHIN(0.01f, 104.0f, x);
    TEST_ASSERT_FLOAT_WITHIN(0.01f, 103.0f, y);
    TEST_ASSERT_FLOAT_WITHIN(0.01f,   4.0f, vx);
    TEST_ASSERT_FLOAT_WITHIN(0.01f,   3.0f, vy);
}

/** vx negates when ball centre - radius reaches left edge (x=0). */
void test_left_wall_reflection(void) {
    float x = 10, y = 100, vx = -5, vy = 3;
    /* After update: x = 5, edge = 5-10 = -5 < 0, so vx flips. */
    update_ball(&x, &y, &vx, &vy, 10, 800, 600);
    TEST_ASSERT_FLOAT_WITHIN(0.01f, 5.0f, x);
    TEST_ASSERT_FLOAT_WITHIN(0.01f, 5.0f, vx);  /* was -5, now +5 */
}

/** vx negates when ball centre + radius exceeds window width. */
void test_right_wall_reflection(void) {
    float x = 794, y = 100, vx = 5, vy = 3;
    /* After update: x = 799, edge = 799+10 = 809 > 800, so vx flips. */
    update_ball(&x, &y, &vx, &vy, 10, 800, 600);
    TEST_ASSERT_FLOAT_WITHIN(0.01f, 799.0f, x);
    TEST_ASSERT_FLOAT_WITHIN(0.01f,  -5.0f, vx);
}

/** vy negates when ball centre - radius reaches top edge (y=0). */
void test_top_wall_reflection(void) {
    float x = 100, y = 8, vx = 4, vy = -5;
    update_ball(&x, &y, &vx, &vy, 10, 800, 600);
    TEST_ASSERT_FLOAT_WITHIN(0.01f, 3.0f, y);
    TEST_ASSERT_FLOAT_WITHIN(0.01f, 5.0f, vy);  /* was -5, now +5 */
}

/** vy negates when ball centre + radius exceeds window height. */
void test_bottom_wall_reflection(void) {
    float x = 100, y = 594, vx = 4, vy = 5;
    update_ball(&x, &y, &vx, &vy, 10, 800, 600);
    TEST_ASSERT_FLOAT_WITHIN(0.01f, 599.0f, y);
    TEST_ASSERT_FLOAT_WITHIN(0.01f,  -5.0f, vy);
}

/** Both vx and vy negate simultaneously when hitting a corner. */
void test_corner_reflection(void) {
    float x = 794, y = 594, vx = 5, vy = 5;
    update_ball(&x, &y, &vx, &vy, 10, 800, 600);
    TEST_ASSERT_FLOAT_WITHIN(0.01f, -5.0f, vx);
    TEST_ASSERT_FLOAT_WITHIN(0.01f, -5.0f, vy);
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_normal_movement);
    RUN_TEST(test_left_wall_reflection);
    RUN_TEST(test_right_wall_reflection);
    RUN_TEST(test_top_wall_reflection);
    RUN_TEST(test_bottom_wall_reflection);
    RUN_TEST(test_corner_reflection);
    return UNITY_END();
}
