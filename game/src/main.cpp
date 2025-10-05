#include "../include/Game.h"
#include <iostream>

int main() {
    try {
        Game game;
        game.init();
        game.run();
    } catch (const std::exception& e) {
        std::cerr << "游戏发生错误: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}
