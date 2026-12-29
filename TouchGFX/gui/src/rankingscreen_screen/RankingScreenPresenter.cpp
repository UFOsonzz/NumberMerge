#include <gui/rankingscreen_screen/RankingScreenView.hpp>
#include <gui/rankingscreen_screen/RankingScreenPresenter.hpp>

RankingScreenPresenter::RankingScreenPresenter(RankingScreenView& v)
    : view(v)
{

}

void RankingScreenPresenter::activate()
{
    view.updateRanking();
}

int RankingScreenPresenter::getRanking(int index) const
{
    return model->getRanking(index);
}

void RankingScreenPresenter::deactivate()
{

}
