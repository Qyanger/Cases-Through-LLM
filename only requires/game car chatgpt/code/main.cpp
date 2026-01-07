#include "load.h"
#include <iostream>
#include <cstdlib>  // 用于 rand() 和 srand()
#include <ctime>    // 用于 time()

using namespace std;

const int width = 20;   // 屏幕宽度
const int height = 5;   // 屏幕高度
int carX = 0, carY = 0; // 小车初始化位置在左上角
bool gameOver = false;  // 游戏是否结束

char gameArea[height][width];  // 游戏区域，存储每个位置的字符

// 随机生成障碍物
void generateObstacles(int num) {
    // 清空障碍物位置
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            if (gameArea[y][x] == 'X') {
                gameArea[y][x] = ' ';  // 清除障碍物
            }
        }
    }

    // 生成障碍物
    for (int i = 0; i < num; ++i) {
        int y = rand() % height;  // 随机生成 y 坐标
        gameArea[y][width - 1] = 'X';  // 障碍物的 x 坐标固定为最右侧
    }
}

// 初始化游戏区域
void initializeGameArea() {
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            gameArea[y][x] = ' ';  // 默认空白区域
        }
    }
    gameArea[carY][carX] = 'C';  // 小车初始化在左上角
}

// 清空屏幕
void clearScreen() {
    cout << "\033[2J\033[1;1H";  // 清空屏幕并将光标移到左上角
}

// 绘制游戏界面
void draw(const GameConfig& config) {
    clearScreen();  // 清空屏幕并重绘

    // 打印游戏边界
    for (int i = 0; i < width + 2; i++) cout << "-";
    cout << endl;

    // 打印屏幕内容
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            if (gameArea[y][x] == 'C') {
                cout << config.carChar;  // 显示小车字符
            } else if (gameArea[y][x] == 'X') {
                cout << config.obstacleChar;  // 显示障碍字符
            } else {
                cout << " ";  // 空格代表空白区域
            }
        }
        cout << "|" << endl;
    }

    for (int i = 0; i < width + 2; i++) cout << "-";
    cout << endl;
}


// 更新小车的游戏区域
void updateGameArea() {
    // 先将小车的当前位置清空
    gameArea[carY][carX] = ' ';

    // 再更新到新的位置
    gameArea[carY][carX] = 'C';
}

// 获取键盘输入（每次输入后更新一次屏幕）
void input() {
    char current;
    while (true) {
        cout << "请输入控制命令(w:上, s:下, a:左, d:右, q:退出): ";
        cin >> current;

        if (current == 'w' && carY > 0) {
            carY--;  // 上
            break;
        }
        if (current == 's' && carY < height - 1) {
            carY++;  // 下
            break;
        }
        if (current == 'a' && carX > 0) {
            carX--;  // 左
            break;
        }
        if (current == 'd' && carX < width - 1) {
            carX++;  // 右
            break;
        }
        if (current == 'q') {
            gameOver = true;  // 按 'q' 退出游戏
            break;
        }

        // 如果输入无效，提示用户重新输入
        cout << "无效输入，请重新输入!" << endl;
    }

    // 更新小车位置
    updateGameArea();  // 更新小车位置到新的坐标
}

// 游戏逻辑
void logic() {
    // 所有障碍物向左移动
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            if (gameArea[y][x] == 'X' && x > 0) {
                gameArea[y][x - 1] = 'X';  // 将障碍物向左移动一格
                gameArea[y][x] = ' ';  // 清空原位置
            }
        }
    }

    // 如果小车被障碍物带到最左边并离开屏幕，则判输
    if (gameArea[carY][carX - 1] == 'X' && carX == 1) {
        gameOver = true;
    }

    // 如果障碍物移出屏幕左侧，则重新生成
    for (int y = 0; y < height; y++) {
        if (gameArea[y][0] == 'X') {
            gameArea[y][0] = ' ';  // 清空最左侧的障碍物
        }
    }
}

// 主程序
int main() {
    GameConfig config;
    config.load("load.txt");  // 加载配置文件

    srand(time(0));  // 用当前时间作为随机数种子

    // 初始化游戏区域
    initializeGameArea();
    draw(config);  // 打印初始化界面

    // 生成 3 个障碍物
    generateObstacles(3);

    while (!gameOver) {
        input();  // 获取用户输入
        logic();  // 更新游戏逻辑
        draw(config);  // 绘制屏幕
    }

    cout << "Game Over!" << endl;
    return 0;
}
