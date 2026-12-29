#ifndef JOYSTICK_HPP
#define JOYSTICK_HPP

#include <stdint.h>

enum class Direction
{
    None, Left, Right, Up, Down
};

class Joystick
{
public:
    Joystick() : ready(false) {}

    void reset()
    {
        ready = false;
    }

    Direction read(uint16_t x, uint16_t y)
    {
        const int center = 2048;
        const int deadZone = 550;
        const int trigger = 1100;
        const int dx = static_cast<int>(x) - center;
        const int dy = static_cast<int>(y) - center;
        const int absX = dx < 0 ? -dx : dx;
        const int absY = dy < 0 ? -dy : dy;

        if (absX <= deadZone && absY <= deadZone)
        {
            ready = true;
            return Direction::None;
        }

        if (!ready || (absX < trigger && absY < trigger))
        {
            return Direction::None;
        }

        ready = false;
        if (absX >= absY)
        {
            return dx < 0 ? Direction::Left : Direction::Right;
        }

        return dy < 0 ? Direction::Up : Direction::Down;
    }

private:
    bool ready;
};

#endif
