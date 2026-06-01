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


ths_operations_t const dd_dht11_ops = {
    .init = dd_dht11_init,
    .deinit = dd_dht11_deinit,
    .read_temperature = dd_dht11_read_temperature,
    .read_humidity = dd_dht11_read_humidity,
    .get_error_code = dd_dht11_get_error_code,
};


static ths_status_e dd_dht11_checksum_is_valid(const dd_dht11_frame_t *frame)
{
    uint8_t checksum = frame->humidity_integral + frame->humidity_decimal + frame->temperature_integral + frame->temperature_decimal;
    return (checksum == frame->checksum) ? THS_STATUS_OK : THS_STATUS_ERROR;
}


ths_status_e dd_dht11_init(void *args)
{
    (void)args;
    return THS_STATUS_OK;
}

ths_status_e dd_dht11_deinit(void *args)
{
    (void)args;
    return THS_STATUS_OK;
}

ths_status_e dd_dht11_read_temperature(void *args)
{
    (void)args;
    return THS_STATUS_OK;
}

ths_status_e dd_dht11_read_humidity(void *args)
{
    (void)args;
    return THS_STATUS_OK;
}

ths_error_code_e dd_dht11_get_error_code(void)
{
    return THS_ERROR_CODE_NOT_READY;
}