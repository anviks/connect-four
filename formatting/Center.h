//
// Created by Andreas Viks on 31.05.2024.
//

#ifndef CONNECT_FOUR_CENTER_H
#define CONNECT_FOUR_CENTER_H

#include <vector>
#include <iostream>

class Center {
public:
    explicit Center(std::string str);

    friend std::ostream& operator<<(std::ostream& os, const Center& center);

private:
    std::string str;
};


#endif //CONNECT_FOUR_CENTER_H
