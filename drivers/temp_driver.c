#include <stdlib.h>
#include <time.h>

void temp_driver_init(void)
{
	srand(time(NULL));
}

int temp_driver_read(double *out_value)
{
	if(!out_value) return -1;

	double base = 28.0;
	double noise = (rand() % 50) / 10.0;
	*out_value = base + noise;
	return 0;

}


