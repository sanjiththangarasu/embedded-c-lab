
#include "math_utils.h"
#include "unity.h"

/* Runs before each test */
void setUp(void)
{
}

/* Runs after each test */
void tearDown(void)
{
}

/* Addition tests */
void test_add_positive_numbers(void)
{
    TEST_ASSERT_EQUAL_INT(30, add(10, 20));
}

void test_add_negative_numbers(void)
{
    TEST_ASSERT_EQUAL_INT(-10, add(-5, -5));
}

void test_add_zero(void)
{
    TEST_ASSERT_EQUAL_INT(10, add(10, 0));
}

void test_add_positive_and_negative_numbers(void)
{
    TEST_ASSERT_EQUAL_INT(2, add(5, -3));
}

void test_add_two_zeros(void)
{
    TEST_ASSERT_EQUAL_INT(0, add(0, 0));
}

/* Subtraction tests */
void test_subtract_positive_numbers(void)
{
    TEST_ASSERT_EQUAL_INT(10, subtract(20, 10));
}

void test_subtract_negative_result(void)
{
    TEST_ASSERT_EQUAL_INT(-10, subtract(10, 20));
}

void test_subtract_equal_numbers(void)
{
    TEST_ASSERT_EQUAL_INT(0, subtract(15, 15));
}

void test_subtract_negative_numbers(void)
{
    TEST_ASSERT_EQUAL_INT(5, subtract(-5, -10));
}

/* Multiplication tests */
void test_multiply_positive_numbers(void)
{
    TEST_ASSERT_EQUAL_INT(200, multiply(10, 20));
}

void test_multiply_by_zero(void)
{
    TEST_ASSERT_EQUAL_INT(0, multiply(10, 0));
}

void test_multiply_negative_and_positive_numbers(void)
{
    TEST_ASSERT_EQUAL_INT(-20, multiply(-5, 4));
}

void test_multiply_two_negative_numbers(void)
{
    TEST_ASSERT_EQUAL_INT(20, multiply(-5, -4));
}

/* Unity test runner */
int main(void)
{
    UNITY_BEGIN();

    RUN_TEST(test_add_positive_numbers);
    RUN_TEST(test_add_negative_numbers);
    RUN_TEST(test_add_zero);
    RUN_TEST(test_add_positive_and_negative_numbers);
    RUN_TEST(test_add_two_zeros);

    RUN_TEST(test_subtract_positive_numbers);
    RUN_TEST(test_subtract_negative_result);
    RUN_TEST(test_subtract_equal_numbers);
    RUN_TEST(test_subtract_negative_numbers);

    RUN_TEST(test_multiply_positive_numbers);
    RUN_TEST(test_multiply_by_zero);
    RUN_TEST(test_multiply_negative_and_positive_numbers);
    RUN_TEST(test_multiply_two_negative_numbers);

    return UNITY_END();
}
