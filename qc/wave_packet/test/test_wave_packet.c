/**
 * @file   test_wave_packet.c
 * @brief  Unit tests for wave packet initialisation and potential setup.
 *
 * Tests pure numeric functions — no SDL2, no FFT.
 *
 * Physics oracles:
 *   - A normalised probability distribution sums to 1.
 *   - The Gaussian packet peaks near x0 (the initial position).
 *   - The potential is zero everywhere except inside the barrier.
 *   - |ψ|² is always non-negative.
 */

#include "unity.h"
#include <math.h>

#define N 1024

static float grid_psi2[N];
static float grid_V[N];

static void init_wave_packet(void) {
    float x0   = N * 0.25f;
    float sig  = N * 0.04f;
    float norm = 0.0f;
    for (int i = 0; i < N; i++) {
        float x = (float)i;
        float env = expf(-(x - x0) * (x - x0) / (2.0f * sig * sig));
        grid_psi2[i] = env * env;
        norm += grid_psi2[i];
    }
    for (int i = 0; i < N; i++) grid_psi2[i] /= norm;
}

static void init_potential(void) {
    int barrier_start = (int)(N * 0.55f);
    int barrier_end   = (int)(N * 0.60f);
    for (int i = 0; i < N; i++)
        grid_V[i] = (i >= barrier_start && i < barrier_end) ? 1.0f : 0.0f;
}

void setUp(void)    { init_wave_packet(); init_potential(); }
void tearDown(void) {}

/** Probability density integrates to 1 (normalisation condition). */
void test_normalisation(void) {
    float total = 0.0f;
    for (int i = 0; i < N; i++) total += grid_psi2[i];
    TEST_ASSERT_FLOAT_WITHIN(1e-4f, 1.0f, total);
}

/** |ψ|² is non-negative at every grid point. */
void test_psi2_nonnegative(void) {
    for (int i = 0; i < N; i++)
        TEST_ASSERT_GREATER_OR_EQUAL_FLOAT(0.0f, grid_psi2[i]);
}

/** Packet is centred near x0 = N*0.25. */
void test_peak_near_x0(void) {
    int peak_idx = 0;
    for (int i = 1; i < N; i++)
        if (grid_psi2[i] > grid_psi2[peak_idx]) peak_idx = i;
    int x0 = (int)(N * 0.25f);
    /* Allow ±5 grid points for floating-point rounding. */
    TEST_ASSERT_INT_WITHIN(5, x0, peak_idx);
}

/** Potential is zero outside the barrier region. */
void test_potential_zero_outside_barrier(void) {
    TEST_ASSERT_FLOAT_WITHIN(1e-6f, 0.0f, grid_V[0]);
    TEST_ASSERT_FLOAT_WITHIN(1e-6f, 0.0f, grid_V[N / 4]);
    TEST_ASSERT_FLOAT_WITHIN(1e-6f, 0.0f, grid_V[N - 1]);
}

/** Potential is V0=1 inside the barrier region. */
void test_potential_nonzero_inside_barrier(void) {
    int mid_barrier = (int)(N * 0.575f);
    TEST_ASSERT_FLOAT_WITHIN(1e-6f, 1.0f, grid_V[mid_barrier]);
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_normalisation);
    RUN_TEST(test_psi2_nonnegative);
    RUN_TEST(test_peak_near_x0);
    RUN_TEST(test_potential_zero_outside_barrier);
    RUN_TEST(test_potential_nonzero_inside_barrier);
    return UNITY_END();
}
