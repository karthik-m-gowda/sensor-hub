#pragma once

#ifdef __cplusplus
extern "C"{
#endif

void temp_driver_init(void);
int temp_driver_read(double *out_value);

#ifdef __cplusplus
}

#endif
