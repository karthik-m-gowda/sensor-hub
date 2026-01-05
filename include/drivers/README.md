#include/drivers/temp_driver.h

#pragma once

➡ Prevents this header from being included multiple times accidentally.

#ifdef __cplusplus
extern "C" {
#endif

This is VERY important.

Meaning:

    If this header is included from C++ code,
    treat functions as C functions (not C++).

Because C++ changes function names internally — C does NOT.

This keeps C and C++ compatible.

Industry term:

    “C API exposed to C++ consumers.”

void temp_driver_init(void);

➡ Initializes driver.
Examples in real hardware:

    configure I2C/SPI bus

    setup ADC channel

    enable power rails

Here it's simple — but structure matches real systems.

int temp_driver_read(double *out_value);

Key things:
Part	Meaning
int	return status (0 = success, non-zero = failure)
double *out_value	pointer where function writes result

Why pointer?

Drivers often need to return:

✔ data
✔ AND status

Pointers let us return both.

#ifdef __cplusplus
}
#endif

Closes extern "C" block.

