#include "check.hpp"
#include <filesystem>

using namespace opendoors;
using namespace std::literals;

void configuration()
{
    for (auto arg : {"--bad", "--time", "-d", "-n", "--telnet-binary"}) {
        const char* args[] = {"test", arg};
        expect(errc::invalid_argument, [&] { door::builder().parse_args(2, args); });
    }
    for (auto arg : {"-h", "--help"}) {
        const char* args[] = {"test", arg};
        expect(errc::help_requested, [&] { door::builder().parse_args(2, args); });
    }
    for (auto arg : {"0", "65536", "1s", "-1", "", "99999999999999"}) {
        const char* args[] = {"test", "--node", arg};
        expect(errc::invalid_argument, [&] { door::builder().parse_args(3, args); });
    }
    const char* invalid[] = {"test", "--telnet-binary", "on"};
    expect(errc::invalid_argument, [&] { door::builder().parse_args(3, invalid); });
    expect(errc::invalid_argument, [] { door::builder().parse_args(2, nullptr); });
    expect(errc::invalid_argument, [] { door::builder().node(0).open(); });
    expect(errc::invalid_argument, [] { door::builder().node(65536).open(); });
    expect(errc::invalid_argument, [] { door::builder().program("", "").open(); });
    expect(errc::invalid_argument, [] { door::builder().program(std::string(40, 'a'), "").open(); });
    expect(errc::invalid_argument, [] { door::builder().program("a", std::string(40, 'v')).open(); });
    expect(errc::invalid_argument, [] { door::builder().max_time(1441min).open(); });
    expect(errc::invalid_argument, [] { door::builder().max_time(-1min).open(); });
    expect(errc::invalid_argument, [] { door::builder().inactivity({32768s, 0s}).open(); });
    expect(errc::invalid_argument, [] { door::builder().inactivity({1s, 2s}).open(); });
    expect(errc::invalid_argument, [] { door::builder().drop_file(std::string(60, 'd')).open(); });
    expect(errc::invalid_argument, [] { door::builder().drop_file("a\0b"sv).open(); });
    for (auto mode : {"none", "rx", "tx", "BOTH"}) {
        const char* args[] = {"test", "--telnet-binary", mode, "--time", "0", "--node", "65535"};
        door::builder().parse_args(7, args);
    }
    const char* args[] = {"test", "-d", "invalid", "--local", "--silent", "-n", "23",
                          "-t", "4", "--telnet-binary", "RX"};
    std::string program;
    for (int i = 0; i < 39; ++i)
        program += "é";
    auto d = door::builder().program(program, "v☃").errors(encoding_errors::replace)
#ifdef ODPLAT_NIX
        .set(fields::disable, feature::info_file | feature::name_prompt | feature::sighup)
#endif
        .node(12).max_time(3min).inactivity({200s, 17s}).text_encoding(encoding::cp437)
        .telnet_binary_fallback(telnet_binary::both).parse_args(11, args).open();
    auto* c = od_control_get();
    CHECK(c->od_prog_name == std::string(39, '\x82'));
    CHECK(c->od_prog_version == "v?"sv);
    CHECK(c->od_silent_mode && c->info_path[0] == 0);
    CHECK(d.system().node == 23);
    CHECK(d.terminal().columns == 80 && d.terminal().rows == 23);
#ifdef ODPLAT_NIX
    CHECK(c->od_disable & DIS_SIGHUP);
    door::notify_hangup();
#endif
    CHECK(d.connection() == connection::local);
    CHECK(d.time_remaining() == time_balance(4min));
    CHECK(d.inactivity() == (inactivity_policy{200s, 17s}));
    d.set_inactivity({});
    CHECK(d.inactivity() == inactivity_policy{});
    d.set_inactivity({32767s, 0s});
    expect(errc::invalid_argument, [&] { d.set_inactivity({-1s, 0s}); });
    expect(errc::invalid_argument, [&] { d.set_inactivity({20s, -1s}); });
    expect(errc::invalid_argument, [&] { d.set_inactivity({5s, 6s}); });
    CHECK(d.inactivity().timeout == 32767s);
    for (auto duration : {-1min, 32766min, 32767min, std::chrono::minutes::max()})
        expect(errc::invalid_argument, [&] { d.set_time_remaining(duration); });
    d.set_time_remaining(6min);
    CHECK(d.time_remaining() == time_balance(6min));
    c->user_timelimit = -1;
    c->user_name[0] = c->user_handle[0] = 0;
    CHECK(!d.user().id);
    CHECK(d.time_remaining() == time_balance(0min));
    d.finish();
    expect(errc::session_ended, [&] { d.user(); });
}

