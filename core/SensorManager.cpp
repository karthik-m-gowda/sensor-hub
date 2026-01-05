#include "SensorManager.hpp"
#include <spdlog/spdlog.h>
#include <chrono>

bool SensorManager::start(const AppConfig& cfg)
{
	running_ = true;

	for (auto& s : cfg.sensors)
	{
		if (s.type == "temp")
		{
			threads_.emplace_back(&SensorManager::runTempSensor,
					this,
					s);
		}
		else
		{
			spdlog::warn("Unknown sensor type: {}", s.type);
		}
	}

	return true;
}

void SensorManager::stop()
{
	running_ = false;

	for (auto& t : threads_)
		if(t.joinable())
			t.join();
}

void SensorManager::runTempSensor(const SensorConfig& s)
{
	TempSensor sensor;
	sensor.init();

	spdlog::info("Temp sensor {} started", s.id);

	while(running_)

	{
		SensorData data{};
		if (sensor.read(data))
		{
			spdlog::info("[{}] value={} timestamp={}",
					s.id, data.value, data.timestamp);
		}

		std::this_thread::sleep_for(
				std::chrono::milliseconds(s.interval_ms));
	}
}

