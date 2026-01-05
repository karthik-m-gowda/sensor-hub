#include "ConfigLoader.hpp"
#include <yaml-cpp/yaml.h>

bool ConfigLoader::load(const std::string& path, AppConfig& out)
{
	YAML::Node root = YAML::LoadFile(path);

	out.device_id = root["device"]["id"].as<std::string>();

	for(const auto& s : root["sensors"]) {
		SensorConfig cfg;
		cfg.type = s["type"].as<std::string>();
		cfg.id   = s["id"].as<std::string>();
		cfg.interval_ms = s["interval_ms"].as<int>();
		out.sensors.push_back(cfg);
	}
	
	return true;
}

