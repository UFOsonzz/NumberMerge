#include <gui/rankingscreen_screen/RankingScreenView.hpp>

RankingScreenView::RankingScreenView()
{

}

void RankingScreenView::setupScreen()
{
    RankingScreenViewBase::setupScreen();
}

void RankingScreenView::tearDownScreen()
{
    RankingScreenViewBase::tearDownScreen();
}

void RankingScreenView::updateRanking()
{
    touchgfx::TextAreaWithOneWildcard* lines[5] = {
        &rankText0, &rankText1, &rankText2, &rankText3, &rankText4
    };
    touchgfx::Unicode::UnicodeChar* buffers[5] = {
        rankText0Buffer, rankText1Buffer, rankText2Buffer, rankText3Buffer, rankText4Buffer
    };

    for (int i = 0; i < 5; ++i)
    {
        touchgfx::Unicode::snprintf(buffers[i], RANKTEXT0_SIZE, "%d", presenter->getRanking(i));
        lines[i]->invalidate();
    }
}
