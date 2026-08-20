#include "unity.h"
#include "test_helpers.h"

// Test cases for Pascal's triangle binomial coefficient function

// ============= Basic Cases =============

TEST_CASE(0, 0, 1)
TEST_CASE(1, 0, 1)
TEST_CASE(1, 1, 1)
TEST_CASE(2, 0, 1)
TEST_CASE(2, 1, 2)
TEST_CASE(2, 2, 1)
TEST_CASE(3, 0, 1)
TEST_CASE(3, 1, 3)
TEST_CASE(3, 2, 3)
TEST_CASE(3, 3, 1)
TEST_CASE(4, 0, 1)
TEST_CASE(4, 1, 4)
TEST_CASE(4, 2, 6)
TEST_CASE(4, 3, 4)
TEST_CASE(4, 4, 1)
TEST_CASE(5, 0, 1)
TEST_CASE(5, 1, 5)
TEST_CASE(5, 2, 10)
TEST_CASE(5, 3, 10)
TEST_CASE(5, 4, 5)
TEST_CASE(5, 5, 1)
void test_pascal_triangle_basic(long n, long k, long expected) {
    long result = pascal_triangle_calc(n, k);
    TEST_ASSERT_EQUAL(expected, result);
}

// ============= Symmetry Test =============

void test_pascal_symmetry(void) {
    // C(n, k) = C(n, n-k)
    for (int n = 0; n <= 10; n++) {
        for (int k = 0; k <= n / 2; k++) {
            long c_nk = pascal_triangle_calc(n, k);
            long c_nnk = pascal_triangle_calc(n, n - k);
            char message[100];
            snprintf(message, sizeof(message), "C(%d,%d) != C(%d,%d)", n, k, n, n - k);
            TEST_ASSERT_EQUAL_MESSAGE(message, c_nnk, c_nk);
        }
    }
}

// ============= Row Sum Test =============

void test_pascal_row_sum(void) {
    // Sum of row n should be 2^n
    for (int n = 0; n <= 10; n++) {
        long sum = 0;
        for (int k = 0; k <= n; k++) {
            sum += pascal_triangle_calc(n, k);
        }
        long expected = 1L << n; // 2^n
        char message[100];
        snprintf(message, sizeof(message), "Row %d sum should be %ld, got %ld", n, expected, sum);
        TEST_ASSERT_EQUAL_MESSAGE(message, expected, sum);
    }
}

// ============= Edge Cases =============

void test_pascal_zero_n(void) {
    // C(0, 0) = 1
    TEST_ASSERT_EQUAL(1, pascal_triangle_calc(0, 0));
}

void test_pascal_invalid_k_greater_than_n(void) {
    // Should return 0 when k > n
    TEST_ASSERT_EQUAL(0, pascal_triangle_calc(5, 6));
    TEST_ASSERT_EQUAL(0, pascal_triangle_calc(10, 15));
}

void test_pascal_negative_parameters(void) {
    // Should return 0 for negative parameters
    TEST_ASSERT_EQUAL(0, pascal_triangle_calc(-1, 0));
    TEST_ASSERT_EQUAL(0, pascal_triangle_calc(5, -1));
    TEST_ASSERT_EQUAL(0, pascal_triangle_calc(-1, -1));
}

// ============= Large Values =============

TEST_CASE(10, 5, 252)
TEST_CASE(12, 6, 924)
TEST_CASE(15, 5, 3003)
TEST_CASE(20, 10, 184756)
void test_pascal_large_values(long n, long k, long expected) {
    long result = pascal_triangle_calc(n, k);
    TEST_ASSERT_EQUAL(expected, result);
}

// ============= Test Matrix for Multiple Values =============

// Test that C(n, 0) = 1 for any n
TEST_MATRIX([0, 1, 2, 3, 4, 5, 10, 15, 20])
void test_pascal_first_column(long n) {
    TEST_ASSERT_EQUAL(1, pascal_triangle_calc(n, 0));
}

// Test that C(n, n) = 1 for any n
TEST_MATRIX([0, 1, 2, 3, 4, 5, 10, 15, 20])
void test_pascal_last_column(long n) {
    TEST_ASSERT_EQUAL(1, pascal_triangle_calc(n, n));
}

// Test that C(n, 1) = n for any n >= 1
TEST_MATRIX([1, 2, 3, 4, 5, 10, 15, 20])
void test_pascal_second_column(long n) {
    TEST_ASSERT_EQUAL(n, pascal_triangle_calc(n, 1));
}

// Test that C(n, 2) = n*(n-1)/2 for any n >= 2
TEST_MATRIX([2, 3, 4, 5, 10])
void test_pascal_third_column(long n) {
    long expected = n * (n - 1) / 2;
    TEST_ASSERT_EQUAL(expected, pascal_triangle_calc(n, 2));
}
