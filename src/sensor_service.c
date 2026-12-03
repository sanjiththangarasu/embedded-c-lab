#include <stddef.h>

#include "sensor_service.h"

sensor_status_t sensor_service_read(int16_t *temperature)
{
    if (temperature == NULL)
    {
        return SENSOR_ERROR;
    }

    sensor_status_t status = sensor_init();

    if (status != SENSOR_OK)
    {
        return status;
    }

    return sensor_read_temperature(temperature);
}
