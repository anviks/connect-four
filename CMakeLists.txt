cmake_minimum_required(VERSION 3.28)
project(connect_four)

set(CMAKE_CXX_STANDARD 26)

add_executable(connect_four main.cpp
        Board.cpp
        Board.h
        formatting/Center.cpp
        formatting/Center.h
        formatting/Color.cpp
        formatting/Color.h
        Game.cpp
        Game.h
        Player.h
        GameController.cpp
        GameController.h
        console/Console.h
        console/WindowsConsole.cpp
        console/WindowsConsole.h
        console/KeyboardKey.h
        GameResult.h
        Direction.h)
