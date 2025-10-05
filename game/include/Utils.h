#ifndef UTILS_H
#define UTILS_H

#include <string>

namespace Utils {
    // 清屏函数
    void clearScreen();
    
    // 非阻塞获取键盘输入
    char getKeyPress();
    
    // 等待指定毫秒数
    void sleepMs(int milliseconds);
}

#endif // UTILS_H
