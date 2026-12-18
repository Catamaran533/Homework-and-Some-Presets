#pragma once
#include "Email.h"


Email::Email(const std::string& sender, const std::string& recipient, const std::string& subject, const std::string& text) : Message(sender, recipient, text) {
    if (subject.empty()) {
        throw "Error in method Email: Impossible to call it if subject is empty";
    }
    this->subject = subject;
}

std::string Email::get_subject() const {
    return subject;
}

std::string Email::preview() const {
    return subject + ": " + get_text().substr(0, 20) + "...";
}

std::string Email::type() const {
    return "Email";
}

int Email::cost() const {
    return 67;
}
