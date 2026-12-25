//
// Created by Andreas Viks on 03.06.2024.
//

#include <string>
#include <iostream>
#include "GameController.h"
#include "Game.h"
#include "formatting/Color.h"
#undef max
#define DEBUG_MODE 1

using namespace std;

GameController::GameController(Console& console, Board& board) : console(console), board(board) {

}

void GameController::run() {
    string name1, name2;

#if !DEBUG_MODE
    cout << "Enter name for Player 1: ";
    cin >> name1;
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clear the input buffer
    cout << "Enter name for Player 2: ";
    cin >> name2;
#else
    name1 = "Player 1";
    name2 = "Player 2";
#endif
    Player player1(name1, Color::red);
    Player player2(name2, Color::yellow);

    Game game(
            console,
            board,
            player1,
            player2
    );
    
    GameResult result = game.start();
    
    if (result == GameResult::PLAYER1_WIN) {
        cout << player1.name << " wins!" << endl;
    } else if (result == GameResult::PLAYER2_WIN) {
        cout << player2.name << " wins!" << endl;
    } else {
        cout << "It's a draw!" << endl;
    }
    
    cout << "Press any key to exit...";
    console.wait_for_pressed_key();
}
