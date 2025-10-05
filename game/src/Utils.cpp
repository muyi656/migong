#include "../include/Utils.h"
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <thread>
#include <chrono>
#include <cstdio>

namespace Utils {
    // 清屏函数，使用ANSI转义序列
    void clearScreen() {
        printf("\033[H\033[J");
    }
    
    // 非阻塞获取键盘输入
    char getKeyPress() {
        struct termios oldt, newt;
        int ch;
        int oldf;
        
        // 获取终端设置
        tcgetattr(STDIN_FILENO, &oldt);
        newt = oldt;
        
        // 禁用回显和规范模式
        newt.c_lflag &= ~(ICANON | ECHO);
        tcsetattr(STDIN_FILENO, TCSANOW, &newt);
        
        // 设置非阻塞模式
        oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
        fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
        
        // 读取字符
        ch = getchar();
        
        // 恢复终端设置
        tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
        fcntl(STDIN_FILENO, F_SETFL, oldf);
        
        // 如果有字符可读，返回它
        if(ch != EOF) {
            return (char)ch;
        }
        
        return 0;
    }
    
    // 等待指定毫秒数
    void sleepMs(int milliseconds) {
        std::this_thread::sleep_for(std::chrono::milliseconds(milliseconds));
    }
}
