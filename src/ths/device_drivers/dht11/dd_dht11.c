#include "dd_dht11.h"


/* ----------------------------- DHT11 limits ----------------------------- */

#define DD_DHT11_HUMIDITY_MIN_RH            20U
#define DD_DHT11_HUMIDITY_MAX_RH            90U
#define DD_DHT11_HUMIDITY_ACCURACY_RH       5U

#define DD_DHT11_TEMPERATURE_MIN_C           0
#define DD_DHT11_TEMPERATURE_MAX_C          50
#define DD_DHT11_TEMPERATURE_ACCURACY_C      2

/* DHT11 updates no faster than once per second. */
#define DD_DHT11_MIN_SAMPLE_PERIOD_MS     1000U

/* -------------------------- DHT11 frame format -------------------------- */

#define DD_DHT11_FRAME_SIZE_BYTES            5U
#define DD_DHT11_FRAME_SIZE_BITS            40U
#define DD_DHT11_CHECKSUM_INDEX              4U

typedef struct dd_dht11_frame {
    uint8_t humidity_integral;
    uint8_t humidity_decimal;
    uint8_t temperature_integral;
    uint8_t temperature_decimal;
    uint8_t checksum;
} dd_dht11_frame_t;

/* ------------------------- Single-wire bus timing ----------------------- */

/* Host start signal: pull line low >= 18 ms, then high for 20-40 us. */
#define DD_DHT11_START_LOW_TIME_US       18000U
#define DD_DHT11_START_HIGH_MIN_US          20U
#define DD_DHT11_START_HIGH_MAX_US          40U

/* Sensor response: ~80 us low + ~80 us high. */
#define DD_DHT11_RESPONSE_LOW_US            80U
#define DD_DHT11_RESPONSE_HIGH_US           80U

/* Per bit: 50 us low, then high pulse width defines 0/1. */
#define DD_DHT11_BIT_PREAMBLE_LOW_US        50U
#define DD_DHT11_BIT_0_HIGH_MIN_US          26U
#define DD_DHT11_BIT_0_HIGH_MAX_US          28U
#define DD_DHT11_BIT_1_HIGH_MIN_US          68U
#define DD_DHT11_BIT_1_HIGH_MAX_US          75U

static ths_status_e prv_init(void *instance, void *args);
static ths_status_e prv_deinit(void *instance, void *args);
static ths_status_e prv_read_temperature(void *instance, void *args);
static ths_status_e prv_read_humidity(void *instance, void *args);
static ths_error_code_e prv_get_error_code(void *instance);

ths_operations_t const dht11_operations = {
    .init = prv_init,
    .deinit = prv_deinit,
    .read_temperature = prv_read_temperature,
    .read_humidity = prv_read_humidity,
    .get_error_code = prv_get_error_code,
};

struct dht11_instance {
    int in_use;
    ths_error_code_e error_code;
    ths_connectivity_t *connectivity;
};
static struct dht11_instance dht11_instance_list[THS_MAX_INSTANCES] = {{0}};
static struct dht11_instance const dht11_instance_default ={
    .in_use = 0,
    .error_code = THS_ERROR_CODE_NOT_READY,
    .connectivity = NULL,
};

const ths_operations_t *dd_dht11_get_operations(void)
{
    return &dht11_operations;
}

void *dd_dht11_get_instance(ths_connectivity_t *connectivity)
{
    size_t index = 0;
    if (connectivity == NULL || connectivity->transmit == NULL || connectivity->receive == NULL) {
        return NULL;
    }
    while (index < THS_MAX_INSTANCES && dht11_instance_list[index].in_use) {
        index++;
    }
    if (index >= THS_MAX_INSTANCES) {
        return NULL;
    }
    dht11_instance_list[index].connectivity = connectivity;
    dht11_instance_list[index].in_use = 1;
    return &dht11_instance_list[index];
}

ths_status_e prv_init(void *instance, void *args)
{
    (void)instance;
    (void)args;
    return THS_STATUS_OK;
}

ths_status_e prv_deinit(void *instance, void *args)
{
    (void)instance;
    (void)args;
    return THS_STATUS_OK;
}

ths_status_e prv_read_temperature(void *instance, void *args)
{
    (void)instance;
    (void)args;
    return THS_STATUS_OK;
}

ths_status_e prv_read_humidity(void *instance, void *args)
{
    (void)instance;
    (void)args;
    return THS_STATUS_OK;
}

ths_error_code_e prv_get_error_code(void *instance)
{
    struct dht11_instance *dht11_instance = (struct dht11_instance *)instance;
    return dht11_instance->error_code;
}