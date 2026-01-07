#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

const int WIDTH = 20;
const int HEIGHT = 10;

char scene[HEIGHT][WIDTH];
int playerX = 0, playerY = HEIGHT/2;

// 初始化场景
void initScene() {
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            scene[y][x] = ' ';
        }
    }
}

// 绘制场景
void draw() {
    // 清屏（输出25个换行模拟清屏）
    for (int i = 0; i < 25; ++i) cout << endl;
    
    // 绘制顶部边界
    for (int i = 0; i < WIDTH; ++i) cout << "-";
    cout << endl;

    // 绘制游戏区域
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            if (x == playerX && y == playerY) cout << "@";
            else cout << scene[y][x];
        }
        cout << endl;
    }

    // 绘制底部边界
    for (int i = 0; i < WIDTH; ++i) cout << "-";
    cout << endl;
}

// 生成障碍物
void generateObstacle() {
    if (rand() % 4 == 0) {  // 25%生成概率
        scene[rand() % HEIGHT][WIDTH-1] = '|';
    }
}

// 移动障碍物
void moveObstacles() {
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH-1; ++x) {
            scene[y][x] = scene[y][x+1];
        }
        scene[y][WIDTH-1] = ' ';
    }
}

// 碰撞检测与处理
bool checkCollision() {
    if (scene[playerY][playerX] == '|') {
        playerX--;
        if (playerX < 0) return true;
        return checkCollision();
    }
    return false;
}

int main() {
    srand(time(0));
    initScene();

    while (true) {
        draw();
        cout << "输入移动方向 (w/a/s/d): ";

        // 处理输入
        char input;
        cin >> input;


        // 更新玩家位置
        switch (input) {
            case 'w': if (playerY > 0) playerY--; break;
            case 's': if (playerY < HEIGHT-1) playerY++; break;
            case 'a': if (playerX > 0) playerX--; break;
            case 'd': if (playerX < WIDTH-1) playerX++; break;
        }

        // 更新障碍物
        moveObstacles();
        generateObstacle();

        // 碰撞检测
        if (checkCollision()) {
            draw();
            cout << "游戏结束！你被推出道路了！" << endl;
            break;
        }
    }

    return 0;
}