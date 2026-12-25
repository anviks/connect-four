//
// Created by Andreas Viks on 03.06.2024.
//

#include <iostream>
#include <thread>
#include <windows.h>
#include "WindowsConsole.h"

using namespace std;

const auto input_handle = GetStdHandle(STD_INPUT_HANDLE);
const auto output_handle = GetStdHandle(STD_OUTPUT_HANDLE);

WindowsConsole::WindowsConsole() {
    if (input_handle == nullptr || output_handle == nullptr) {
        cerr << "Failed to get console handles" << endl;
        exit(1);
    }
    if (input_handle == INVALID_HANDLE_VALUE || output_handle == INVALID_HANDLE_VALUE) {
        cerr << "Invalid console handles" << endl;
        exit(1);
    }

    CONSOLE_CURSOR_INFO cursorInfo;

    GetConsoleCursorInfo(output_handle, &cursorInfo);
    cursorInfo.bVisible = false; // set the cursor visibility
    SetConsoleCursorInfo(output_handle, &cursorInfo);

    // Change code page to UTF-8
    SetConsoleOutputCP(CP_UTF8);
}

void WindowsConsole::clear_screen() {
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    DWORD count;
    DWORD cellCount;
    COORD homeCoords = {0, 0};

    if (!GetConsoleScreenBufferInfo(output_handle, &csbi)) return;
    cellCount = csbi.dwSize.X * csbi.dwSize.Y;

    if (!FillConsoleOutputCharacter(
            output_handle,
            (TCHAR) ' ',
            cellCount,
            homeCoords,
            &count
    ))
        return;

    if (!FillConsoleOutputAttribute(
            output_handle,
            csbi.wAttributes,
            cellCount,
            homeCoords,
            &count
    ))
        return;

    SetConsoleCursorPosition(output_handle, homeCoords);
}

std::pair<short, short> WindowsConsole::get_cursor_position() {
    CONSOLE_SCREEN_BUFFER_INFO info = {};
    GetConsoleScreenBufferInfo(output_handle, &info);
    return {info.dwCursorPosition.X, info.dwCursorPosition.Y};
}

void WindowsConsole::set_cursor_position(std::pair<short, short> coordinate) {
    std::cout.flush();
    COORD coord = {coordinate.first, coordinate.second};
    SetConsoleCursorPosition(output_handle, coord);
}

KeyboardKey WindowsConsole::wait_for_pressed_key() {
    DWORD number_of_events_read;
    INPUT_RECORD input_record;

    while (true) {
        ReadConsoleInput(input_handle, &input_record, 1, &number_of_events_read);
        if (input_record.EventType == KEY_EVENT
            && ((KEY_EVENT_RECORD&) input_record.Event).bKeyDown) {
            KEY_EVENT_RECORD key_event_record = (KEY_EVENT_RECORD&) input_record.Event;
            return (KeyboardKey) key_event_record.wVirtualKeyCode;
        }

        this_thread::sleep_for(chrono::milliseconds(50));
    }
}

void WindowsConsole::move_selector(Direction direction) {

}
