#include <gui/gamescreen_screen/GameScreenView.hpp>
#include <touchgfx/Color.hpp>
#include <touchgfx/Unicode.hpp>

namespace
{
touchgfx::colortype tileColor(int value)
{
    using touchgfx::Color;
    switch (value)
    {
    case 0: return Color::getColorFromRGB(37, 55, 76);
    case 2: return Color::getColorFromRGB(30, 111, 119);
    case 4: return Color::getColorFromRGB(46, 102, 151);
    case 8: return Color::getColorFromRGB(111, 86, 162);
    case 16: return Color::getColorFromRGB(166, 91, 115);
    case 32: return Color::getColorFromRGB(175, 83, 82);
    case 64: return Color::getColorFromRGB(165, 99, 48);
    case 128: return Color::getColorFromRGB(149, 120, 47);
    case 256: return Color::getColorFromRGB(97, 126, 51);
    case 512: return Color::getColorFromRGB(38, 125, 78);
    case 1024: return Color::getColorFromRGB(30, 119, 108);
    case 2048: return Color::getColorFromRGB(185, 132, 33);
    default: return Color::getColorFromRGB(75, 84, 178);
    }
}
}

GameScreenView::GameScreenView()
{
}

void GameScreenView::setupScreen()
{
    GameScreenViewBase::setupScreen();
    undoButton.setTouchable(false);
}

void GameScreenView::tearDownScreen()
{
    GameScreenViewBase::tearDownScreen();
}

void GameScreenView::handleKeyEvent(uint8_t key)
{
    switch (key)
    {
    case 'a': case 'A': presenter->move(MoveDirection::Left); break;
    case 'd': case 'D': presenter->move(MoveDirection::Right); break;
    case 'w': case 'W': presenter->move(MoveDirection::Up); break;
    case 's': case 'S': presenter->move(MoveDirection::Down); break;
    case 'u': case 'U': undoPressed(); break;
    default: GameScreenViewBase::handleKeyEvent(key); break;
    }
}

void GameScreenView::updateBoardUI()
{
    touchgfx::Box* boxes[16] = {
        &tileBox00, &tileBox01, &tileBox02, &tileBox03,
        &tileBox10, &tileBox11, &tileBox12, &tileBox13,
        &tileBox20, &tileBox21, &tileBox22, &tileBox23,
        &tileBox30, &tileBox31, &tileBox32, &tileBox33
    };
    touchgfx::TextAreaWithOneWildcard* texts[16] = {
        &tileText00, &tileText01, &tileText02, &tileText03,
        &tileText10, &tileText11, &tileText12, &tileText13,
        &tileText20, &tileText21, &tileText22, &tileText23,
        &tileText30, &tileText31, &tileText32, &tileText33
    };
    touchgfx::Unicode::UnicodeChar* buffers[16] = {
        tileText00Buffer, tileText01Buffer, tileText02Buffer, tileText03Buffer,
        tileText10Buffer, tileText11Buffer, tileText12Buffer, tileText13Buffer,
        tileText20Buffer, tileText21Buffer, tileText22Buffer, tileText23Buffer,
        tileText30Buffer, tileText31Buffer, tileText32Buffer, tileText33Buffer
    };

    for (int row = 0; row < GameLogic::Size; ++row)
    {
        for (int col = 0; col < GameLogic::Size; ++col)
        {
            const int index = row * GameLogic::Size + col;
            const int value = presenter->getCell(row, col);
            boxes[index]->setColor(tileColor(value));
            if (value == 0)
            {
                buffers[index][0] = 0;
            }
            else
            {
                touchgfx::Unicode::snprintf(buffers[index], TILETEXT00_SIZE, "%d", value);
            }
            boxes[index]->invalidate();
            texts[index]->invalidate();
        }
    }

    touchgfx::Unicode::snprintf(scoreTextBuffer, SCORETEXT_SIZE, "%d", presenter->getScore());
    touchgfx::Unicode::snprintf(bestTextBuffer, BESTTEXT_SIZE, "%d", presenter->getBestScore());
    scoreText.invalidate();
    bestText.invalidate();

    touchgfx::Unicode::snprintf(undoTextBuffer, UNDOTEXT_SIZE, "%d", presenter->getUndoCount());
    const bool canUndo = presenter->hasUndo();
    undoButton.setTouchable(canUndo);
    undoText.setColor(canUndo ? touchgfx::Color::getColorFromRGB(239, 246, 248) :
                               touchgfx::Color::getColorFromRGB(169, 190, 208));
    undoText.invalidate();
}

void GameScreenView::undoPressed()
{
    presenter->undo();
}

void GameScreenView::showGameOver()
{
    application().gotoRestartScreenNoTransition();
}
