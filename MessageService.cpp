#pragma once
#include "MessageService.h"



int MessageService::find_user_idx(const std::string& name) const {
    for (int i = 0; i < users.size(); i += 1) {
        if (users[i]->get_name() == name) {
            return i;
        }
    }
    return -1;
}


void MessageService::add_user(User* user) {
    if (user == nullptr or find_user_idx(user->get_name()) != -1) {
        return;
    }
    users.push_back(user);
}


void MessageService::enqueue(Message* message) {
    if (message == nullptr) {
        return;
    }
    if (find_user_idx(message->get_sender()) == -1 or find_user_idx(message->get_recipient()) == -1) {
        throw "Error in method enqueue: Impossible to call it cause of unregistered users";
    }
    messages.push_back(message);
}


int MessageService::pending_count() const {
    return messages.size();
}
int MessageService::total_cost() const {
    int sum = 0;
    for (int i = 0; i < messages.size(); i += 1) {
        sum += messages[i]->cost();
    }
    return sum;
}


void MessageService::deliver_next() {
    if (messages.empty()) {
        return;
    }
    Message* message = messages.front();
    int idx = find_user_idx(message->get_recipient());
    users[idx]->receive(message);
    messages.pop_front();
}

void User::send_message(MessageService& service, Message* message) const {
    if (message == nullptr) {
        return;
    }
    if (message->get_sender() != name) {
        throw "Error in method send_message: Impossible to call it if it sended to other person";
    }
    service.enqueue(message);
}
