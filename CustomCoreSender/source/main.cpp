#include <iostream>
#include "MessageQueue.h"
#include "Config.h"
#include "MqMessage.h"
#include <unistd.h> 
#include <nlohmann/json.hpp>

using json = nlohmann::json;

std::string json_string = R"(
{
    "Command": "StartJob",
    "Parameters": {
        "ProgramPath": "/home/aharonb/Projects/gitProjects/CustomCore/TestProgram/testProgram",
        "Args": ["--verbose", "--timeout", "30"],
        "Priority": "High"
    }
}
)";

json user_data = json::parse(json_string);

int main() 
{
    MQConfig cfg;
    loadConfig("mq.json", cfg);

    MessageQueue mq(cfg);
  
 //   while (true)
    {
        MQMessage m;

      // std::cout << "Enter command: ";
      //  std::getline(std::cin, m.command);
        m.command = user_data["Command"];
        
        // if (m.command == "exit") 
        // {
        //     mq.send(m.serialize());
        //         break;
        // }

        // Example: fill parameters
        m.parameters = user_data["Parameters"];

        mq.send(m.serialize());
        usleep (2000000); // Sleep for 2 seconds before sending next command
    }
}
