#ifndef PLAYER_H
#define PLAYER_H

class Player {
private:
    int x, y;          // 位置坐标
    int health;        // 生命值
     int maxHealth; // 最大生命值
    
public:
    // 构造函数
    Player(int startX, int startY, int maxHp = 100);
    
    // 获取位置
    int getX() const;
    int getY() const;
    
    // 设置位置
    void setPosition(int newX, int newY);
    
    // 移动函数
    void move(char direction, int mapWidth, int mapHeight);
    
    // 受伤函数
    void takeDamage(int damage);
    
    // 检查是否存活
    bool isAlive() const;
    
    // 获取当前生命值
    int getHealth() const;
    
    // 获取最大生命值
    int getMaxHealth() const;
};

#endif // PLAYER_H
