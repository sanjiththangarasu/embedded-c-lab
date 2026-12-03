
#ifndef SENSOR_H
#define SENSOR_H

#include <stdint.h>

/* Sensor operation status */
typedef enum
{
    SENSOR_OK = 0,
    SENSOR_ERROR = -1
} sensor_status_t;

/* Initialize the temperature sensor */
sensor_status_t sensor_init(void);

/* Read temperature in centidegrees Celsius */
sensor_status_t sensor_read_temperature(int16_t *temperature);

#endif
