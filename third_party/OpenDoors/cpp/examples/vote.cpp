#include <opendoors.hpp>
#include "display.hpp"
#include "storage.hpp"
#include "vote_records.hpp"
#include <chrono>
#include <iomanip>
#include <iostream>
#include <sstream>

namespace vote {

using namespace std::chrono_literals;

template<class Record>
class table {
    opendoors::reservation lock_;

public:
    std::vector<Record> rows;

    explicit table(opendoors::door& door)
        : lock_(door.reserve(Record::resource, 20s)),
          rows(storage::load<Record>(Record::path, Record::limit))
    {
        for (const auto& row : rows)
            row.validate();
    }

    void save()
    {
        if (rows.size() > Record::limit)
            throw std::runtime_error("Vote record limit exceeded");
        for (const auto& row : rows)
            row.validate();
        storage::replace(Record::path, std::as_bytes(std::span(rows)));
    }

    void close() { lock_.release(); }
};

class poll {
    opendoors::door& door_;
    const std::string caller_;
    const opendoors::encoding charset_;
    const bool graphics_;
    unsigned votes_ = 0;

    // Only program text goes through the color markup parser.
    std::string text(std::string_view bytes) const
    {
        return opendoors::to_utf8(bytes, charset_, opendoors::encoding_errors::replace);
    }

    void pause(std::string_view message = {})
    {
        if (!message.empty()) {
            door_.print(message);
            door_.print("\n\r");
        }
        door_.print_markup("`bright white`Press [ENTER] to continue.\n\r");
        door_.answer_byte("\n\r");
    }

    void rule()
    {
        door_.repeat(graphics_ ? U'─' : U'-', 79);
        door_.print("\n\r");
    }

    void heading(std::string_view title)
    {
        door_.clear_screen();
        door_.print_markup("`bright red`");
        door_.print(title);
        door_.print_markup("\n\r`dark red`");
        rule();
    }

    char menu()
    {
        constexpr auto choices = "VRADPEH";
        door_.clear_screen();
        if (auto key = door_.menu("VOTE", choices)) return *key;

        door_.print_markup("`bright red`                     Vote - OpenDoors 6.00 example program\n\r`dark red`");
        rule();
        door_.print_markup(
            "\n\r\n\r`dark green`"
            "                        [`bright green`V`dark green`] Vote on a question\n\r\n\r"
            "                        [`bright green`R`dark green`] View the results of question\n\r\n\r"
            "                        [`bright green`A`dark green`] Add a new question\n\r\n\r"
            "                        [`bright green`P`dark green`] Page system operator for chat\n\r\n\r"
            "                        [`bright green`E`dark green`] Exit door and return to the BBS\n\r\n\r"
            "                        [`bright green`H`dark green`] End call (hangup)\n\r\n\r\n\r");
        auto balance = door_.time_remaining();
        auto left = std::get_if<std::chrono::minutes>(&balance);
        door_.print_markup("`bright white`Press the key corresponding to the option of your choice. (" +
                           std::to_string(left ? left->count() : 32767) + " mins)\n\r`dark green`");
        return door_.answer(choices);
    }

    std::string input(std::size_t size)
    {
        return opendoors::from_utf8(door_.read_line(size), charset_);
    }

    std::vector<question> questions()
    {
        table<question> file(door_);
        file.close();
        return std::move(file.rows);
    }

    user_record& user(table<user_record>& file)
    {
        auto it = std::ranges::find(file.rows, caller_, [](const auto& u) { return u.name.get(); });
        if (it != file.rows.end())
            return *it;
        auto& record = file.rows.emplace_back();
        record.name.set(caller_);
        file.save();
        return record;
    }

    auto flags()
    {
        table<user_record> file(door_);
        auto result = user(file).voted;
        file.close();
        return result;
    }

    bool set_voted(std::size_t index, bool change)
    {
        table<user_record> file(door_);
        auto& flag = user(file).voted.at(index);
        bool previous = flag != 0;
        if (previous != change) {
            flag = change;
            file.save();
        }
        file.close();
        return previous;
    }

    void add()
    {
        heading("                                Add A Question");
        door_.print_markup("\n\r`bright green`Enter Your Question (blank line cancels)\n\r"
                           "`dark green`[----------------------------------------------------------------------]\n\r ");
        auto title = input(70);
        if (title.empty()) return;

        question q{};
        q.title.set(title);
        q.creator.set(creator_bytes(door_.user().name, charset_));
        q.open.set(1);
        door_.print_markup("\n\r`bright green`Enter Possible Answers (blank line when done)\n\r"
                           "`dark green`   [------------------------------]\n\r");
        while (q.count.get() < q.answers.size()) {
            auto n = q.count.get() + 1;
            door_.print_markup(std::string("`bright green`") + (n < 10 ? " " : "") +
                               std::to_string(n) + ": `dark green`");
            auto answer = input(30);
            if (answer.empty()) break;
            q.append(answer);
        }
        if (!q.count.get()) return;
        door_.print_markup("\n\r`bright green`Should voters be able to add their own options? (Y/N) `dark green`");
        q.open.set(door_.answer("YN") == 'Y');
        door_.print(q.open.get() ? "Yes\n\r\n\r" : "No\n\r\n\r");
        door_.print_markup("`bright green`Do you wish to save this new question? (Y/N) `dark green`");
        if (door_.answer("YN") != 'Y') return;
        q.created.set(display::now());

        table<question> file(door_);
        if (file.rows.size() == question::limit) {
            file.close();
            return pause("Cannot add another question, Vote is limited to 200 questions.");
        }
        file.rows.push_back(q);
        file.save();
        file.close();
        door_.log("User adding questions: " + text(title));
    }

