#include "Config.h"

#include <nlohmann/json.hpp>
#include <fstream>
#include <iostream>
#include <stdexcept>

using json = nlohmann::json;

bool loadConfig(const std::string& path, MQConfig& cfg) {
    std::ifstream file(path);
    if (!file.is_open()) {
        std::cerr << "Could not open config file: " << path << "\n";
        return false;
    }

    json j;
    try {
        file >> j;
    } catch (const json::parse_error& e) {
        std::cerr << "JSON parse error: " << e.what() << "\n";
        return false;
    }

    // Fill in config fields (with defaults if missing)
    if (j.contains("queue_name"))    cfg.queue_name    = j["queue_name"].get<std::string>();
    if (j.contains("max_messages"))  cfg.max_messages  = j["max_messages"].get<long>();
    if (j.contains("message_size"))  cfg.message_size  = j["message_size"].get<long>();

    // For permissions, allow string ("0644") or integer
    if (j.contains("permissions")) {
        if (j["permissions"].is_string()) {
            cfg.permissions = std::stoi(j["permissions"].get<std::string>(), nullptr, 8);
        } else {
            cfg.permissions = j["permissions"].get<unsigned int>();
        }
    }

    return true;
}
