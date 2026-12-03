#include "Mocksensor.h"
#include "sensor_service.h"
#include "unity.h"

static void verify_sensor_temperature(int16_t expected_temperature);

void setUp(void)
{
    Mocksensor_Init();
}

void tearDown(void)
{
    Mocksensor_Verify();
    Mocksensor_Destroy();
}

/* Test 1: Reject a NULL temperature pointer */
void test_sensor_service_rejects_null_pointer(void)
{
    TEST_ASSERT_EQUAL(SENSOR_ERROR, sensor_service_read(NULL));
}

/* Test 2: Return an initialization error */
void test_sensor_service_returns_initialization_error(void)
{
    sensor_init_ExpectAndReturn(SENSOR_ERROR);

    int16_t temperature = 0;

    TEST_ASSERT_EQUAL(SENSOR_ERROR, sensor_service_read(&temperature));
}

/* Test 3: Initialize and successfully read temperature */
void test_sensor_service_reads_temperature_successfully(void)
{
    int16_t temperature = 0;
    int16_t simulated_temperature = 2500;

    sensor_init_ExpectAndReturn(SENSOR_OK);

    sensor_read_temperature_ExpectAndReturn(&temperature, SENSOR_OK);

    sensor_read_temperature_ReturnThruPtr_temperature(&simulated_temperature);

    TEST_ASSERT_EQUAL(SENSOR_OK, sensor_service_read(&temperature));

    TEST_ASSERT_EQUAL_INT16(2500, temperature);
}

/* Test 4: Return temperature-reading error */
void test_sensor_service_returns_reading_error(void)
{
    int16_t temperature = 0;

    sensor_init_ExpectAndReturn(SENSOR_OK);

    sensor_read_temperature_ExpectAndReturn(&temperature, SENSOR_ERROR);

    TEST_ASSERT_EQUAL(SENSOR_ERROR, sensor_service_read(&temperature));
}
void test_sensor_service_reads_25_degrees(void)
{
    verify_sensor_temperature(2500);
}

void test_sensor_service_reads_37_5_degrees(void)
{
    verify_sensor_temperature(3750);
}

void test_sensor_service_reads_negative_5_degrees(void)
{
    verify_sensor_temperature(-500);
}

static void verify_sensor_temperature(int16_t expected_temperature)
{
    int16_t temperature = 0;

    sensor_init_ExpectAndReturn(SENSOR_OK);

    sensor_read_temperature_ExpectAndReturn(&temperature, SENSOR_OK);

    sensor_read_temperature_ReturnThruPtr_temperature(&expected_temperature);

    TEST_ASSERT_EQUAL(SENSOR_OK, sensor_service_read(&temperature));

    TEST_ASSERT_EQUAL_INT16(expected_temperature, temperature);
}

int main(void)
{
    UNITY_BEGIN();

    RUN_TEST(test_sensor_service_rejects_null_pointer);
    RUN_TEST(test_sensor_service_returns_initialization_error);
    RUN_TEST(test_sensor_service_reads_temperature_successfully);
    RUN_TEST(test_sensor_service_returns_reading_error);
    RUN_TEST(test_sensor_service_reads_25_degrees);
    RUN_TEST(test_sensor_service_reads_37_5_degrees);
    RUN_TEST(test_sensor_service_reads_negative_5_degrees);
    return UNITY_END();
}
