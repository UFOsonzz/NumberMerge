#include <gui/model/Model.hpp>
#include <gui/model/ModelListener.hpp>
#include <algorithm>
#include <cassert>
#include <cstdio>
#include <functional>
#include <vector>

class Listener : public ModelListener
{
public:
    int changes = 0;
    int finished = 0;

    void boardChanged() override { ++changes; }
    void gameEnded() override { ++finished; }
};

int main()
{
    Model model;
    Listener listener;
    model.bind(&listener);

    assert(!model.move(MoveDirection::Left));
    model.enterGame();
    int before[4][4];
    for (int row = 0; row < 4; ++row)
        for (int col = 0; col < 4; ++col)
            before[row][col] = model.getCell(row, col);
    model.pauseGame();
    assert(!model.move(MoveDirection::Left));
    model.enterGame();
    for (int row = 0; row < 4; ++row)
        for (int col = 0; col < 4; ++col)
            assert(model.getCell(row, col) == before[row][col]);

    std::vector<int> scores;
    int highest = 0;
    const MoveDirection directions[] = {MoveDirection::Left, MoveDirection::Up, MoveDirection::Right, MoveDirection::Down};

    for (int run = 0; run < 8; ++run)
    {
        model.enterGame();
        for (int turn = 0; turn < 50 + run * 7; ++turn)
        {
            model.tick();
            model.move(directions[turn % 4]);
        }
        int score = model.getScore();
        scores.push_back(score);
        highest = std::max(highest, score);
        model.finishGame();
        model.finishGame(); // Screen activation can call this a second time.
        assert(!model.move(MoveDirection::Left));
        assert(!model.undo());
        assert(model.getBestScore() == highest);
    }

    std::sort(scores.begin(), scores.end(), std::greater<int>());
    for (int i = 0; i < 5; ++i)
        assert(model.getRanking(i) == scores[i]);
    assert(model.getRanking(-1) == 0);
    assert(model.getRanking(5) == 0);
    assert(listener.changes > 0);

    model.enterGame();
    assert(model.getScore() == 0);
    assert(model.getUndoCount() == 3);
    std::puts("Model lifecycle and ranking tests passed.");
}
