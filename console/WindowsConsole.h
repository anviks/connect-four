//
// Created by Andreas Viks on 03.06.2024.
//

#ifndef CONNECT_FOUR_WINDOWSCONSOLE_H
#define CONNECT_FOUR_WINDOWSCONSOLE_H

#include "Console.h"
#include "../Direction.h"

class WindowsConsole : public Console {
public:
    WindowsConsole();
    void clear_screen() override;
    std::pair<short, short> get_cursor_position() override;
    void set_cursor_position(std::pair<short, short> coordinate) override;
    KeyboardKey wait_for_pressed_key() override;
    void move_selector(Direction direction) override;
};


#endif //CONNECT_FOUR_WINDOWSCONSOLE_H
