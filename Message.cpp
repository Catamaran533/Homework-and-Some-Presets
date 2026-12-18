#pragma once
#include "Message.h"


Message::Message(const std::string& sender, const std::string& recipient, const std::string& text) {
    if (sender.empty() or recipient.empty() or text.empty()) {
        throw "Error in method Message: Impossible to call it if is empty";
    }
    this->sender = sender;
    this->recipient = recipient;
    this->text = text;
}


Message::~Message() = default;
std::string Message::get_sender() const {
    return sender;
}
std::string Message::get_recipient() const {
    return recipient;
}
std::string Message::get_text() const {
    return text;
}
