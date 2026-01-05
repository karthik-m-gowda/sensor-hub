#pragma once
#include <string>
#include <vector>

struct SensorConfig {
	std::string type;
	std::string id;
	int interval_ms{};
};

struct AppConfig {
	std::string device_id;
	std::vector<SensorConfig> sensors;
};

class ConfigLoader {
	public: 
		static bool load(const std::string& path, AppConfig& out);
};

