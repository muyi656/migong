#include "../include/Map.h"
#include <iostream>
#include "../include/Utils.h"

// 加载地图数据
bool Map::loadMap(const std::vector<std::string>& mapData, const std::string& mapName) {
    if (mapData.empty()) return false;
    
    name = mapName;
    grid.clear();
    traps.clear();
    
    // 解析地图数据
    for (size_t y = 0; y < mapData.size(); y++) {
        std::vector<char> row;
        std::vector<bool> trapRow;
        
        for (size_t x = 0; x < mapData[y].size(); x++) {
            char c = mapData[y][x];
            row.push_back(c);
            
            // 检查是否是起点
            if (c == 'S') {
                startX = x;
                startY = y;
                trapRow.push_back(false);
            }
            // 检查是否是终点
            else if (c == 'E') {
                endX = x;
                endY = y;
                trapRow.push_back(false);
            }
            // 检查是否是陷阱
            else if (c == 'T') {
                trapRow.push_back(true);
            }
            // 其他情况
            else {
                trapRow.push_back(false);
            }
        }
        
        grid.push_back(row);
        traps.push_back(trapRow);
    }
    
    return true;
}

// 绘制地图，包含玩家位置
void Map::draw(int playerX, int playerY) const {
    // 打印地图顶部边框
    std::cout << "+";
    for (int x = 0; x < getWidth(); x++) {
        std::cout << "-";
    }
    std::cout << "+" << std::endl;
    
    // 打印地图内容
    for (int y = 0; y < getHeight(); y++) {
        std::cout << "|";
        for (int x = 0; x < getWidth(); x++) {
            // 玩家位置
            if (x == playerX && y == playerY) {
                std::cout << "P";
            }
            // 陷阱位置（如果还存在）
            else if (traps[y][x]) {
                std::cout << "T";
            }
            // 其他地图元素
            else {
                std::cout << grid[y][x];
            }
        }
        std::cout << "|" << std::endl;
    }
    
    // 打印地图底部边框
    std::cout << "+";
    for (int x = 0; x < getWidth(); x++) {
        std::cout << "-";
    }
    std::cout << "+" << std::endl;
}

// 检查指定位置是否可以移动
bool Map::isMoveable(int x, int y) const {
    // 检查是否在地图范围内
    if (x < 0 || x >= getWidth() || y < 0 || y >= getHeight()) {
        return false;
    }
    
    // 墙壁不能通过
    return grid[y][x] != '#';
}

// 检查指定位置是否是终点
bool Map::isEnd(int x, int y) const {
    return x == endX && y == endY;
}

// 检查并处理陷阱
int Map::checkTrap(int x, int y) {
    if (traps[y][x]) {
        traps[y][x] = false; // 陷阱消失
        return trapDamage;   // 返回伤害值
    }
    return 0;
}

// 获取地图宽度
int Map::getWidth() const {
    return grid.empty() ? 0 : grid[0].size();
}

// 获取地图高度
int Map::getHeight() const {
    return grid.size();
}

// 获取起点位置
std::pair<int, int> Map::getStartPosition() const {
    return std::make_pair(startX, startY);
}

// 获取地图名称
std::string Map::getName() const {
    return name;
}
