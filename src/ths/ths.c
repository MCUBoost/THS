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

struct ths {
    int temperature;
    int humidity;
    int in_use;
};

static struct ths ths_instance_list[THS_MAX_INSTANCES] = {{0}};
static struct ths const ths_instance_default ={
    .temperature = 0,
    .humidity = 0,
    .in_use = 0
};

static int read_sensor_temperature(void)
{
    return rand() % 100;
}
static int read_sensor_humidity(void)
{
    return (rand() % 100) + 1;
}

ths_t ths_create(void)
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
