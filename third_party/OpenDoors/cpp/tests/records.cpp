#include "check.hpp"
#include "../examples/vote_records.hpp"

using namespace std::literals;

template<class F>
void rejects(F action)
{
    try { action(); }
    catch (const std::runtime_error&) { return; }
    CHECK(false);
}

int main()
{
    using namespace vote;
    static_assert(sizeof(user_record) == 236 && sizeof(question) == 664);
    static_assert(offsetof(question, count) == 552 && offsetof(question, votes) == 556);
    static_assert(offsetof(question, total) == 616 && offsetof(question, open) == 620);
    static_assert(offsetof(question, creator) == 624 && offsetof(question, created) == 660);
    le32 value{};
    value.set(0xdeadbeef);
    CHECK(value.get() == 0xdeadbeef && value.bytes[0] == 0xef && value.bytes[3] == 0xde);
    user_record u{};
    u.name.set("Renée");
    CHECK(u.name.get() == "Renée");
    u.validate();
    rejects([&] { u.name.set(std::string(36, 'x')); });
    rejects([&] { u.name.set("a\0b"sv); });
    u.voted[199] = 2;
    rejects([&] { u.validate(); });
    u.voted[199] = 0;
    u.name.bytes.fill('x');
    rejects([&] { u.validate(); });
    question q{};
    using opendoors::encoding;
    CHECK(creator_bytes("José🙂", encoding::cp437) == "Jos\x82?");
    CHECK(creator_bytes(std::string(34, 'x') + "é", encoding::utf8) == std::string(34, 'x'));
    CHECK(creator_bytes(std::string(33, 'x') + "é", encoding::utf8).size() == 35);
    CHECK(creator_text("Jos\x82", encoding::utf8) == "José");
    CHECK(creator_text("José", encoding::cp437) == opendoors::to_utf8("José", encoding::cp437));
    q.title.set("Favorite?");
    rejects([&] { q.append("closed"); });
    q.open.set(1);
    for (unsigned n = 0; n < 15; ++n)
        CHECK(q.append(std::to_string(n)) == n);
    try { q.append("more"); CHECK(false); }
    catch (const answers_full&) {}
    q.validate();
    q.increment(14);
    CHECK(q.total.get() == 1 && q.votes[14].get() == 1);
    rejects([&] { q.increment(15); });
    q.total.set(0xffffffff);
    rejects([&] { q.increment(14); });
    CHECK(q.votes[14].get() == 1);
    q.open.set(2);
    rejects([&] { q.validate(); });
    q.open.set(0);
    q.count.set(16);
    rejects([&] { q.validate(); });
    q.count.set(1);
    q.answers[0].bytes.fill('x');
    rejects([&] { q.validate(); });
    CHECK(choice("2", 2) == 1);
    for (auto value : {"", "0", "-1", "3", "2x"})
        CHECK(!choice(value, 2));
}
