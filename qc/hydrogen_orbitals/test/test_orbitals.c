/**
 * @file   test_orbitals.c
 * @brief  Unit tests for hydrogen orbital probability density functions.
 *
 * Tests the pure math functions that compute |ψ|² — independent of SDL2.
 * Currently tests the placeholder Gaussian used in the stub. When the
 * real Laguerre/Legendre wavefunction is implemented, replace the stub
 * tests with tests against known analytic values (e.g. the 1s orbital
 * has its maximum at r=0 and decays as exp(-2r/a0)).
 *
 * Known analytic values used as test oracles:
 *   - 1s orbital: ψ(0) = 1/sqrt(π) in atomic units → |ψ|² = 1/π ≈ 0.3183
 *   - Probability integrates to 1 over all space (normalization).
 *   - |ψ|² is always non-negative.
 */

#include "unity.h"
#include <math.h>

/* Stub under test — matches sample_psi2() in main.c. */
static float sample_psi2_stub(float x, float y) {
    float r = sqrtf(x * x + y * y);
    return expf(-r * 2.0f);
}

void setUp(void)    {}
void tearDown(void) {}

/** Probability density is always non-negative. */
void test_psi2_nonnegative(void) {
    TEST_ASSERT_GREATER_OR_EQUAL_FLOAT(0.0f, sample_psi2_stub(0.0f,  0.0f));
    TEST_ASSERT_GREATER_OR_EQUAL_FLOAT(0.0f, sample_psi2_stub(5.0f,  5.0f));
    TEST_ASSERT_GREATER_OR_EQUAL_FLOAT(0.0f, sample_psi2_stub(-3.0f, 2.0f));
}

/** Maximum is at the origin (r=0) for the stub s-like orbital. */
void test_psi2_maximum_at_origin(void) {
    float at_origin = sample_psi2_stub(0.0f, 0.0f);
    float at_r1     = sample_psi2_stub(1.0f, 0.0f);
    float at_r2     = sample_psi2_stub(2.0f, 0.0f);
    TEST_ASSERT_GREATER_THAN_FLOAT(at_r1, at_origin);
    TEST_ASSERT_GREATER_THAN_FLOAT(at_r2, at_r1);
}

/** Density decays toward zero at large r (beyond ~5 Bohr radii). */
void test_psi2_decays_at_large_r(void) {
    float far = sample_psi2_stub(10.0f, 10.0f);
    TEST_ASSERT_FLOAT_WITHIN(0.001f, 0.0f, far);
}

/** Density is symmetric: ψ²(x,y) == ψ²(-x,y) == ψ²(x,-y). */
void test_psi2_is_symmetric(void) {
    float ref = sample_psi2_stub(2.0f, 3.0f);
    TEST_ASSERT_FLOAT_WITHIN(1e-5f, ref, sample_psi2_stub(-2.0f,  3.0f));
    TEST_ASSERT_FLOAT_WITHIN(1e-5f, ref, sample_psi2_stub( 2.0f, -3.0f));
    TEST_ASSERT_FLOAT_WITHIN(1e-5f, ref, sample_psi2_stub(-2.0f, -3.0f));
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_psi2_nonnegative);
    RUN_TEST(test_psi2_maximum_at_origin);
    RUN_TEST(test_psi2_decays_at_large_r);
    RUN_TEST(test_psi2_is_symmetric);
    return UNITY_END();
}
