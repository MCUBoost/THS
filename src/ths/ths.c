/**
 * @file ths.c
 * @brief Implementation of the Temperature and Humidity Sensor (THS) library.
 *
 * Contains the implementation of the THS library functions.
 */
#include "ths.h"
#include "device_drivers/ths_dal.h"
#include <string.h>
#include <stdlib.h>



struct ths {    
    int in_use;
    struct ths_operations *operations;
    void *instance;

};

static struct ths ths_instance_list[THS_MAX_INSTANCES] = {{0}};
static struct ths const ths_instance_default ={
    .in_use = 0,
    .operations =NULL,
    .instance = NULL,
};

ths_t ths_create(ths_connectivity_t *connectivity,ths_device_e device)
{
    
    size_t index = 0;
    while (index < THS_MAX_INSTANCES && ths_instance_list[index].in_use) {
        index++;
    }
    if (index >= THS_MAX_INSTANCES) {
        return NULL;
    }
    memcpy(&ths_instance_list[index], &ths_instance_default, sizeof(struct ths));
    ths_instance_list[index].in_use = 1;
    ths_instance_list[index].operations = dal_ths_get_operations(device);
    ths_instance_list[index].instance = dal_ths_get_instance(connectivity, device);
    
    if (ths_instance_list[index].instance == NULL || ths_instance_list[index].operations == NULL) {
        ths_instance_list[index].in_use = 0;
        return NULL;
    }
    ths_instance_list[index].in_use = 1;
    return &ths_instance_list[index];
}

void ths_destroy(ths_t *self)
{
    // if (*self == NULL) {
    //     return;
    // }
    // (*self)->in_use = 0;
    // (*self)->temperature = 0;
    // (*self)->humidity = 0;
    // *self = NULL;
}

int ths_get_temperature(ths_t self)
{
    // if (self == NULL || !self->in_use) {
    //     return THS_ERROR_CODE_INVALID_ARGUMENT;
    // }
    // if (self->temperature == 0) {
    //     return THS_ERROR_CODE_NOT_INITIALIZED;
    // }
    // self->temperature = read_sensor_temperature();
    // return self->temperature;
}

int ths_get_humidity(ths_t self)
{
    // if (self == NULL || !self->in_use) {
    //     return THS_ERROR_CODE_INVALID_ARGUMENT;
    // }
    // if (self->humidity == 0) {
    //     return THS_ERROR_CODE_NOT_INITIALIZED;
    // }
    // self->humidity = read_sensor_humidity();
    // return self->humidity;
}
