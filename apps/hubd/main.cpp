#include <iostream>
#include <thread>
#include <chrono>
#include <spdlog/spdlog.h>
#include <spdlog/sinks/rotating_file_sink.h>

#include "core/ConfigLoader.hpp"
#include "core/SensorManager.hpp"


int main() {

	auto logger = spdlog::rotating_logger_mt(
			"hub",
			"/var/log/sensorhub/hub.log",
			5 * 1024 * 1024,
			3);

	spdlog::set_default_logger(logger);
	spdlog::set_pattern("[%Y-%m-%d %H:%M:%S] [%l] %v");
	spdlog::flush_on(spdlog::level::info);

	spdlog::info("Hub starting...");

	AppConfig cfg;
	if (!ConfigLoader::load("../config/config.yaml", cfg)) {
		spdlog::error("Failed to load config");
		return -1;
	}

	spdlog::info("Device ID: {}", cfg.device_id);

	for (auto& s : cfg.sensors){
		spdlog::info("Configured sensor -> id = {} type={} interval={}ms",
				s.id, s.type, s.interval_ms);

	SensorManager manager;
	manager.start(cfg);
	while(true){
		spdlog::info("Heartbeat...");
		std::this_thread::sleep_for(std::chrono::seconds(1));
	}
}
}
