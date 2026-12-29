#include <gui/restart_screen/RestartView.hpp>

RestartView::RestartView()
{

}

void RestartView::setupScreen()
{
    RestartViewBase::setupScreen();
}

void RestartView::tearDownScreen()
{
    RestartViewBase::tearDownScreen();
}

void RestartView::updateScores(int score, int bestScore)
{
    touchgfx::Unicode::snprintf(scoreTextBuffer, SCORETEXT_SIZE, "%d", score);
    touchgfx::Unicode::snprintf(bestTextBuffer, BESTTEXT_SIZE, "%d", bestScore);
    scoreText.invalidate();
    bestText.invalidate();
}
