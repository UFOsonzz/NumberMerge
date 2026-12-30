#ifndef JOYSTICK_HPP
#define JOYSTICK_HPP

#include <stdint.h>

enum class MoveDirection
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

    MoveDirection read(uint16_t x, uint16_t y)
    {
        // Rest values measured on the board, with the axes rotated relative to the LCD.
        const int pa0Center = 2025;
        const int pa5Center = 1800;
        const int deadZone = 350;
        const int trigger = 600;
        // PA5 increases to the right; PA0 decreases when moving down.
        const int dx = static_cast<int>(y) - pa5Center;
        const int dy = pa0Center - static_cast<int>(x);
        const int absX = dx < 0 ? -dx : dx;
        const int absY = dy < 0 ? -dy : dy;

        if (absX <= deadZone && absY <= deadZone)
        {
            ready = true;
            return MoveDirection::None;
        }

        if (!ready || (absX < trigger && absY < trigger))
        {
            return MoveDirection::None;
        }

        ready = false;
        if (absX >= absY)
        {
            return dx < 0 ? MoveDirection::Left : MoveDirection::Right;
        }

        return dy < 0 ? MoveDirection::Up : MoveDirection::Down;
    }

private:
    bool ready;
};

#endif
