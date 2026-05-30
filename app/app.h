/**
 * @file app.h
 * @brief Application entry points for the THS firmware demo.
 *
 * This header defines the public API for initializing and running
 * the THS firmware demo application.
 */

/**
 * @brief Initialize the application and THS instance.
 *
 * This function performs all necessary setup for the THS demo application,
 * including hardware and instance initialization.
 */
void app_init(void);

/**
 * @brief Run the main logic of the application.
 *
 * This function executes the main THS sensor demo logic, reading data
 * and handling processing in a loop.
 */
void app_run(void);


