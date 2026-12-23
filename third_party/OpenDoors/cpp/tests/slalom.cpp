#include "check.hpp"
#include "../examples/slalom.hpp"

int main()
{
    using namespace ski;
    using opendoors::extended_key;
    course game(42);
    CHECK(game.player() == 17 && game.points() == 0);
    CHECK(game.left() == 1 && game.right() == 32);
    game.steer(U'Q');
    CHECK(game.player() == 16);
    game.steer(U'w');
    game.steer(extended_key::left);
    game.steer(U'D');
    game.steer(U'x');
    CHECK(game.player() == 17);
    bool turned = false, shrank_left = false, shrank_right = false;
    for (int i = 1; i <= 2700; ++i) {
        auto left = game.left(), right = game.right();
        auto delta = game.direction();
        CHECK(game.move_course() == (i % 100 == 0));
        if (left > 1 && right < 79) {
            if (delta != game.direction()) {
                turned = true;
                delta = 0;
            }
            if (i % 100 == 0) {
                shrank_left |= game.left() == left + delta + 1;
                shrank_right |= game.right() == right + delta - 1;
            } else {
                CHECK(game.left() == left + delta && game.right() == right + delta);
            }
        }
        CHECK(game.left() >= 1 && game.right() <= 79);
        CHECK(game.right() - game.left() == 31 - i / 100);
        auto middle = (game.left() + game.right()) / 2;
        while (game.player() < middle) game.steer(U'W');
        while (game.player() > middle) game.steer(U'q');
        CHECK(game.advance());
    }
    CHECK(turned && shrank_left && shrank_right);
    while (game.player() < game.right()) game.steer(extended_key::right);
    CHECK(!game.advance() && game.points() == 2700);
    while (game.player() > game.left()) game.steer(U'A');
    CHECK(!game.advance());
    auto board = parse("SKI2\n9\tRenée\t200\n2\tAda\t100\n");
    record(board, 9, "B\tob\xc2\x80\n", 300);
    CHECK(serialize(board) == "SKI2\n9\tBob\t300\n9\tRenée\t200\n2\tAda\t100\n");
    for (int n = 0; n < 20; ++n) record(board, n, "New", 400);
    CHECK(board.size() == 15 && board.front().points == 19);
    CHECK(!record(board, 0, "Low", 500) && board.size() == 15);
    for (auto bad : {"xxx", "SKI2\n1\tx\t1", "SKI2\n1\t\t\t1\n", "SKI2\n4294967296\tx\t1\n",
                     "SKI2\n1\t\xff\t1\n", "SKI2\n-1\tx\t1\n", "SKI2\n2x\tx\t1\n", "SKI2\n0\n",
                     "SKI2\n1\tx\n", "SKI2\n1\tx\t4294967296\n", "SKI2\n1\tx\t1x\n"}) {
        try { parse(bad); CHECK(false); }
        catch (const std::runtime_error&) {}
    }
    try { parse(serialize(board) + "0\textra\t1\n"); CHECK(false); }
    catch (const std::runtime_error&) {}
}
