//
// Created by Andreas Viks on 31.05.2024.
//

#include "Center.h"
#include <utility>
#include <string>

using namespace std;

Center::Center(string str) : str(std::move(str)) {
}

ostream& operator<<(ostream& os, const Center& center) {
    char fill_char = os.fill();
    
    size_t fill_size = os.width() - center.str.size();
    size_t half = fill_size / 2;
    string repeated_string(half, fill_char);
    os.width(0);
    
    os << repeated_string << center.str << repeated_string;
    if (fill_size % 2) {
        os << fill_char;
    }
    
    return os;
}
