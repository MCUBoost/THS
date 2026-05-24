#include "app.h"
#include <stdlib.h>

ths_t ths = NULL;
void app_init(void)
{
    printf("App initialized\n");
    ths = ths_create();
    if (ths == NULL) {
        printf("Failed to create THS instance\n");
        exit(EXIT_FAILURE);
    }
    printf("THS instance created\n");
}

void app_run(void)
{
    printf("App running\n");
    while (1) {
        int temperature = ths_get_temperature(ths);
        int humidity = ths_get_humidity(ths);
        printf("Temperature: %d, Humidity: %d\n", temperature, humidity);
        sleep(5);
    }
}