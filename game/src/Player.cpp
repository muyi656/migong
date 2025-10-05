#include "../include/Player.h"

// 构造函数
Player::Player(int startX, int startY, int maxHp) 
    : x(startX), y(startY), maxHealth(maxHp), health(maxHp) {}

// 获取X坐标
int Player::getX() const {
    return x;
}

// 获取Y坐标
int Player::getY() const {
    return y;
}

// 设置位置
void Player::setPosition(int newX, int newY) {
    x = newX;
    y = newY;
}

// 移动函数
void Player::move(char direction, int mapWidth, int mapHeight) {
    switch (direction) {
        case 'w': case 'W':
            if (y > 0) y--;
            break;
        case 's': case 'S':
            if (y < mapHeight - 1) y++;
            break;
        case 'a': case 'A':
            if (x > 0) x--;
            break;
        case 'd': case 'D':
            if (x < mapWidth - 1) x++;
            break;
    }
}

// 受伤函数
void Player::takeDamage(int damage) {
    health -= damage;
    if (health < 0) health = 0;
}

// 检查是否存活
bool Player::isAlive() const {
    return health > 0;
}

// 获取当前生命值
int Player::getHealth() const {
    return health;
}

// 获取最大生命值
int Player::getMaxHealth() const {
    return maxHealth;
}
