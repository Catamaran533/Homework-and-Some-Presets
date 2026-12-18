#pragma once
#include "User.h"


User::User(const std::string& name) {
    this->name = name;
}



std::string User::get_name() const {
    return name;
}
int User::inbox_size() const {
    return inbox.size();
}
Message* User::get_message(int idx) const {
    if (idx < 0 or idx >= inbox.size()) {
        throw "Error in method get_message: Impossible to call it if index is out of range";
    }
    return inbox[idx];
}


void User::receive(Message* message) {
    if (message == nullptr) {
        return;
    }
    if (message->get_recipient() != name) {
        throw "Error in method receive: Impossible to call it if receiver is other person";
    }
    inbox.push_back(message);
}
