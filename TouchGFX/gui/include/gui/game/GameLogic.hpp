#ifndef GAMELOGIC_HPP
#define GAMELOGIC_HPP

#include <stdint.h>
#include <gui/input/Joystick.hpp>

class GameLogic
{
public:
    static const int Size = 4;

    struct Board
    {
        int cells[Size][Size];
    };

    GameLogic();

    void reset(uint32_t seed);
    bool move(MoveDirection direction);
    bool isGameOver() const;
    bool undo();
    bool hasUndo() const;
    int getUndoCount() const;
    int getCell(int row, int col) const;
    int getScore() const;

    // Move an arbitrary board without generating a tile.
    static bool slide(Board& board, MoveDirection direction, int& gained);
    static bool hasMoves(const Board& board);

private:
    Board board;
    int score;
    uint32_t randomState;
    Board previousBoard;
    int previousScore;
    uint32_t previousRandomState;
    int undoCount;
    bool undoAvailable;

    void spawnTile();
    uint32_t nextRandom();
};

#endif
