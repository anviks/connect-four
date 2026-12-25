//
// Created by Andreas Viks on 03.06.2024.
//

#ifndef CONNECT_FOUR_CONSOLE_H
#define CONNECT_FOUR_CONSOLE_H

#include "KeyboardKey.h"
#include "../Direction.h"

class Console {
public:
    virtual void clear_screen() = 0;
    virtual std::pair<short, short> get_cursor_position() = 0;
    virtual void set_cursor_position(std::pair<short, short> coordinate) = 0;
    virtual KeyboardKey wait_for_pressed_key() = 0;
    virtual void move_selector(Direction direction) = 0;
};


#endif //CONNECT_FOUR_CONSOLE_H
