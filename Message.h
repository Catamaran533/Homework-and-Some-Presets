#pragma once
#include <string>


class Message {
private:
    std::string sender;
    std::string recipient;
    std::string text;

public:
    Message(const std::string& sender, const std::string& recipient, const std::string& text);
    virtual ~Message();
    std::string get_sender() const;
    std::string get_recipient() const;
    std::string get_text() const;
    virtual std::string type() const = 0;
    virtual int cost() const = 0;
};


#include "Message.cpp"
