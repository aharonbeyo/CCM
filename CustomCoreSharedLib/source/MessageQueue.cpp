#include "MessageQueue.h"
#include <cstring>
#include <iostream>
#include <fcntl.h>
#include <sys/stat.h>

MessageQueue::MessageQueue(const MQConfig& cfg, bool create)
    : name_(cfg.queue_name), msgsize_(cfg.message_size), owner_(create)
{
    if (create) {
        struct mq_attr attr;
        attr.mq_flags = 0;
        attr.mq_maxmsg = cfg.max_messages;
        attr.mq_msgsize = cfg.message_size;
        attr.mq_curmsgs = 0;    

        mq_ = mq_open(name_.c_str(), O_CREAT | O_RDWR, cfg.permissions, &attr);
    } 
    else 
    {
        mq_ = mq_open(name_.c_str(), O_RDWR);
    }

    if (mq_ == -1) {
        throw std::runtime_error("Failed to open message queue: " + name_);
    }
}

MessageQueue::~MessageQueue() {
    mq_close(mq_);
    if (owner_) {
        mq_unlink(name_.c_str());
    }
}

void MessageQueue::send(const std::string& message, unsigned priority) {
    if (message.size() > msgsize_) {
        throw std::runtime_error("Message too large for queue");
    }

    if (mq_send(mq_, message.c_str(), message.size(), priority) == -1) {
        throw std::runtime_error("mq_send failed");
    }
}

std::string MessageQueue::receive(unsigned* priority) {
    std::vector<char> buffer(msgsize_ + 1);
    unsigned prio;

    ssize_t bytes = mq_receive(mq_, buffer.data(), msgsize_, &prio);
    if (bytes == -1) {
        throw std::runtime_error("mq_receive failed");
    }

    buffer[bytes] = '\0';
    if (priority)
        *priority = prio;

    return std::string(buffer.data());
}
