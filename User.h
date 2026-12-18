#pragma once
#include <vector>
#include <string>
#include "Message.h"


class MessageService;

class User {
private:
    std::string name;
    std::vector<Message*> inbox;

public:
    User(const std::string& name);
    ~User();
    std::string get_name() const;
    int inbox_size() const;
    Message* get_message(int idx) const;
    void send_message(MessageService& service, Message* message) const;
    void receive(Message* message);
};


#include "User.cpp"
