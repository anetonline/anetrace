#include "check.hpp"
#include <atomic>
#include <memory>
#include <thread>
#include <type_traits>
#include <vector>

using namespace opendoors;
using namespace std::literals;
static_assert(!std::is_copy_constructible_v<door> && !std::is_move_constructible_v<door>);
static_assert(!std::is_copy_assignable_v<door> && !std::is_move_assignable_v<door>);
static_assert(std::is_nothrow_destructible_v<door>);

void check_reopen();

extern "C" void request_exit()
{
    od_control_get()->od_ker_exec = nullptr;
    od_exit(23, false);
}

int main(int argc, char** argv)
{
    CHECK(argc == 2);
    std::string_view scenario(argv[1]);
    if (scenario == "fatal") {
        auto d = door::builder().silent().open();
        return 2;
    }
    auto local = door::builder().local().silent();
#ifdef ODPLAT_NIX
    if (scenario == "handoff" || scenario == "destroy" || scenario == "race")
        local.set(fields::disable, feature::info_file | feature::name_prompt | feature::sighup);
#endif
    if (scenario == "handoff") {
        auto d = local.notifications().open();
        auto w = d.open_window({0, 0, 16, 5});
        std::thread([&] {
            d.poll();
            w.close();
            auto late = d.open_window({0, 0, 16, 5});
            d.finish();
            auto events = d.drain_notifications();
            CHECK(!events.empty() && events.back().kind == notification_kind::session_ending);
        }).join();
        CHECK(d.drain_notifications().empty());
        expect(errc::session_ended, [&] { d.poll(); });
    } else if (scenario == "destroy") {
        auto d = std::unique_ptr<door>(new door(local.open()));
        std::thread([owned = std::move(d)]() mutable { owned.reset(); }).join();
    } else if (scenario == "race") {
        std::atomic<int> winners{};
        std::atomic<bool> start{};
        std::vector<std::thread> workers;
        for (int i = 0; i < 8; ++i) {
            workers.emplace_back([&] {
                while (!start.load())
                    std::this_thread::yield();
                try {
                    auto d = local.open();
                    ++winners;
                    d.finish();
                } catch (const error& e) {
                    CHECK(e.code() == errc::already_initialized);
                }
            });
        }
        start = true;
        for (auto& t : workers)
            t.join();
        CHECK(winners == 1);
    } else if (scenario == "unwind") {
        try {
            auto d = local.open();
            throw 42;
        } catch (int i) {
            CHECK(i == 42);
        }
    } else if (scenario == "run") {
        CHECK(local.run([](door& d) { d.poll(); return 17; }) == 17);
    } else {
        expect(errc::invalid_argument, [] { door::builder().program("bad\0name"sv, "1").open(); });
        expect(errc::encoding, [] { door::builder().program("☃", "1").open(); });
        auto d = local.program(std::string("Café"), "1").open();
        auto* control = od_control_get();
        CHECK(control->od_noexit && control->od_before_exit);
        CHECK(control->od_prog_name == "Caf\x82"sv);
        CHECK(control->user_ansi && control->user_timelimit == 60);
        check_reopen();
        d.poll();
        if (scenario == "automatic") {
            control->od_ker_exec = request_exit;
            expect(errc::session_ended, [&] { d.poll(); });
        } else if (scenario == "hangup") {
            d.hangup();
        } else if (scenario == "finish") {
            d.finish();
            d.finish();
            d.hangup();
        } else {
            CHECK(scenario == "scope");
        }
        if (scenario != "scope")
            expect(errc::session_ended, [&] { d.poll(); });
    }
    check_reopen();
    CHECK(od_control_get() == nullptr);
    CHECK(od_control.od_error == ERR_GENERALFAILURE);
    std::cout << "completed\n";
}
