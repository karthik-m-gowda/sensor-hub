#pragma once

#include <memory>
#include <thread>
#include <vector>

#include "ConfigLoader.hpp"
#include "sensors/TempSensor.hpp"

class SensorManager {
	public:
		bool start(const AppConfig& cfg);
		void stop();

	private:
		void runTempSensor(const SensorConfig& s);

		std::vector<std::thread> threads_;
		bool running_ = false;

};

