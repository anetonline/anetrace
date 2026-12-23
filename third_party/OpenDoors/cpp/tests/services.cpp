#include "check.hpp"
#include <fstream>
#include <type_traits>

using namespace opendoors;
using namespace std::literals;
static_assert(!std::is_copy_constructible_v<reservation>);
static_assert(std::is_nothrow_destructible_v<reservation>);

void notifications(door& d)
{
    using enum notification_kind;
    auto* c = od_control_get();
    for (int i = 0; i < 17; ++i) {
        c->od_cbefore_chat();
        c->od_cafter_chat();
    }
    auto events = d.drain_notifications();
    CHECK(events.size() == 33);
    CHECK(events[0].kind == chat_started && events[31].kind == chat_ended);
    CHECK(events[32].kind == overflow && events[32].dropped == 2);
    std::string message(200, 'x');
    message[0] = '\x82';
    c->od_time_msg_func(message.data());
    message.clear();
    events = d.drain_notifications();
    CHECK(events.size() == 1 && events.front().kind == time_message);
    CHECK(events.front().text == "é" + std::string(159, 'x'));
    d.finish();
    events = d.drain_notifications();
    CHECK(events.size() == 1 && events.front().kind == session_ending);
    CHECK(d.drain_notifications().empty());
}

void reserve(door& d)
{
    for (auto name : {"", "bad\n", "é", "12345678901234567890123456789012"}) {
        expect(errc::invalid_argument, [&] { auto lock = d.reserve(name, 1s); });
    }
    expect(errc::invalid_argument, [&] { auto lock = d.reserve("wait", -1ms); });
    try {
        auto lock = d.reserve("VoteQuestions");
        throw 1;
    } catch (int) {}
    auto ticket = d.request_reservation("VoteQuestions");
    CHECK(!ticket.wait_until(0ms));
    CHECK(ticket.wait_for(0ms));
    CHECK(ticket.wait_until(0ms));
    ticket.release();
    auto lock = d.reserve("VoteQuestions", 0s);
    lock.release();
    lock.release();
    CHECK(od_reserve_request("VoteQuestions") && od_reserve_wait(0) == OD_RESERVE_ACQUIRED);
    CHECK(od_reserve_end());
    auto checked = d.reserve("VoteQuestions", 1s);
    CHECK(od_reserve_end());
    try {
        checked.release(std::make_exception_ptr(5));
        CHECK(false);
    } catch (const cleanup_error& e) {
        try { std::rethrow_exception(e.application()); }
        catch (int value) { CHECK(value == 5); }
        expect(errc::invalid_argument, [&] { std::rethrow_exception(e.cleanup()); });
    }
}

void menu(door& d)
{
    expect(errc::invalid_argument, [&] { d.log("bad\nmessage"); });
    expect(errc::invalid_argument, [&] { d.log("bad\0message"sv); });
    d.log("Vote recorded 100%");
    expect(errc::invalid_argument, [&] { d.menu("menu", ""); });
    expect(errc::invalid_argument, [&] { d.menu("menu", "é"); });
    CHECK(!d.menu("missing", "AB"));
    std::ofstream("menu.ans") << "choice";
    d.print("menu-start");
    CHECK(d.menu("menu", "AB") == 'B');
    d.print("page-start");
    d.page_sysop();
    d.print("prefix");
    CHECK(!d.read_event_for(100ms));
    expect(errc::unsupported, [&] { d.menu("menu", "AB"); });
    expect(errc::unsupported, [&] { d.page_sysop(); });
    d.print("suffix");
    CHECK(d.read_key() == key(U'é'));
}

int main(int argc, char** argv)
{
    CHECK(argc == 2);
    std::string_view which(argv[1]);
    auto cfg = door::builder().silent();
    if (which == "ski_holder")
        cfg.registry("ski-rust.syn");
    else if (which == "menu")
        cfg.log_file("session.log");
    else if (which == "holder" || which == "contender")
        cfg.registry("VOTE.SYN");
    else {
        expect(errc::invalid_argument, [] { door::builder().log_file(std::string(80, 'x')).open(); });
        expect(errc::invalid_argument, [] { door::builder().registry("").open(); });
        cfg.local();
        if (which == "reserve")
            cfg.registry("VOTE.SYN");
        else
            cfg.notifications();
        if (which == "warning")
            cfg.inactivity({5s, 5s});
    }

    auto d = cfg.open();
    if (which == "notify") {
        notifications(d);
    } else if (which == "warning") {
        auto quiet = d.suppress_unsolicited_output();
        d.reset_inactivity();
        d.sleep(1200ms);
        CHECK(d.drain_notifications().empty());
        quiet.restore();
        auto events = d.drain_notifications();
        CHECK(events.size() == 1 && events.front().kind == notification_kind::time_message);
        CHECK(events.front().text.find("Inactivity") != std::string::npos);
    } else if (which == "reserve") {
        expect(errc::unsupported, [&] { d.log("no log"); });
        reserve(d);
    } else if (which == "menu") {
        menu(d);
    } else if (which == "holder" || which == "ski_holder") {
        auto lock = d.reserve(which == "holder" ? "VoteUsers" : "SkiScores", 2s);
        d.print("held");
        CHECK(d.read_key() == key(U'r'));
        lock.release();
        d.print("free");
    } else {
        CHECK(which == "contender");
        expect(errc::timeout, [&] { auto held = d.reserve("VoteUsers", 50ms); });
        { auto other = d.reserve("VoteQuestions", 1s); }
        auto next = d.request_reservation("VoteUsers");
        CHECK(!next.wait_for(0ms));
        d.print("cancelled");
        CHECK(next.wait_until(d.elapsed() + 2s));
        d.print("acquired");
    }
    d.finish();
    std::cout << "completed\n";
}
