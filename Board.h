//
// Created by Andreas Viks on 31.05.2024.
//

#ifndef CONNECT_FOUR_BOARD_H
#define CONNECT_FOUR_BOARD_H

#include <vector>
#include <string>
#include "Direction.h"

class Board {
public:
    Board(int width, int height, int cell_width);

    std::string render();

    int move_selector(Direction direction);

    int place_piece(int column, int player_index);

    bool caused_victory(std::pair<int, int> placed_piece_position);
    
    bool is_full();

    std::pair<short, short> get_header_coordinates(int column);
    
    std::pair<short, short> get_cell_coordinates(int row, int column);

    [[nodiscard]] int get_columns() const;

    [[nodiscard]] int get_rows() const;

    [[nodiscard]] int get_cell_width() const;

    [[nodiscard]] int get_selected() const;

private:
    int columns;
    int rows;
    int cell_width;
    int selected;
    std::vector<std::vector<int>> board;

    bool can_place_piece(int column);
};


#endif //CONNECT_FOUR_BOARD_H
