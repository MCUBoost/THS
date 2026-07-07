#include "ths_dal.h"
#include "device_drivers/dht11/dd_dht11.h"

const ths_operations_t *dal_ths_get_operations(ths_device_e device)
{
    switch(device) {
        case THS_DEVICE_DHT11:
            return dd_dht11_get_operations();
        default:
            return NULL;
    }
}

void *dal_ths_get_instance(ths_connectivity_t *connectivity, ths_device_e device)
{
    switch(device) {
        case THS_DEVICE_DHT11:
            return dd_dht11_get_instance(connectivity);
        default:
            return NULL;
    }
}