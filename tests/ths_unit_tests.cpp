/**
 * @file ths_unit_tests.cpp
 * @author Your Name <your.email@example.com>
 * @brief Unit tests for the Temperature and Humidity Sensor (THS) library.
 *
 * Contains the unit tests for the THS library functions.
 */


#include <gtest/gtest.h>


#include "ths.h"

namespace {

class THSTest : public ::testing::Test {
};

}  // namespace

TEST_F(THSTest, CreateReturnsNonNull)
{
    ths_t handle = ths_create(NULL, THS_DEVICE_DHT11);
    ASSERT_NE(handle, nullptr) << "Failed to create THS instance";
    ths_destroy(&handle);
    EXPECT_EQ(handle, nullptr) << "Failed to destroy THS instance";
}

TEST_F(THSTest, DestroyNullHandleIsSafe)
{
    ths_t handle = nullptr;
    ths_destroy(&handle);
    EXPECT_EQ(handle, nullptr) << "Failed to destroy THS instance";
}

TEST_F(THSTest, DestroyNullifiesHandle)
{
    ths_t handle = ths_create(NULL, THS_DEVICE_DHT11);
    ASSERT_NE(handle, nullptr) << "Failed to create THS instance";

    ths_destroy(&handle);
    EXPECT_EQ(handle, nullptr) << "Failed to destroy THS instance";
}

TEST_F(THSTest, CreateReturnsDistinctInstances)
{
    ths_t first = ths_create(NULL, THS_DEVICE_DHT11);
    ths_t second = ths_create(NULL, THS_DEVICE_DHT11);
    ASSERT_NE(first, nullptr) << "Failed to create first THS instance";
    ASSERT_NE(second, nullptr) << "Failed to create second THS instance";
    EXPECT_NE(first, second) << "First and second THS instances are the same";

    ths_destroy(&first);
    EXPECT_EQ(first, nullptr) << "Failed to destroy first THS instance";

    ths_destroy(&second);
    EXPECT_EQ(second, nullptr) << "Failed to destroy second THS instance";
}


TEST_F(THSTest, CreateAfterDestroyReusesSlot)
{
    ths_t handles[THS_MAX_INSTANCES] = {};

    for (int i = 0; i < THS_MAX_INSTANCES; ++i) {
        handles[i] = ths_create(NULL, THS_DEVICE_DHT11);
        ASSERT_NE(handles[i], nullptr) << "Failed to create THS instance at index " << i;
    }
    EXPECT_EQ(ths_create(NULL, THS_DEVICE_DHT11), nullptr) << "Failed to create THS instance beyond max instances";

    ths_destroy(&handles[0]);
    ths_t replacement = ths_create(NULL, THS_DEVICE_DHT11);
    EXPECT_NE(replacement, nullptr) << "Failed to create replacement THS instance";

    ths_destroy(&replacement);
    for (int i = 1; i < THS_MAX_INSTANCES; ++i) {
        ths_destroy(&handles[i]);
        EXPECT_EQ(handles[i], nullptr) << "Failed to destroy THS instance at index " << i;
    }
}

TEST_F(THSTest, GetTemperatureReturnsValidValue)
{
    ths_t handle = ths_create(NULL, THS_DEVICE_DHT11);
    ASSERT_NE(handle, nullptr) << "Failed to create THS instance";
    int temperature = ths_get_temperature(handle);
    EXPECT_NE(temperature, 0) << "Failed to get temperature";
    ths_destroy(&handle);
    EXPECT_EQ(handle, nullptr) << "Failed to destroy THS instance";
}

TEST_F(THSTest, GetHumidityReturnsValidValue)
{
    ths_t handle = ths_create(NULL, THS_DEVICE_DHT11);
    ASSERT_NE(handle, nullptr) << "Failed to create THS instance";
    int humidity = ths_get_humidity(handle);
    EXPECT_NE(humidity, 0) << "Failed to get humidity";
    ths_destroy(&handle);
    EXPECT_EQ(handle, nullptr) << "Failed to destroy THS instance";
}
