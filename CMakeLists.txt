cmake_minimum_required(VERSION 3.20)
project(Inventory_management)

set(CMAKE_CXX_STANDARD 17)

add_executable(Inventory_management
        main.cpp
        Game.cpp
        OwnedGame.cpp
)