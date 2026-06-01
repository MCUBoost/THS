/**
 * @file dd_dht11.h
 * @brief DHT11 device-driver interface and constants for THS.
 *
 * This header is specific to the DHT11 sensor and matches the THS
 * device-driver abstraction layer (DAL) in this repository.
 */

#ifndef DD_DHT11_H
#define DD_DHT11_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include "../ths_dal.h"

/* ------------------------- THS DAL entry points ------------------------- */

ths_status_e dd_dht11_init(void *args);
ths_status_e dd_dht11_deinit(void *args);
ths_status_e dd_dht11_read_temperature(void *args);
ths_status_e dd_dht11_read_humidity(void *args);
ths_error_code_e dd_dht11_get_error_code(void);


extern ths_operations_t const  dd_dht11_ops;



#ifdef __cplusplus
}
#endif

#endif /* DD_DHT11_H */