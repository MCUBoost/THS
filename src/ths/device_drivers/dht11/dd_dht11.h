/**
 * @file dd_dht11.h
 * @brief DHT11 device-driver connectivity and constants for THS.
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



void *dd_dht11_get_instance(ths_connectivity_t *connectivity);
const ths_operations_t *dd_dht11_get_operations(void);



#ifdef __cplusplus
}
#endif

#endif /* DD_DHT11_H */