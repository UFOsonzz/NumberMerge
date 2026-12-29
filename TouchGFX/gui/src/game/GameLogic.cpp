#include <gui/game/GameLogic.hpp>

namespace
{
int mergeLine(int line[GameLogic::Size])
{
    int occupied[GameLogic::Size] = {};
    int result[GameLogic::Size] = {};
    int count = 0;
    int output = 0;
    int gained = 0;

    for (int i = 0; i < GameLogic::Size; ++i)
    {
        if (line[i] != 0)
        {
            occupied[count++] = line[i];
        }
    }

    for (int i = 0; i < count; ++i)
    {
        int value = occupied[i];
        if (i + 1 < count && occupied[i + 1] == value)
        {
            value *= 2;
            gained += value;
            ++i;
        }
        result[output++] = value;
    }

    for (int i = 0; i < GameLogic::Size; ++i)
    {
        line[i] = result[i];
    }

    return gained;
}

int& cellAt(GameLogic::Board& board, MoveDirection direction, int line, int offset)
{
    const int last = GameLogic::Size - 1;
    switch (direction)
    {
    case MoveDirection::Right:
        return board.cells[line][last - offset];
    case MoveDirection::Up:
        return board.cells[offset][line];
    case MoveDirection::Down:
        return board.cells[last - offset][line];
    default:
        return board.cells[line][offset];
    }
}
}

GameLogic::GameLogic()
    : board{}, score(0), randomState(1), previousBoard{}, previousScore(0),
      previousRandomState(1), undoCount(3), undoAvailable(false)
{
}

void GameLogic::reset(uint32_t seed)
{
    board = Board{};
    score = 0;
    randomState = seed == 0 ? 1 : seed;
    undoCount = 3;
    undoAvailable = false;
    spawnTile();
    spawnTile();
}

bool GameLogic::slide(Board& target, MoveDirection direction, int& gained)
{
    gained = 0;
    if (direction == MoveDirection::None)
    {
        return false;
    }

    bool changed = false;
    for (int line = 0; line < Size; ++line)
    {
        int values[Size];
        for (int offset = 0; offset < Size; ++offset)
        {
            values[offset] = cellAt(target, direction, line, offset);
        }
        gained += mergeLine(values);
        for (int offset = 0; offset < Size; ++offset)
        {
            int& cell = cellAt(target, direction, line, offset);
            if (cell != values[offset])
            {
                cell = values[offset];
                changed = true;
            }
        }
    }
    return changed;
}

bool GameLogic::move(MoveDirection direction)
{
    Board next = board;
    int gained = 0;
    if (!slide(next, direction, gained))
    {
        return false;
    }

    previousBoard = board;
    previousScore = score;
    previousRandomState = randomState;
    undoAvailable = undoCount > 0;
    board = next;
    score += gained;
    spawnTile();
    return true;
}

bool GameLogic::hasUndo() const
{
    return undoAvailable && undoCount > 0;
}

int GameLogic::getUndoCount() const
{
    return undoCount;
}

bool GameLogic::undo()
{
    if (!hasUndo())
    {
        return false;
    }

    board = previousBoard;
    score = previousScore;
    randomState = previousRandomState;
    --undoCount;
    undoAvailable = false;
    return true;
}

bool GameLogic::hasMoves(const Board& target)
{
    for (int row = 0; row < Size; ++row)
    {
        for (int col = 0; col < Size; ++col)
        {
            int value = target.cells[row][col];
            if (value == 0 ||
                (col + 1 < Size && value == target.cells[row][col + 1]) ||
                (row + 1 < Size && value == target.cells[row + 1][col]))
            {
                return true;
            }
        }
    }
    return false;
}

bool GameLogic::isGameOver() const
{
    return !hasMoves(board);
}

int GameLogic::getCell(int row, int col) const
{
    if (row < 0 || row >= Size || col < 0 || col >= Size)
    {
        return 0;
    }
    return board.cells[row][col];
}

int GameLogic::getScore() const
{
    return score;
}

void GameLogic::spawnTile()
{
    int empty[Size * Size];
    int count = 0;
    for (int row = 0; row < Size; ++row)
    {
        for (int col = 0; col < Size; ++col)
        {
            if (board.cells[row][col] == 0)
            {
                empty[count++] = row * Size + col;
            }
        }
    }

    if (count == 0)
    {
        return;
    }

    int position = empty[nextRandom() % static_cast<uint32_t>(count)];
    board.cells[position / Size][position % Size] = nextRandom() % 10 == 0 ? 4 : 2;
}

uint32_t GameLogic::nextRandom()
{
    // Xorshift32 is small, deterministic and independent of the C library RNG.
    randomState ^= randomState << 13;
    randomState ^= randomState >> 17;
    randomState ^= randomState << 5;
    return randomState;
}
