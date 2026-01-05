#pragma once

#include <cstdint>

struct SensorData{
	double value{};
	uint64_t timestamp{};
};

class TempSensor {
	public: 
		bool init();
		bool read(SensorData &out);
};


