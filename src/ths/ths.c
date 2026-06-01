/**
 * @file ths.c
 * @brief Implementation of the Temperature and Humidity Sensor (THS) library.
 *
 * Contains the implementation of the THS library functions.
 */
#include "ths.h"
#include <string.h>
#include <stdlib.h>


typedef enum{
    THS_NO_ERROR = 0,
    THS_ERROR_CODE_INVALID_ARGUMENT = -1,
    THS_ERROR_CODE_NOT_INITIALIZED = -2,
}ths_error_code_e;

struct ths_operations{
    int (*init)(void* args);
    int (*deinit)(void* args);
    int (*read_temperature)(void* args);
    int (*read_humidity)(void* args);
};

struct ths {    
    int in_use;
    struct ths_operations operations;
};

static struct ths ths_instance_list[THS_MAX_INSTANCES] = {{0}};
static struct ths const ths_instance_default ={
    .in_use = 0,
    .operations = {
        .init = NULL,
        .deinit = NULL,
        .read_temperature = NULL,
        .read_humidity = NULL,
    }
};

ths_t ths_create(ths_interface_t *interface,ths_device_e device)
{
    if (interface == NULL || device >= THS_DEVICE_MAX || device == THS_DEVICE_NONE) {
        return NULL;
    }
    if (interface->transmit == NULL || interface->receive == NULL) {
        return NULL;
    }

    size_t index = 0;
    while (index < THS_MAX_INSTANCES && ths_instance_list[index].in_use) {
        index++;
    }
    if (index >= THS_MAX_INSTANCES) {
        return NULL;
    }
    memcpy(&ths_instance_list[index], &ths_instance_default, sizeof(struct ths));
    ths_instance_list[index].in_use = 1;
    ths_instance_list[index].operations = dd_get_operations(dht11);

    return &ths_instance_list[index];
}

void ths_destroy(ths_t *self)
{
    if (*self == NULL) {
        return;
    }
    (*self)->in_use = 0;
    (*self)->temperature = 0;
    (*self)->humidity = 0;
    *self = NULL;
}

int ths_get_temperature(ths_t self)
{
    if (self == NULL || !self->in_use) {
        return THS_ERROR_CODE_INVALID_ARGUMENT;
    }
    if (self->temperature == 0) {
        return THS_ERROR_CODE_NOT_INITIALIZED;
    }
    self->temperature = read_sensor_temperature();
    return self->temperature;
}

int ths_get_humidity(ths_t self)
{
    if (self == NULL || !self->in_use) {
        return THS_ERROR_CODE_INVALID_ARGUMENT;
    }
    if (self->humidity == 0) {
        return THS_ERROR_CODE_NOT_INITIALIZED;
    }
    self->humidity = read_sensor_humidity();
    return self->humidity;
}
