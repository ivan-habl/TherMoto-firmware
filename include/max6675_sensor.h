#ifndef MAX6675_SENSOR_H
#define MAX6675_SENSOR_H

void setup_max6675();
void loop_max6675();

// Calibration functions
void save_sensor_offset(float offset);
float get_sensor_offset();

#endif // MAX6675_SENSOR_H