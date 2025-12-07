#pragma once
#include <string>
#include <mqueue.h>
#include <vector>
#include <stdexcept>
#include "Config.h"

class MessageQueue {
public:
    MessageQueue(const MQConfig& cfg, bool create = false);
    ~MessageQueue();

    void send(const std::string& message, unsigned priority = 0);
    std::string receive(unsigned* priority = nullptr);

private:
    mqd_t mq_;
    std::string name_;
    size_t msgsize_;
    bool owner_;   // true if this instance created the queue
};
