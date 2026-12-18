#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "Message.h"
#include "User.h"
#include "MessageService.h"

class TestMessage : public Message {
private:

public:
    TestMessage(const std::string& a, const std::string& b, const std::string& c): Message(a, b, c) {}

    std::string type() const override {
        return "test";
    }
    
    int cost() const override {
        return 5;
    }
};

TEST_CASE("Message") {
    TestMessage m("A", "B", "abc");
    CHECK_EQ(m.get_sender(), "A");
    CHECK_EQ(m.get_recipient(), "B");
    CHECK_EQ(m.get_text(), "abc");
    CHECK_EQ(m.cost(), 5);
    CHECK_THROWS(TestMessage("", "B", "x"));
}

TEST_CASE("User") {
    User b("B");
    TestMessage m("A", "B", "xyz");
    b.receive(&m);

    CHECK_EQ(b.get_name(), "B");
    CHECK_EQ(b.inbox_size(), 1);
    CHECK_EQ(b.get_message(0)->get_text(), "xyz");
    CHECK_THROWS(b.get_message(5));
}

TEST_CASE("MessageService") {
    MessageService s;
    User a("A");
    User b("B");
    s.add_user(&a);
    s.add_user(&b);

    TestMessage m1("A", "B", "1");
    TestMessage m2("B", "A", "2");
    a.send_message(s, &m1);
    b.send_message(s, &m2);

    CHECK_EQ(s.pending_count(), 2);
    CHECK_EQ(s.total_cost(), 10);

    s.deliver_next();
    CHECK_EQ(s.pending_count(), 1);
    CHECK_EQ(b.inbox_size(), 1);
}
