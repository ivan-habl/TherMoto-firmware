#include "vars.h"

float temperature_ma6675;

#ifdef __cplusplus
extern "C" {
#endif

float get_var_temperature_ma6675() {
    return temperature_ma6675;
}

void set_var_temperature_ma6675(float value) {
    temperature_ma6675 = value;
}

#ifdef __cplusplus
}
#endif