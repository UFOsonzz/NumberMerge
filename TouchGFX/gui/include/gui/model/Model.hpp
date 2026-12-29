#ifndef MODEL_HPP
#define MODEL_HPP

#include <gui/game/GameLogic.hpp>

class ModelListener;

class Model
{
public:
    Model();

    void bind(ModelListener* listener)
    {
        modelListener = listener;
    }

    void tick();
    void enterGame();
    void pauseGame();
    void finishGame();
    bool move(MoveDirection direction);
    bool undo();
    bool hasUndo() const;
    int getUndoCount() const;

    int getCell(int row, int col) const;
    int getScore() const;
    int getBestScore() const;
    int getRanking(int index) const;

protected:
    ModelListener* modelListener;

private:
    enum class State { Idle, Playing, Paused, Finished };

    GameLogic game;
    Joystick joystick;
    State state;
    uint32_t tickCount;
    int bestScore;
    int ranking[5];

    void recordScore(int score);
};

#endif // MODEL_HPP
