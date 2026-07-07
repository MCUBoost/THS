/**
 * @file app.c
 * @brief Application implementation for the THS firmware demo.
 *
 * Contains the implementation of the application functions.
 */

#include "app.h"
#include "ths.h"
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>

ths_t ths = NULL;

int transmit(const void *data_ptr, size_t size)
{
    (void)data_ptr;
    printf("Transmitting %d bytes\n", (int)size);
    return 0;
}
int receive(void *data_ptr, size_t size)
{
    (void)data_ptr;
    printf("Receiving %d bytes\n", (int)size);
    return 0;
}

ths_connectivity_t connectivity = {
    .transmit = transmit,
    .receive = receive,
};

void app_init(void)
{
    printf("App initialized\n");
    ths = ths_create(&connectivity, THS_DEVICE_DHT11);
    if (ths == NULL) {
        printf("Failed to create THS instance\n");
        exit(EXIT_FAILURE);
    }
    printf("THS instance created\n");
}

void app_run(void)
{
    printf("App running\n");
    int iterations = 5;
    while (iterations--) {
        int temperature = ths_get_temperature(ths);
        int humidity = ths_get_humidity(ths);
        printf("Temperature: %d, Humidity: %d\n", temperature, humidity);
        sleep(2);
    }
    printf("App finished\n");
    ths_destroy(&ths);
    printf("THS instance destroyed\n");
}