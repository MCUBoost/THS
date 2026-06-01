#include "ths_dal.h"
#include "device_drivers/dht11/dd_dht11.h"

const ths_operations_t *dd_get_operations(ths_device_e device)
{
    switch(device) {
        case THS_DEVICE_DHT11:
            return &dd_dht11_ops;
        default:
            return NULL;
    }
}