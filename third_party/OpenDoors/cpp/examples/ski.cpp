#include "display.hpp"
#include "slalom.hpp"
#include "storage.hpp"
#include <iostream>

namespace ski {
using namespace std::chrono_literals;
constexpr auto file = "ski-rust.tsv";

scores load()
{
    auto data = storage::load<char>(file, 8192);
    return data.empty() ? scores{} : parse({data.data(), data.size()});
}

bool save(opendoors::door& door, std::uint32_t points)
{
    auto name = door.user().name;
    auto played = display::now();
    // Another node may have finished a run since the last scoreboard.
    auto lock = door.reserve("SkiScores", 10s);
    auto board = load();
    bool ranked = record(board, points, name, played);
    if (ranked) {
        auto data = serialize(board);
        storage::replace(file, std::as_bytes(std::span(data)));
    }
    lock.release();
    return ranked;
}

void score_error(opendoors::door& door, const std::runtime_error& error)
{
    std::cerr << error.what() << '\n';
    door.print_markup("`bright red`Unable to access high score file!\n\r");
}

void show_scores(opendoors::door& door)
{
    door.clear_screen();
    scores board;
    try {
        auto lock = door.reserve("SkiScores", 10s);
        board = load();
        lock.release();
        door.print_markup("`bright green`Player                            Score     Record Date`dark green`\n\r");
        door.repeat(U'─', 79);
        door.print("\n\r");
        for (const auto& row : board) {
            if (!row.points) break;
            display::column(door, row.name, 32);
            auto points = std::to_string(row.points);
            points.resize(std::max<std::size_t>(8, points.size()), ' ');
            door.print("  " + points + "  " + display::date(row.played, "%B %d, %Y at %I:%M%p") + "\n\r");
        }
    } catch (const std::runtime_error& e) {
        score_error(door, e);
    }
    door.repeat(U'─', 79);
    door.print_markup("\n\r\n\r`bright white`Press [ENTER]/[RETURN] to continue: ");
    door.answer_byte("\n\r");
}

// Emulate cursor motion on the local display as well as sending it remotely.
void move(opendoors::door& door, int columns, char direction)
{
    if (columns > 0)
        door.write_emulated(std::string("\x1b[") + (columns < 10 ? "0" : "") +
                            std::to_string(columns) + direction);
}

void draw(opendoors::door& door, const course& game, bool ansi, bool graphics)
{
    if (ansi) move(door, game.left() - 1, 'C');
    else door.repeat(U' ', game.left() - 1);

    if (graphics) door.set_color(opendoors::color::white, opendoors::color::red);
    auto edge = graphics ? "▀" : (game.direction() > 0 ? "\\" : "/");
    auto snow = graphics ? U'█' : U' ';
    door.print(edge);
    door.repeat(snow, game.player() - game.left() - 1);
    door.print(graphics ? "■" : "o");
    door.repeat(snow, game.right() - game.player() - 1);
    door.print(edge);
}

void race(opendoors::door& door)
{
    using opendoors::color;
    bool ansi = door.terminal().ansi;
    bool graphics = ansi || door.get(opendoors::fields::user_avatar);
    if (graphics) door.set_color(color::white, color::dark_gray);
    door.clear_screen();
    if (graphics) door.set_attribute(15);
    course game(static_cast<unsigned>(std::chrono::steady_clock::now().time_since_epoch().count()));

    for (;;) {
        // Drawing and every key in this frame share one deadline.
        auto end = door.elapsed() + 100ms;
        draw(door, game, ansi, graphics);
        int backup = game.right() - game.player() + 1;
        if (game.move_course()) door.print("\a");
        while (auto event = door.read_event_until(end))
            game.steer(event->value);
        if (!game.advance()) break;

        if (ansi) {
            // Leave a track where the skier was drawn before steering.
            move(door, backup, 'D');
            door.set_color(color::white, color::light_gray);
            door.print("▓");
            door.set_color(color::white, color::dark_gray);
        }
        door.println();
    }

    if (graphics) door.set_color(color::light_gray, color::black);
    door.clear_screen();
    door.print_markup("`bright red`       !!! Game Over !!!\n\r\n\r"
                      "`dark green`You have veered off the course!\n\r\n\r");
    door.print("Your Score is: " + std::to_string(game.points()) + "\n\r");
    try {
        if (save(door, game.points()))
            door.print("Congratulations! You have made it to the high score list!\n\r");
    } catch (const std::runtime_error& e) {
        score_error(door, e);
    }
    door.print_markup("`bright white`\n\rPress [ENTER]/[RETURN] to return to menu: ");
    door.answer_byte("\n\r");
}

void play(opendoors::door& door)
{
    for (;;) {
        door.clear_screen();
        door.print_markup(
            "`bright white`                █▀▀ █▀▄ █▀▄ █▄ █ █▀▄   █▀▀ █   █▀█ █   █▀█ █▀█▀█\n\r"
            "`bright red`────────────────`bright white`█▀█`bright red`─`bright white`█▀▄`bright red`─`bright white`█▀█`bright red`─`bright white`█`bright red`─`bright white`▀█`bright red`─`bright white`█"
            "`bright red`─`bright white`█`bright red`───`bright white`▀▀█`bright red`─`bright white`█`bright red`───`bright white`█▀█`bright red`─`bright white`█`bright red`───`bright white`█"
            "`bright red`─`bright white`█`bright red`─`bright white`█`bright red`─`bright white`█`bright red`─`bright white`█`bright red`───────────────\n\r"
            "`bright white`                ▀▀▀ ▀ ▀ ▀ ▀ ▀  ▀ ▀▀    ▀▀▀ ▀▀▀ ▀ ▀ ▀▀▀ ▀▀▀ ▀ ▀ ▀\n\r\n\r"
            "`dark green`Prepare yourself for the challenge of Grand Slalom downhill skiing!\n\r\n\r"
            "When `flashing dark green`playing`dark green` the game, press:\n\r"
            "`dark green`          [`bright green`Q`dark green`] key to ski left\n\r"
            "          [`bright green`W`dark green`] key to ski right\n\r\n\r"
            "All that you have to do is ski within the slalom course.\n\r"
            "It may sound easy - but be warned - it gets harder as you go!\n\r"
            "(Each time you hear the beep, the course becomes a bit narrower.)\n\r\n\r"
            "`bright white`Now, press [ENTER] to begin game, [H] to view High Scores, [E] to Exit: ");
        switch (door.answer_byte("HE\n\r")) {
        case 'E':
            door.print("\n\rGoodbye from SKIGAME!\n\r");
            return;
        case 'H': show_scores(door); break;
        default: race(door); break;
        }
    }
}
} // namespace ski

int main(int argc, char** argv)
try {
    auto door = opendoors::door::builder().program("Grand Slalom", "Version 6.00")
        .set(opendoors::fields::prog_copyright, "Copyright 1991-1996 by Brian Pirie")
        .registry("ski-rust.syn").errors(opendoors::encoding_errors::replace)
        .parse_args(argc, argv).open();
    ski::play(door);
    door.finish(10);
    return 10;
} catch (const opendoors::error& e) {
    if (e.code() == opendoors::errc::help_requested) {
        std::cout << "Usage: ski [--local | --drop PATH] [--silent] [--node NUMBER]\n";
        return 0;
    }
    std::cerr << e.what() << '\n';
    return 1;
} catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
}
