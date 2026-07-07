#ifndef THS_H
#define THS_H

/**
 * @file ths.h
 * @brief Public C API for the Temperature and Humidity Sensor (THS) library.
 *
 * Several instances may coexist up to @ref THS_MAX_INSTANCES.
 */

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Opaque pointer to a Temperature-Humidity Sensor instance.
 */
typedef struct ths *ths_t;

/**
 * @brief Maximum number of THS instances supported.
 */
#define THS_MAX_INSTANCES 3

typedef struct{
    int (*transmit)(const void *data_ptr, size_t size);
    int (*receive)(void *data_ptr, size_t size);
}ths_connectivity_t;

typedef enum{
THS_DEVICE_NONE = 0,
THS_DEVICE_DHT11 = 1,
THS_DEVICE_SHT20 = 2,
THS_DEVICE_MAX = 3,
}ths_device_e;

/**
 * @brief Create a new THS instance.
 *
 * This function allocates and initializes a new temperature-humidity sensor instance.
 * Only a maximum of @ref THS_MAX_INSTANCES can be created at a time.
 *
 * @return ths_t Handle to the created THS instance, or NULL if the limit has been reached.
 */
ths_t ths_create(ths_connectivity_t *connectivity,ths_device_e device);

/**
 * @brief Destroy a THS instance.
 *
 * This function deinitializes the given THS instance and releases its resources.
 *
 * @param[in,out] self Pointer to the THS instance handle to destroy. Will be set to NULL on return.
 */
void ths_destroy(ths_t *self);

/**
 * @brief Get the temperature value from the sensor.
 *
 * This function reads and returns the temperature value for the specified THS instance.
 * If the instance is not initialized or invalid, a negative error code will be returned.
 *
 * @param[in] self Handle to the THS instance.
 * @return int Temperature value, or negative error code on failure.
 */
int ths_get_temperature(ths_t self);

/**
 * @brief Get the humidity value from the sensor.
 *
 * This function reads and returns the humidity value for the specified THS instance.
 * If the instance is not initialized or invalid, a negative error code will be returned.
 *
 * @param[in] self Handle to the THS instance.
 * @return int Humidity value, or negative error code on failure.
 */
int ths_get_humidity(ths_t self);

#ifdef __cplusplus
}
#endif

#endif /* THS_H */
