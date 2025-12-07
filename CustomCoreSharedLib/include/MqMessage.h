#ifndef MSG_H
#define MSG_H

#include <string>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

struct MQMessage 
{  
    std::string command;
    json parameters;

    // Convert to JSON string
    std::string serialize() const {
        json j;
        j["Command"] = command;
        j["Parameters"] = parameters;
        return j.dump();  // compact JSON
    }

    // Parse from JSON string
    static MQMessage deserialize(const std::string& s) {
        MQMessage msg;
        json j = json::parse(s);
        msg.command = j.value("Command", "");
        msg.parameters = j.value("Parameters", json::object());
        return msg;
    }
};

#endif // MSG_H
