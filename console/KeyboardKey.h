//
// Created by Andreas Viks on 03.06.2024.
//

#ifndef CONNECT_FOUR_KEYBOARDKEY_H
#define CONNECT_FOUR_KEYBOARDKEY_H

#ifdef _WIN32

#include <windows.h>

enum class KeyboardKey {
    UP = VK_UP,
    DOWN = VK_DOWN,
    LEFT = VK_LEFT,
    RIGHT = VK_RIGHT,
    ENTER = VK_RETURN,
    ESCAPE = VK_ESCAPE,
    SPACE = VK_SPACE
};

#elif defined(__linux__)

enum class KeyboardKey {
    UP = 65,
    DOWN = 66,
    LEFT = 68,
    RIGHT = 67,
    ENTER = 10,
    ESCAPE = 27,
    SPACE = 32
};

#elif defined(__APPLE__)

enum class KeyboardKey {
    UP = 65,
    DOWN = 66,
    LEFT = 68,
    RIGHT = 67,
    ENTER = 10,
    ESCAPE = 27,
    SPACE = 32
};

#endif // _WIN32

#endif //CONNECT_FOUR_KEYBOARDKEY_H
