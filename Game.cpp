//
// Created by Andreas Viks on 03.06.2024.
//

#include "Game.h"
#include "console/Console.h"
#include "GameResult.h"
#include "formatting/Color.h"
#include "formatting/Center.h"

#include <iomanip>
#include <iostream>
#include <thread>

#define measure_time(action) \
    auto start = chrono::high_resolution_clock::now(); \
    action; \
    auto end = chrono::high_resolution_clock::now(); \
    chrono::duration<double, micro> duration = end - start; \
    cout << "Time taken: " << duration.count() << " microseconds" << endl;

using namespace std;

Game::Game(Console& console, Board& board, Player& player1, Player& player2)
        : console(console), board(board) {
    players[0] = player1;
    players[1] = player2;
}

void Game::switch_player() {
    current_player_index = !current_player_index;
}

GameResult Game::start() {
    int pos = board.get_selected();
    int prev_pos = pos;

    const int board_cell_width = board.get_cell_width();
    console.clear_screen();
    const auto real_initial_coords = console.get_cursor_position();
    cout << board.render() << endl;
    const auto initial_coords = console.get_cursor_position();

    GameResult result = GameResult::IN_PROGRESS;
    while (result == GameResult::IN_PROGRESS) {
        KeyboardKey key = console.wait_for_pressed_key();
        switch (key) {
            case KeyboardKey::RIGHT:
                pos = board.move_selector(Direction::RIGHT);
                break;
            case KeyboardKey::LEFT:
                pos = board.move_selector(Direction::LEFT);
                break;
            case KeyboardKey::ENTER: {
                int column = board.get_selected();
                int placed_row = board.place_piece(column, current_player_index);

                if (placed_row != -1) {
                    cout << (placed_row * 2) << ", " << (column * 3);

                    for (int i = 0; i < placed_row; i++) {
                        console.set_cursor_position(board.get_cell_coordinates(i, column));
                        draw_player_piece();
                        this_thread::sleep_for(chrono::milliseconds(25));
                        console.set_cursor_position(board.get_cell_coordinates(i, column));
                        cout << string(board_cell_width, ' ');
                    }

                    console.set_cursor_position(board.get_cell_coordinates(placed_row, column));
                    draw_player_piece();
                    console.set_cursor_position(initial_coords);

                    if (board.caused_victory({placed_row, column})) {
                        result = current_player_index == 0 ? GameResult::PLAYER1_WIN : GameResult::PLAYER2_WIN;
                    } else if (placed_row == 0 && board.is_full()) {
                        result = GameResult::DRAW;
                    } else {
                        switch_player();
                    }
                }
                break;
            }
            default:
                continue;
        }

        if (prev_pos >= 0) {
            console.set_cursor_position(board.get_header_coordinates(prev_pos));
//            console.set_cursor_position({prev_pos * (board.get_cell_width() + 1) + 1, 1});
            cout << setw(board_cell_width) << Center(to_string(prev_pos + 1));
            console.set_cursor_position(initial_coords);
        }

        if (pos >= 0) {
            console.set_cursor_position(board.get_header_coordinates(pos));
//            console.set_cursor_position({pos * (board.get_cell_width() + 1) + 1, 1});
            cout << Color::white_bg << Color::black << setw(board_cell_width) << Center(to_string(pos + 1))
                 << Color::reset
                 << Color::reset_bg;
            console.set_cursor_position(initial_coords);
        }

        prev_pos = pos;
    }

    return result;
}

void Game::draw_player_piece() const {
    cout << players[current_player_index].color
         << setw(board.get_cell_width() + 2)  // +2, because "●".size() returns 3
         << Center("●")
         << Color::reset;
}
