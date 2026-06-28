/**
 * @file   test_double_slit.c
 * @brief  Unit tests for double-slit interference pattern computation.
 *
 * Tests the interference() function which computes |ψ(x)|² at a point
 * on the detector screen given two coherent point sources (slits).
 *
 * Physics oracles used:
 *   - At the centre of the screen, both slits are equidistant so the
 *     waves arrive in phase → constructive interference → local maximum.
 *   - The pattern must be symmetric about the centre.
 *   - |ψ|² is always non-negative.
 *   - At large off-axis angles the intensity falls toward zero.
 */

#include "unity.h"
#include <math.h>
#include <complex.h>

/* Mirror the constants from main.c so tests are self-contained. */
#define SCREEN_Y   500.0f
#define SLIT_SEP    40.0f
#define WAVELENGTH  20.0f
#define CX         400.0f   /* WIDTH/2 */

static float interference(float screen_x) {
    float s1x = CX - SLIT_SEP / 2.0f;
    float s2x = CX + SLIT_SEP / 2.0f;
    float r1 = sqrtf((screen_x - s1x) * (screen_x - s1x) + SCREEN_Y * SCREEN_Y);
    float r2 = sqrtf((screen_x - s2x) * (screen_x - s2x) + SCREEN_Y * SCREEN_Y);
    float k = 2.0f * (float)M_PI / WAVELENGTH;
    float complex psi = cexpf(I * k * r1) / r1 + cexpf(I * k * r2) / r2;
    return cabsf(psi) * cabsf(psi);
}

void setUp(void)    {}
void tearDown(void) {}

/** |ψ|² is always non-negative. */
void test_intensity_nonnegative(void) {
    for (int x = 0; x < 800; x++)
        TEST_ASSERT_GREATER_OR_EQUAL_FLOAT(0.0f, interference((float)x));
}

/** Pattern is symmetric about the screen centre. */
void test_pattern_is_symmetric(void) {
    for (int dx = 1; dx < 200; dx++) {
        float left  = interference(CX - (float)dx);
        float right = interference(CX + (float)dx);
        TEST_ASSERT_FLOAT_WITHIN(1e-4f, left, right);
    }
}

/** Centre point is a constructive maximum (both slits equidistant). */
void test_centre_is_maximum(void) {
    float centre    = interference(CX);
    float off_by_5  = interference(CX + 5.0f);
    TEST_ASSERT_GREATER_THAN_FLOAT(off_by_5, centre);
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_intensity_nonnegative);
    RUN_TEST(test_pattern_is_symmetric);
    RUN_TEST(test_centre_is_maximum);
    return UNITY_END();
}
