#include <gui/game/GameLogic.hpp>
#include <cassert>
#include <cstdio>

static void expectLine(const GameLogic::Board& board, int a, int b, int c, int d)
{
    assert(board.cells[0][0] == a);
    assert(board.cells[0][1] == b);
    assert(board.cells[0][2] == c);
    assert(board.cells[0][3] == d);
}

int main()
{
    int gained = 0;
    GameLogic::Board board = {{{2, 0, 2, 4}, {2, 2, 2, 2}, {4, 4, 8, 8}, {0, 0, 0, 0}}};
    assert(GameLogic::slide(board, MoveDirection::Left, gained));
    expectLine(board, 4, 4, 0, 0);
    assert(board.cells[1][0] == 4 && board.cells[1][1] == 4);
    assert(board.cells[2][0] == 8 && board.cells[2][1] == 16);
    assert(gained == 36);

    board = GameLogic::Board{{{2, 2, 4, 0}}};
    assert(GameLogic::slide(board, MoveDirection::Right, gained));
    expectLine(board, 0, 0, 4, 4);
    assert(gained == 4);

    // Regression: empty cells between two different numbers on the bottom row.
    board = GameLogic::Board{{{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {4, 0, 0, 2}}};
    assert(GameLogic::slide(board, MoveDirection::Right, gained));
    assert(board.cells[3][0] == 0 && board.cells[3][1] == 0 &&
           board.cells[3][2] == 4 && board.cells[3][3] == 2);
    assert(gained == 0);

    board = GameLogic::Board{{{2}, {0}, {2}, {4}}};
    assert(GameLogic::slide(board, MoveDirection::Up, gained));
    assert(board.cells[0][0] == 4 && board.cells[1][0] == 4);
    assert(board.cells[2][0] == 0 && board.cells[3][0] == 0);
    assert(gained == 4);

    board = GameLogic::Board{{{2}, {0}, {2}, {4}}};
    assert(GameLogic::slide(board, MoveDirection::Down, gained));
    assert(board.cells[0][0] == 0 && board.cells[1][0] == 0);
    assert(board.cells[2][0] == 4 && board.cells[3][0] == 4);
    assert(gained == 4);

    board = GameLogic::Board{{{2, 4, 8, 16}}};
    assert(!GameLogic::slide(board, MoveDirection::Left, gained));
    assert(gained == 0);

    board = GameLogic::Board{{{2, 4, 2, 4}, {4, 2, 4, 2}, {2, 4, 2, 4}, {4, 2, 4, 2}}};
    assert(!GameLogic::hasMoves(board));
    board.cells[3][3] = 4;
    assert(GameLogic::hasMoves(board));

    GameLogic game;
    game.reset(123);
    assert(game.getScore() == 0);
    int occupied = 0;
    for (int row = 0; row < GameLogic::Size; ++row)
    {
        for (int col = 0; col < GameLogic::Size; ++col)
        {
            int value = game.getCell(row, col);
            assert(value == 0 || value == 2 || value == 4);
            occupied += value != 0;
        }
    }
    assert(occupied == 2);
    assert(!game.move(MoveDirection::None));

    assert(!game.undo());
    assert(game.getUndoCount() == 3);
    const MoveDirection directions[] = {MoveDirection::Left, MoveDirection::Right, MoveDirection::Up, MoveDirection::Down};
    for (int attempt = 0; attempt < 3; ++attempt)
    {
        int before[4][4];
        for (int row = 0; row < 4; ++row)
            for (int col = 0; col < 4; ++col)
                before[row][col] = game.getCell(row, col);
        int oldScore = game.getScore();
        bool moved = false;
        for (MoveDirection direction : directions)
        {
            if (game.move(direction))
            {
                moved = true;
                break;
            }
        }
        assert(moved);
        assert(game.hasUndo());
        assert(!game.move(MoveDirection::None));
        assert(game.undo());
        assert(game.getScore() == oldScore);
        for (int row = 0; row < 4; ++row)
            for (int col = 0; col < 4; ++col)
                assert(game.getCell(row, col) == before[row][col]);
        assert(!game.undo());
        assert(game.getUndoCount() == 2 - attempt);
    }
    for (MoveDirection direction : directions)
        if (game.move(direction)) break;
    assert(!game.hasUndo());
    game.reset(123);
    assert(game.getUndoCount() == 3);

    // Use actual samples measured on the connected board, including axis coupling.
    Joystick joystick;
    assert(joystick.read(2027, 2415) == MoveDirection::None);
    assert(joystick.read(2025, 1768) == MoveDirection::None);
    assert(joystick.read(2027, 2415) == MoveDirection::Right);
    assert(joystick.read(2027, 3131) == MoveDirection::None);
    assert(joystick.read(2026, 2200) == MoveDirection::None);
    assert(joystick.read(2027, 3131) == MoveDirection::None);
    assert(joystick.read(2024, 1695) == MoveDirection::None);
    assert(joystick.read(2025, 555) == MoveDirection::Left);
    assert(joystick.read(2030, 1908) == MoveDirection::None);
    assert(joystick.read(4093, 2806) == MoveDirection::Up);
    assert(joystick.read(2026, 1825) == MoveDirection::None);
    assert(joystick.read(4, 1091) == MoveDirection::Down);

    std::puts("Game logic and joystick tests passed.");
}
