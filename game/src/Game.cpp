#include "../include/Game.h"
#include <iostream>
#include <limits>
#include "../include/Utils.h"

// 构造函数
Game::Game() : currentMapIndex(0), isRunning(false), player(0, 0) {}

// 初始化游戏
void Game::init() {
    // 加载所有地图
    loadAllMaps();
}

// 运行游戏
void Game::run() {
    isRunning = true;
    
    while (isRunning) {
        int choice = showMainMenu();
        
        switch (choice) {
            case 1: {
                // 选择地图并开始游戏
                int mapChoice = showMapSelection();
                if (mapChoice > 0 && mapChoice <= static_cast<int>(maps.size())) {
                    startNewGame(mapChoice - 1);
                } else {
                    std::cout << "无效的地图选择！按任意键继续..." << std::endl;
                    Utils::getKeyPress();
                }
                break;
            }
            case 2:
                // 退出游戏
                isRunning = false;
                std::cout << "感谢游玩！再见！" << std::endl;
                break;
            default:
                std::cout << "无效选择，请重试。按任意键继续..." << std::endl;
                Utils::getKeyPress();
                break;
        }
    }
}

// 显示主菜单并获取选择
int Game::showMainMenu() const {
    Utils::clearScreen();
    
    std::cout << "=================================" << std::endl;
    std::cout << "          走迷宫游戏             " << std::endl;
    std::cout << "=================================" << std::endl;
    std::cout << "1. 开始游戏" << std::endl;
    std::cout << "2. 退出游戏" << std::endl;
    std::cout << "=================================" << std::endl;
    std::cout << "请选择: ";
    
    int choice;
    std::cin >> choice;
    
    // 清除输入缓冲区
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    
    return choice;
}

// 显示地图选择菜单并获取选择
int Game::showMapSelection() const {
    Utils::clearScreen();
    
    std::cout << "=================================" << std::endl;
    std::cout << "          选择地图               " << std::endl;
    std::cout << "=================================" << std::endl;
    
    for (size_t i = 0; i < maps.size(); i++) {
        std::cout << i + 1 << ". " << maps[i].getName() << std::endl;
    }
    
    std::cout << "=================================" << std::endl;
    std::cout << "请选择地图: ";
    
    int choice;
    std::cin >> choice;
    
    // 清除输入缓冲区
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    
    return choice;
}

// 加载所有地图
void Game::loadAllMaps() {
    // 地图1 (17x11)
    std::vector<std::string> map1Data = {
        "#################",
        "#S#             #",
        "# ##### ### ### #",
        "#   #   #   #   #",
        "### # ### #######",
        "#     ###   #   #",
        "# ### ##### ### #",
        "#   # #   #     #",
        "### ### ### ### #",
        "#   #     #   T #",
        "###############E#"
    };
    Map map1;
    map1.loadMap(map1Data, "初级迷宫");
    maps.push_back(map1);
    
    // 地图2 (17x11)
    std::vector<std::string> map2Data = {
        "#################",
        "#S        #     #",
        "# ####### # ### #",
        "#   #   # #   # #",
        "### ### # ### ###",
        "#T    # #     # #",
        "##### # ### # # #",
        "#T    #     #   #",
        "#  ### #### ### #",
        "#    #   T    # #",
        "######E##########"
    };
    Map map2;
    map2.loadMap(map2Data, "高级迷宫");
    maps.push_back(map2);
}

// 开始新游戏
void Game::startNewGame(int mapIndex) {
    currentMapIndex = mapIndex;
    const Map& currentMap = maps[currentMapIndex];
    
    // 初始化玩家位置和生命值
        // 初始化玩家位置和生命值
        // 初始化玩家位置和生命值
    auto startPos = currentMap.getStartPosition();
    player = Player(startPos.first, startPos.second, 100);
    
    
    
    // 开始游戏循环
    gameLoop();
}

// 游戏主循环
void Game::gameLoop() {
    Map currentMap = maps[currentMapIndex]; // 复制当前地图以便修改
    bool gameOver = false;
    bool victory = false;
    
    while (!gameOver) {
        Utils::clearScreen();
        
        // 绘制地图
        currentMap.draw(player.getX(), player.getY());
        
        // 显示玩家状态
        std::cout << "生命值: ";
        int health = player.getHealth();
        int maxHealth = player.getMaxHealth();
        for (int i = 0; i < maxHealth / 10; i++) {
            if (i < health / 10) {
                std::cout << "■"; // 填充的方块表示剩余生命值
            } else {
                std::cout << "□"; // 空心方块表示失去的生命值
            }
        }
        std::cout << " (" << health << "/" << maxHealth << ")" << std::endl;
        
        // 显示操作提示
        std::cout << "使用WASD键移动，Q键退出游戏" << std::endl;
        
        // 检查是否到达终点
        if (currentMap.isEnd(player.getX(), player.getY())) {
            gameOver = true;
            victory = true;
            break;
        }
        
        // 检查是否死亡
        if (!player.isAlive()) {
            gameOver = true;
            victory = false;
            break;
        }
        
        // 获取玩家输入
        char input = 0;
        while (input == 0) {
            input = Utils::getKeyPress();
            Utils::sleepMs(50); // 短暂延迟，降低CPU占用
        }
        
        // 处理退出
        if (input == 'q' || input == 'Q') {
            break;
        }
        
        // 保存当前位置用于碰撞检测
        int oldX = player.getX();
        int oldY = player.getY();
        
        // 移动玩家
        player.move(input, currentMap.getWidth(), currentMap.getHeight());
        
        // 检查新位置是否可移动
        if (!currentMap.isMoveable(player.getX(), player.getY())) {
            // 不可移动，恢复原位
            player.setPosition(oldX, oldY);
        } else {
            // 检查是否踩中陷阱
            int damage = currentMap.checkTrap(player.getX(), player.getY());
            if (damage > 0) {
                player.takeDamage(damage);
                std::cout << "你踩中了陷阱！受到了 " << damage << " 点伤害！" << std::endl;
                Utils::sleepMs(1000); // 暂停一下让玩家看到提示
            }
        }
    }
    
    // 显示游戏结束画面
    showGameOver(victory);
}

// 显示游戏结束画面
void Game::showGameOver(bool isVictory) const {
    Utils::clearScreen();
    
    std::cout << "=================================" << std::endl;
    if (isVictory) {
        std::cout << "          恭喜你胜利了！         " << std::endl;
    } else {
        std::cout << "            游戏结束             " << std::endl;
        std::cout << "           你已经死亡            " << std::endl;
    }
    std::cout << "=================================" << std::endl;
    std::cout << "按任意键返回主菜单..." << std::endl;
    
    // 等待按键
    while (Utils::getKeyPress() == 0) {
        Utils::sleepMs(50);
    }
}