    void results(const question& q)
    {
        door_.clear_screen();
        auto total = q.total.get();
        if (!total) return pause("Nobody has voted on this question yet.");
        door_.print_markup("`bright red`");
        door_.print(text(q.title.get()) + "\n\r");
        door_.print_markup("`dark red`Question created by ");
        door_.print(creator_text(q.creator.get(), charset_) + " on " + display::date(q.created.get()) + "\n\r");
        door_.print_markup("`bright green`Response                        Votes  Percent  Graph\n\r`dark green`");
        rule();
        for (unsigned i = 0; i < q.count.get(); ++i) {
            auto votes = q.votes[i].get();
            auto percent = std::uint64_t(votes) * 100 / total;
            std::ostringstream counts;
            counts << "  " << std::left << std::setw(5) << votes << "  "
                   << std::right << std::setw(3) << percent << "%     ";
            door_.print_markup("`dark green`");
            display::column(door_, text(q.answers[i].get()), 30);
            door_.print(counts.str());
            door_.print_markup("`bright white`");
            door_.repeat(graphics_ ? U'▄' : U'=', std::min<std::uint64_t>(percent, 100) * 31 / 100);
            door_.print("\n\r");
        }
        door_.print_markup("`dark green`");
        rule();
        door_.print("                         TOTAL: " + std::to_string(total) + "\n\r\n\r");
        pause();
    }

    std::optional<std::size_t> choose(const std::vector<question>& rows, bool viewing,
                                      bool view_all, std::size_t& page)
    {
        if (rows.empty() && !std::filesystem::exists(question::path)) {
            pause("\n\rNo questions have been created so far.");
            return {};
        }
        auto voted = flags();
        std::vector<std::size_t> eligible;
        for (std::size_t i = 0; i < rows.size(); ++i)
            if (bool(voted[i]) == viewing || (viewing && view_all))
                eligible.push_back(i);
        if (eligible.empty()) {
            if (!viewing) pause("\n\rYou have voted on all the questions.");
            else if (view_all) pause("\n\rThere are no questions.");
            else pause("\n\rThere are no questions that you have voted on.");
            return {};
        }

        // Page keys are relative to the filtered list, not file record numbers.
        constexpr std::string_view keys = "123456789ABCDEFGH";
        auto last = (eligible.size() - 1) / keys.size();
        page = std::min(page, last);
        for (;;) {
            heading(viewing ? "                                 View Results"
                            : "                              Vote On A Question");
            auto start = page * keys.size();
            std::string choices(keys.substr(0, eligible.size() - start));
            for (std::size_t i = 0; i < choices.size(); ++i) {
                door_.print_markup(std::string("`bright green`") + choices[i] + ".`dark green` ");
                door_.print(text(rows[eligible[start + i]].title.get()) + "\n\r");
            }
            door_.print_markup("\n\r`bright white`[Page " + std::to_string(page + 1) +
                               "]  Choose a question or");
            if (page < last) {
                door_.print(" [N]ext page,");
                choices += 'N';
            }
            if (page) {
                door_.print(" [P]revious page,");
                choices += 'P';
            }
            door_.print(" [Q]uit.\n\r");
            auto key = door_.answer(choices + 'Q');
            if (key == 'Q') return {};
            if (key == 'N') ++page;
            else if (key == 'P') --page;
            else return eligible[start + keys.find(key)];
        }
    }

    bool cast(std::size_t index, const question& original)
    {
        bool can_add = original.open.get() && original.count.get() < original.answers.size();
        std::optional<unsigned> answer;
        std::string extra;
        for (;;) {
            door_.clear_screen();
            door_.print_markup("`bright red`");
            door_.print(text(original.title.get()) + "\n\r\n\r");
            for (unsigned i = 0; i < original.count.get(); ++i) {
                door_.print_markup("`bright green`" + std::to_string(i + 1) + ". `dark green`");
                door_.print(text(original.answers[i].get()) + "\n\r");
            }
            door_.print_markup("\n\r`bright white`Enter answer number, ");
            if (can_add) door_.print("[A] to add your own response, ");
            door_.print_markup("[Q] to quit: `dark green`");
            auto response = door_.read_line(2);
            door_.print("\n\r");
            if (response == "q" || response == "Q") return false;
            answer = choice(response, original.count.get());
            if (answer) break;
            if (can_add && (response == "a" || response == "A")) {
                door_.print_markup("`bright green`Please enter your new answer:\n\r"
                                   "`dark green`[------------------------------]\n\r ");
                extra = input(30);
                if (!extra.empty()) break;
            }
            pause("That is not a valid response.");
        }

        // Two simultaneous sessions can both have seen the prompt.
        if (set_voted(index, true)) {
            pause("Already voted");
            return false;
        }
        question updated{};
        bool committed = false;
        try {
            table<question> file(door_);
            auto& q = file.rows.at(index);
            if (q.title.get() != original.title.get() || q.created.get() != original.created.get()
                || q.creator.get() != original.creator.get()
                || (answer && q.answers[*answer].get() != original.answers[*answer].get()))
                throw std::runtime_error("question changed during voting");
            q.increment(answer ? *answer : q.append(extra));
            file.save();
            committed = true;
            updated = q;
            file.close();
        } catch (...) {
            // Only one V6 ticket may be held. After a failed question
            // update, reacquire the user file and undo just this flag.
            if (!committed) {
                auto failure = std::current_exception();
                try { set_voted(index, false); }
                catch (...) { throw opendoors::cleanup_error(failure, std::current_exception()); }
            }
            throw;
        }
        ++votes_;
        results(updated);
        return true;
    }

