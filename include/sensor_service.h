#ifndef SENSOR_SERVICE_H
#define SENSOR_SERVICE_H

#include "sensor.h"
#include <stdint.h>

/* Initialize the sensor and read its temperature */
sensor_status_t sensor_service_read(int16_t *temperature);

#endif
