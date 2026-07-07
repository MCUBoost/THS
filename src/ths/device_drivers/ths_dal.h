#ifndef THS_DAL_H
#define THS_DAL_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stddef.h>
#include "../ths.h"

/**
 * @file ths_dal.h
 * @brief Data Abstraction Layer API for device drivers in the THS library.
 *
 * Allows mapping device drivers for specific sensors to the THS connectivity.
 */



typedef enum dd_status {
    THS_STATUS_OK = 0,
    THS_STATUS_ERROR = -1,
} ths_status_e;

typedef enum ths_error_code {
    THS_ERROR_CODE_INVALID_ARGUMENT = -1,
    THS_ERROR_CODE_TIMEOUT = -2,
    THS_ERROR_CODE_CHECKSUM_ERROR = -3,
    THS_ERROR_CODE_NOT_READY = -4,
} ths_error_code_e;


typedef struct ths_operations {
    ths_status_e (*init)(void *instance, void *args);
    ths_status_e (*deinit)(void *instance, void *args);
    ths_status_e (*read_temperature)(void *instance, void *args);
    ths_status_e (*read_humidity)(void *instance, void *args);
    ths_error_code_e (*get_error_code)(void *instance);
} ths_operations_t;

/**
 * @brief Obtain device driver operations for a specific sensor device.
 *
 * @param device The sensor device type, e.g., THS_DEVICE_DHT11, THS_DEVICE_SHT20.
 * @return Pointer to ths_operations_t struct for the device, or NULL if unsupported.
 */
const ths_operations_t *dal_ths_get_operations(ths_device_e device);

void *dal_ths_get_instance(ths_connectivity_t *connectivity, ths_device_e device);

#ifdef __cplusplus
}
#endif

#endif // THS_DAL_H