    void browse(bool viewing, bool view_all)
    {
        std::size_t page = 0;
        for (;;) {
            auto rows = questions();
            auto index = choose(rows, viewing, view_all, page);
            if (!index) return;
            // Reload after the prompt. Other callers may have added answers.
            auto current = questions().at(*index);
            if (viewing) results(current);
            else if (!cast(*index, current)) return;
        }
    }

    template<class Record>
    void validate()
    {
        try {
            table<Record> file(door_);
            file.close();
        } catch (const std::runtime_error&) {
            std::string path = Record::path;
            door_.log("Rejected incompatible " + path + " format");
            pause(path + " is not in the portable " + std::to_string(sizeof(Record)) +
                  (std::is_same_v<Record, question> ? "-byte DOS" : "-byte") + " record format.");
            throw;
        }
    }

public:
    explicit poll(opendoors::door& d)
        : door_(d), caller_(d.user().name_bytes), charset_(d.terminal().charset),
          graphics_(d.terminal().ansi || d.get(opendoors::fields::user_avatar)) {}

    void run(bool view_all)
    {
        validate<user_record>();
        validate<question>();
        try {
            flags(); // Register this caller only after validating both files.
        } catch (const std::runtime_error&) {
            pause("Unable to access user file. File may be locked or full.");
            throw;
        }
        bool hangup = false;
        for (;;) {
            auto action = menu();
            if (action == 'E') {
                door_.print("Returning to BBS, please wait...\n\r");
                break;
            }
            if (action == 'H') {
                door_.print("\n\rAre you sure you wish to hangup? (Y/N) ");
                if (door_.answer("YN") == 'N') continue;
                hangup = true;
                break;
            }
            try {
                switch (action) {
                case 'P': door_.page_sysop(); break;
                case 'A': add(); break;
                case 'V': browse(false, view_all); break;
                case 'R': browse(true, view_all); break;
                }
            } catch (const answers_full& e) {
                pause(e.what());
            } catch (const opendoors::error& e) {
                if (e.code() != opendoors::errc::timeout) throw;
                pause("Unable to access the question file.");
            } catch (const std::runtime_error& e) {
                std::cerr << e.what() << '\n';
                pause("Unable to write question to file.");
            }
        }
        // Native callbacks cannot reenter the door. Log before either exit.
        door_.log("User has voted on " + std::to_string(votes_) + " question(s)");
        if (hangup) door_.hangup();
        else door_.finish();
    }
};

} // namespace vote

int main(int argc, char** argv)
try {
    bool view_all = false;
    opendoors::hooks callbacks;
    callbacks.config = [&](std::string_view keyword, std::string_view value) {
        if (keyword != "VIEWUNANSWERED") return;
        std::string option(value);
        for (char& ch : option)
            if (ch >= 'a' && ch <= 'z') ch = static_cast<char>(ch - 'a' + 'A');
        if (option == "YES") view_all = true;
        if (option == "NO") view_all = false;
    };
    auto builder = opendoors::door::builder();
    builder.program("Vote", "Version 6.00")
        .set(opendoors::fields::prog_copyright, "Copyright 1991-1996 by Brian Pirie")
        .registry("VOTE.SYN").log_file("vote.log").enable_logging()
        .errors(opendoors::encoding_errors::replace);
    // A path passed to configuration() is required by V6. Vote's file is optional.
    if (std::filesystem::exists("door.cfg"))
        builder.configuration().callbacks(callbacks);
#if defined(ODPLAT_WIN32) && defined(OD_WINDOWS_CONSOLE)
    builder.enable_personalities();
#endif
    auto door = builder.parse_args(argc, argv).open();
    vote::poll(door).run(view_all);
    return 0;
} catch (const opendoors::error& e) {
    if (e.code() == opendoors::errc::help_requested) {
        std::cout << "Usage: vote [--local | --drop PATH] [--silent] [--node NUMBER]\n";
        return 0;
    }
    std::cerr << e.what() << '\n';
    return 1;
} catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
}
