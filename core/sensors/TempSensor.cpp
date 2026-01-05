#include "drivers/temp_driver.h"
#include <chrono>

#include "TempSensor.hpp"

bool TempSensor::init()
{
	temp_driver_init();
	return true;
}

bool TempSensor::read(SensorData &out) {
	double value{};
	if(temp_driver_read(&value) !=0) 
		return false;

	out.value = value;
	out.timestamp = 
		std::chrono::system_clock::now().time_since_epoch().count();

	return true;
}

