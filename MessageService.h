#pragma once
#include <deque>
#include <vector>
#include <string>
#include "Message.h"
#include "User.h"


class MessageService {
private:
    std::deque<Message*> messages;
    std::vector<User*> users;

    int find_user_idx(const std::string& name) const;

public:
    MessageService();
    ~MessageService();
    void add_user(User* user);
    void enqueue(Message* message);
    int pending_count() const;
    int total_cost() const;
    void deliver_next();
};


#include "MessageService.cpp"
