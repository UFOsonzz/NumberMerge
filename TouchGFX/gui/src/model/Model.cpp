#include <gui/model/Model.hpp>
#include <gui/model/ModelListener.hpp>

#ifndef SIMULATOR
extern "C" {
extern volatile uint16_t joystick_data[2];
}
#endif

Model::Model()
    : modelListener(0), game(), joystick(), state(State::Idle),
      tickCount(0), bestScore(0)
{
}

void Model::tick()
{
    ++tickCount;
#ifndef SIMULATOR
    if (state == State::Playing)
    {
        const uint16_t x = joystick_data[0];
        const uint16_t y = joystick_data[1];
        const Direction direction = joystick.read(x, y);
        if (direction != Direction::None)
        {
            move(direction);
        }
    }
#endif
}

void Model::enterGame()
{
    if (state == State::Idle || state == State::Finished)
    {
        game.reset(tickCount + 1);
    }
    joystick.reset();
    state = State::Playing;
}

void Model::pauseGame()
{
    if (state == State::Playing)
    {
        state = State::Paused;
    }
}

void Model::finishGame()
{
    state = State::Finished;
}

bool Model::move(Direction direction)
{
    if (state != State::Playing || !game.move(direction))
    {
        return false;
    }

    if (game.getScore() > bestScore)
    {
        bestScore = game.getScore();
    }

    if (modelListener)
    {
        modelListener->boardChanged();
    }

    if (game.isGameOver())
    {
        finishGame();
        if (modelListener)
        {
            modelListener->gameEnded();
        }
    }
    return true;
}

bool Model::undo()
{
    if (state != State::Playing || !game.undo())
    {
        return false;
    }

    joystick.reset();
    if (modelListener)
    {
        modelListener->boardChanged();
    }
    return true;
}

bool Model::hasUndo() const
{
    return state == State::Playing && game.hasUndo();
}

int Model::getUndoCount() const
{
    return game.getUndoCount();
}

int Model::getCell(int row, int col) const
{
    return game.getCell(row, col);
}

int Model::getScore() const
{
    return game.getScore();
}

int Model::getBestScore() const
{
    return bestScore;
}
