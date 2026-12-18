#pragma once
#include <string>
#include "Message.h"


class Email : public Message {
private:
    std::string subject;

public:
    Email(const std::string& sender, const std::string& recipient, const std::string& subject, const std::string& text);
    ~Email() override;
    std::string get_subject() const;
    std::string preview() const;
    std::string type() const override;
    int cost() const override;
};


#include "Email.cpp"
