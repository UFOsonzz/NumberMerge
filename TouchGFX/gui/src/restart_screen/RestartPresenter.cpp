#include <gui/restart_screen/RestartView.hpp>
#include <gui/restart_screen/RestartPresenter.hpp>

RestartPresenter::RestartPresenter(RestartView& v)
    : view(v)
{

}

void RestartPresenter::activate()
{
    model->finishGame();
    view.updateScores(model->getScore(), model->getBestScore());
}

void RestartPresenter::deactivate()
{

}