int main(int argc, char** argv)
{
    CHECK(argc == 2);
    std::string_view scenario(argv[1]);
    auto cfg = door::builder().silent().node(5);
    if (scenario == "config") {
        configuration();
    } else if (scenario == "cleanup" || scenario == "double_failure") {
        try {
            cfg.drop_file("door.sys").run([&](door&) {
                std::filesystem::remove("door.sys");
                std::filesystem::create_directory("door.sys");
                if (scenario == "double_failure")
                    throw 17;
            });
            CHECK(false);
        } catch (const cleanup_error& e) {
            CHECK(scenario == "double_failure");
            try { std::rethrow_exception(e.application()); }
            catch (int n) { CHECK(n == 17); }
            auto failure = expect(errc::native, [&] { std::rethrow_exception(e.cleanup()); });
            CHECK(failure.native_code() == ERR_FILEOPEN);
        } catch (const error& e) {
            CHECK(scenario == "cleanup");
            CHECK(e.native_code() == ERR_FILEOPEN && e.operation() == "shutdown");
        }
    } else {
        if (scenario == "door32") {
            const char* args[] = {"test", "-l", "--drop", "door32.sys"};
            cfg.parse_args(4, args);
        } else if (scenario == "gap") {
            cfg.drop_file("door.sys").max_time(45min);
        } else {
            cfg.drop_file("ignored.sys");
            if (scenario == "deadline")
                cfg.max_time(2min);
        }
        auto d = cfg.open();
        auto user = d.user();
        auto system = d.system();
        auto term = d.terminal();
        CHECK(term.ansi);
        if (scenario == "door32") {
            CHECK(user.name == "Fixture Caller" && user.alias == "Fixture Alias");
            CHECK(user.id == "17:Fixture Caller" && user.security == 42);
            CHECK(system.node == 3 && d.time_remaining() == time_balance(60min));
            d.set_time_remaining(11min);
        } else if (scenario == "gap") {
            CHECK(user.location == "Café" && user.security == 42);
            CHECK(term.rows == 30 && d.time_remaining() == time_balance(45min));
            d.set_time_remaining(40min);
        } else if (scenario == "doordrop") {
            CHECK(d.get(fields::info_type) == drop_format::doordrop);
            CHECK(user.name == "Renée" && user.alias == "猫");
            CHECK(user.id == "Case-42" && user.security == 42 && system.name == "Café");
        } else {
            CHECK(scenario == "bbsdev" || scenario == "deadline");
            CHECK(d.get(fields::user_name) == "Renée");
            d.set(fields::user_net_credit, 11u);
            d.set(fields::account_credit, 4000000000u);
            CHECK(d.get(fields::user_net_credit) == 11u);
            CHECK(d.get(fields::account_credit) == 4000000000u);
            d.set(fields::before_chat, "Café");
            CHECK(d.get(fields::before_chat) == "Café");
            CHECK(std::string_view(od_control_get()->od_before_chat) == "Caf\x82");
            CHECK(user.name == "Renée" && user.alias == user.name && user.name_bytes == user.name);
            CHECK(user.id == "🔑:42" && user.security == 65535);
            CHECK(system.name == "The Café" && system.sysop == "Jörg" && system.node == 7);
            CHECK(term.columns == 100 && term.rows == 33 && term.charset == encoding::cp437);
            if (scenario == "deadline") {
                CHECK(d.time_remaining() == time_balance(2min));
                d.set_time_remaining(2min);
            } else {
                CHECK(std::holds_alternative<at_maximum>(d.time_remaining()));
                d.set_time_remaining(5min);
            }
        }
        d.finish();
        CHECK(user.id && !user.name.empty());
    }
    std::cout << "completed\n";
}
