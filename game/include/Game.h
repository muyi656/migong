#ifndef GAME_H
#define GAME_H

#include <vector>
#include "Map.h"
#include "Player.h"

class Game {
private:
    std::vector<Map> maps;       // 所有地图
    int currentMapIndex;         // 当前地图索引
    Player player;               // 玩家对象
    bool isRunning;              // 游戏是否运行
    
    // 显示主菜单并获取选择
    int showMainMenu() const;
    
    // 显示地图选择菜单并获取选择
    int showMapSelection() const;
    
    // 加载所有地图
    void loadAllMaps();
    
    // 游戏主循环
    void gameLoop();
    
    // 显示游戏结束画面
    void showGameOver(bool isVictory) const;
    
public:
    // 构造函数
    Game();
    
    // 初始化游戏
    void init();
    
    // 运行游戏
    void run();
    
    // 开始新游戏
    void startNewGame(int mapIndex);
};

#endif // GAME_H
