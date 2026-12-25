//
// Created by Andreas Viks on 03.06.2024.
//

#ifndef CONNECT_FOUR_GAMECONTROLLER_H
#define CONNECT_FOUR_GAMECONTROLLER_H


#include "console/Console.h"
#include "Board.h"

class GameController {
public:
    GameController(Console& console, Board& board);

    void run();

private:
    Console& console;
    Board& board;
};


#endif //CONNECT_FOUR_GAMECONTROLLER_H
