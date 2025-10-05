#ifndef MAP_H
#define MAP_H

#include <vector>
#include <string>
#include <utility> // 用于std::pair

class Map {
private:
    std::vector<std::vector<char>> grid;  // 地图网格
    std::vector<std::vector<bool>> traps; // 陷阱位置标记
    std::string name;                     // 地图名称
    int startX, startY;                   // 起点位置
    int endX, endY;                       // 终点位置
    const int trapDamage = 20;            // 陷阱伤害值
    
public:
    // 构造函数
    Map() : startX(0), startY(0), endX(0), endY(0) {}
    
    // 加载地图数据
    bool loadMap(const std::vector<std::string>& mapData, const std::string& mapName);
    
    // 绘制地图，包含玩家位置
    void draw(int playerX, int playerY) const;
    
    // 检查指定位置是否可以移动
    bool isMoveable(int x, int y) const;
    
    // 检查指定位置是否是终点
    bool isEnd(int x, int y) const;
    
    // 检查并处理陷阱
    int checkTrap(int x, int y);
    
    // 获取地图宽度
    int getWidth() const;
    
    // 获取地图高度
    int getHeight() const;
    
    // 获取起点位置
    std::pair<int, int> getStartPosition() const;
    
    // 获取地图名称
    std::string getName() const;
};

#endif // MAP_H
