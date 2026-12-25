//
// Created by Andreas Viks on 31.05.2024.
//

#include "Board.h"
#include "formatting/Center.h"
#include "formatting/Color.h"
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>
#include <algorithm>

using namespace std;

Board::Board(int width, int height, int cell_width) {
    this->columns = width;
    this->rows = height;
    this->cell_width = cell_width;
    this->board = vector<vector<int>>(rows, vector<int>(columns, 0));
    this->selected = this->columns / 2;
}

string Board::render() {
    ostringstream stream;
    ostringstream row_sep_stream;
    fill_n(ostream_iterator<string>(row_sep_stream), columns, "+" + string(cell_width, '-'));
    const string row_separator = row_sep_stream.str();

    stream << row_separator << "+\n";
    for (int i = 0; i < columns; i++) {
        stream << "|";
        if (selected == i) stream << Color::white_bg << Color::black;

        stream << setw(cell_width) << Center(to_string(i + 1)) << Color::reset_bg << Color::reset;
    }

    stream << "|\n" << row_separator << "+\n";

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            stream << "|";
            if (board[i][j]) {
                stream << setw(cell_width + 2) << Center(to_string(board[i][j])) << Color::reset;
            } else {
                stream << setw(cell_width) << " ";
            }
        }

        stream << "|\n" << row_separator << "+\n";
    }

    return stream.str();
}

int Board::move_selector(Direction direction) {
    switch (direction) {
        case Direction::LEFT:
            if (selected > 0) {
                selected--;
            }
            break;
        case Direction::RIGHT:
            if (selected < columns - 1) {
                selected++;
            }
            break;
    }

    return selected;
}

bool Board::can_place_piece(int column) {
    return board[0][column] == 0;
}

bool Board::caused_victory(std::pair<int, int> placed_piece_position) {
    const auto [x, y] = placed_piece_position;
    const int player = board[x][y];

    auto check_direction = [&](int dx, int dy) -> bool {
        for (int i = -3; i <= 0; i++) {
            for (int j = 0; j < 4; j++) {
                int row = x + dx * (i + j);
                int column = y + dy * (i + j);

                if (column < 0 || column >= columns || row < 0 || row >= rows || board[row][column] != player) {
                    goto continue_outer;
                }
            }

            return true;
            continue_outer:;
        }
        return false;
    };

    return check_direction(0, 1) || // Horizontal
           check_direction(1, 0) || // Vertical
           check_direction(1, 1) || // Diagonal (top-left to bottom-right)
           check_direction(1, -1);  // Diagonal (top-right to bottom-left)
}

bool Board::is_full() {
    return all_of(board[0].begin(), board[0].end(), [](int cell) { return cell != 0; });
}

int Board::place_piece(int column, int player_index) {
    if (!can_place_piece(column)) {
        return -1;
    }

    for (int i = rows - 1; i >= 0; i--) {
        if (board[i][column] == 0) {
            board[i][column] = player_index + 1;
            return i;
        }
    }

    return -1;
}

std::pair<short, short> Board::get_header_coordinates(int column) {
    return {column * (cell_width + 1) + 1, 1};
}

std::pair<short, short> Board::get_cell_coordinates(int row, int column) {
    return {column * (cell_width + 1) + 1, row * 2 + 3};
}

int Board::get_columns() const {
    return columns;
}

int Board::get_rows() const {
    return rows;
}

int Board::get_cell_width() const {
    return cell_width;
}

int Board::get_selected() const {
    return selected;
}


















//bool caused_victory(int player) {
//    for (int i = 0; i < rows; i++) {
//        for (int j = 0; j < columns; j++) {
//            if (board[i][j] == player) {
//                if (j + 3 < columns && board[i][j + 1] == player && board[i][j + 2] == player && board[i][j + 3] == player) {
//                    return true;
//                }
//
//                if (i + 3 < rows) {
//                    if (board[i + 1][j] == player && board[i + 2][j] == player && board[i + 3][j] == player) {
//                        return true;
//                    }
//
//                    if (j + 3 < columns && board[i + 1][j + 1] == player && board[i + 2][j + 2] == player && board[i + 3][j + 3] == player) {
//                        return true;
//                    }
//
//                    if (j - 3 >= 0 && board[i + 1][j - 1] == player && board[i + 2][j - 2] == player && board[i + 3][j - 3] == player) {
//                        return true;
//                    }
//                }
//            }
//        }
//    }
//
//    return false;
//}



//bool Board::caused_victory(std::pair<int, int> placed_piece_position) {
//    for (int i = 0; i < rows; i++) {
//        for (int j = 0; j < columns; j++) {
//            if (board[i][j] == 0) {
//                continue;
//            }
//
//            int player = board[i][j];
//
//            if (j + 3 < columns && board[i][j + 1] == player && board[i][j + 2] == player && board[i][j + 3] == player) {
//                return true;
//            }
//
//            if (i + 3 < rows) {
//                if (board[i + 1][j] == player && board[i + 2][j] == player && board[i + 3][j] == player) {
//                    return true;
//                }
//
//                if (j + 3 < columns && board[i + 1][j + 1] == player && board[i + 2][j + 2] == player && board[i + 3][j + 3] == player) {
//                    return true;
//                }
//
//                if (j - 3 >= 0 && board[i + 1][j - 1] == player && board[i + 2][j - 2] == player && board[i + 3][j - 3] == player) {
//                    return true;
//                }
//            }
//        }
//    }
//    
//    return false;
//}
