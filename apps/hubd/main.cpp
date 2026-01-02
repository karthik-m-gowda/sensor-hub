#include <iostream>
#include <thread>
#include <chrono>
#include <spdlog/spdlog.h>
#include <spdlog/sinks/rotating_file_sink.h>


int main() {

	auto logger = spdlog::rotating_logger_mt(
			"hub",
			"var/log/sensorhub/hub.log",
			5 * 1024 * 1024,
			3);

	spdlog::set_default_logger(logger);
	spdlog::set_pattern("[%Y-%m-%d %H:%M:%S] [%l} %v");

	spdlog::info("Hub starting...");

	while(true){
		spdlog::info("Heartbeat...");
		std::this_thread::sleep_for(std::chrono::seconds(1));
	}
}

