//
// Created by Andreas Viks on 03.06.2024.
//

#ifndef CONNECT_FOUR_GAME_H
#define CONNECT_FOUR_GAME_H


#include "Board.h"
#include "Player.h"
#include "console/Console.h"
#include "GameResult.h"

class Game {
public:
    Game(Console& console, Board& board, Player& player1, Player& player2);

    GameResult start();

private:
    Console& console;
    Board& board;
    Player players[2];
    int current_player_index{};

    void switch_player();

    void draw_player_piece() const;
};


#endif //CONNECT_FOUR_GAME_H
