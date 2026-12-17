#include "Game.h"

#include <exception>
#include <iostream>

int main(int argc, char* argv[]) {
    try {
        Game game(argc > 1 ? argv[1] : "assets");
        game.run();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
    return 0;
}
