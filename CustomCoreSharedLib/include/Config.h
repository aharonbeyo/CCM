#ifndef CONFIG_H
#define CONFIG_H

#include <string>

struct MQConfig {
    std::string queue_name = "/demo_queue";
    long max_messages = 10;
    long message_size = 256;
    unsigned int permissions = 0644;
};

bool loadConfig(const std::string& path, MQConfig& cfg);

#endif // CONFIG_H
