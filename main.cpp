#define _WIN32_WINNT 0x0500

#include <iostream>
#include <thread>
#include <cstdlib>
#include <iomanip>
#include <Windows.h>
#include "Board.h"
#include "Game.h"
#include "formatting/Center.h"
#include "formatting/Color.h"
#include "console/Console.h"
#include "console/WindowsConsole.h"
#include "GameController.h"

using namespace std;

#define measure_time(action) \
    auto start = chrono::high_resolution_clock::now(); \
    auto result = action; \
    auto end = chrono::high_resolution_clock::now(); \
    chrono::duration<double, micro> duration = end - start; \
    cout << "Time taken: " << duration.count() / 1'000'000 << " seconds" << endl; \
    return result;

const int board_width = 20;
const int board_height = 10;
const int board_cell_width = 3;


void maxsc()
{
    HWND Hwnd = GetForegroundWindow();
    ShowWindow(Hwnd, SW_MAXIMIZE);
}
void fullsc()
{
    HWND Hwnd = GetForegroundWindow();
    int x = GetSystemMetrics(SM_CXSCREEN);
    int y = GetSystemMetrics(SM_CYSCREEN);
    LONG winstyle = GetWindowLong(Hwnd, GWL_STYLE);
    SetWindowLong(Hwnd, GWL_STYLE, (winstyle | WS_POPUP | WS_MAXIMIZE) & ~WS_CAPTION & ~WS_THICKFRAME & ~WS_BORDER);
    SetWindowPos(Hwnd,HWND_TOP,0,0,x,y,0);

}

int main() {
//    static CONSOLE_FONT_INFOEX  fontex;
//    fontex.cbSize = sizeof(CONSOLE_FONT_INFOEX);
//    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
//    GetCurrentConsoleFontEx(hOut, 0, &fontex);
//    fontex.FontWeight = 700;
//    fontex.dwFontSize.X = 36;
//    fontex.dwFontSize.Y = 36;
//    SetCurrentConsoleFontEx(hOut, NULL, &fontex);
//    cout << "This text is bold, like me.\n";
    
    
//    
//    cout << "hhi" << endl;
//    this_thread::sleep_for(chrono::seconds(2));
//    CONSOLE_FONT_INFOEX cfi;
//    cfi.cbSize = sizeof(cfi);
//    cfi.nFont = 0;
//    cfi.dwFontSize.X = 0;                   // Width of each character in the font
//    cfi.dwFontSize.Y = 4;                  // Height
//    cfi.FontFamily = FF_DONTCARE;
//    cfi.FontWeight = FW_NORMAL;
//    wcscpy_s(cfi.FaceName, L"Consolas"); // Choose your font
//    SetCurrentConsoleFontEx(GetStdHandle(STD_OUTPUT_HANDLE), FALSE, &cfi);
//    cout << "hhi";
//    this_thread::sleep_for(chrono::seconds(2));
    
//    maxsc();
//    fullsc();


//    HWND consoleWindow = GetConsoleWindow();
//    SetWindowLong(consoleWindow, GWL_STYLE, GetWindowLong(consoleWindow, GWL_STYLE) & ~WS_MAXIMIZEBOX & ~WS_SIZEBOX);

    WindowsConsole console;
    Board board(board_width, board_height, board_cell_width);
    GameController controller(console, board);
    
    controller.run();
}
