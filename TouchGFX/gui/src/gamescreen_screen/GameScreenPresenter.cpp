#include <gui/gamescreen_screen/GameScreenView.hpp>
#include <gui/gamescreen_screen/GameScreenPresenter.hpp>

GameScreenPresenter::GameScreenPresenter(GameScreenView& v) : view(v)
{
}

void GameScreenPresenter::activate()
{
    model->enterGame();
    view.updateBoardUI();
}

void GameScreenPresenter::deactivate()
{
    model->pauseGame();
}

void GameScreenPresenter::move(MoveDirection direction)
{
    model->move(direction);
}

void GameScreenPresenter::undo()
{
    model->undo();
}

bool GameScreenPresenter::hasUndo() const
{
    return model->hasUndo();
}

int GameScreenPresenter::getUndoCount() const
{
    return model->getUndoCount();
}

int GameScreenPresenter::getCell(int row, int col) const
{
    return model->getCell(row, col);
}

int GameScreenPresenter::getScore() const
{
    return model->getScore();
}

int GameScreenPresenter::getBestScore() const
{
    return model->getBestScore();
}

void GameScreenPresenter::boardChanged()
{
    view.updateBoardUI();
}

void GameScreenPresenter::gameEnded()
{
    view.showGameOver();
}
