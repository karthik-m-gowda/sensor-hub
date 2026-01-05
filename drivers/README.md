#Files:

#drivers/temp_driver.c

What is Driver:

Think of Layers:

Application(C++) --> Sensor abstraction (C++) --> Driver (C) --> Hardware (ADC/I2C/SPI/GPIO)

#Why drivers are written in C (not C++)?
Because:

    1. C is closest to hardware
    2. Many SoC vendor SDKs are in C
    3. No exceptions / RTTI -- simpler runtime
    4. Predictable memory

#industry reality:

Hardware access almost always happens in C.


How Code works here line by line:

#include <stdlib.h>
#include <time.h>

 standard library headers
 used for rand() and time()

#include "drivers/temp_driver.h"

 connect to our API definition.
temp_driver_init()

void temp_driver_init(void)
{
    srand(time(NULL));
}

In real devices:

    setup ADC

    configure clock

    enable sensor power

Here:

    we seed random generator

    makes readings change slightly

temp_driver_read()

int temp_driver_read(double *out_value)
{

Function starts — receives pointer where we must write temperature.

    if (!out_value)
        return -1;

Safety check:

    prevents crash from NULL pointer

    returns error code

    double base = 28.0;
    double noise = (rand() % 50) / 10.0;

Simulated temperature:

28.0 °C + random noise (0–5.0).

    *out_value = base + noise;

IMPORTANT:

*out_value means:

    write value to caller's memory.

This is how C returns sensor readings.

    return 0;
}

Return success.     
