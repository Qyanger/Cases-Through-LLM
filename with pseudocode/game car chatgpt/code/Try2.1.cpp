#include <iostream>
#include <cstdlib>
#include <ctime>
#include <vector>

using namespace std;

const int ROWS = 10;   // 游戏区域行数
const int COLS = 20;   // 游戏区域列数
char GAME_AREA[ROWS][COLS]; // 游戏区域矩阵
int carRow = 0, carCol = 0; // 小车初始位置

// 随机生成障碍物（在右侧）
void randomGenerateObstacle() {
    int randRow = rand() % ROWS;  // 随机行
    GAME_AREA[randRow][COLS - 1] = '|';  // 在右侧列生成障碍物
}

// 游戏初始化
void initializeGameArea() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            GAME_AREA[i][j] = ' '; // 初始化为空格
        }
    }
    carRow = 0;  // 小车行初始位置
    carCol = 0;  // 小车列初始位置
    GAME_AREA[carRow][carCol] = 'C';
    randomGenerateObstacle();  // 随机生成障碍物
}

// 更新障碍物位置（所有障碍物向左移动一格，并删除到达最左端的障碍物）
void updateObstacles() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 1; j < COLS; j++) {  // 从第1列开始检查
            if (GAME_AREA[i][j] == '|') {
                if (j == 0) {
                    GAME_AREA[i][j] = ' ';  // 删除最左端的障碍物
                } else {
                    GAME_AREA[i][j - 1] = '|';  // 向左移动障碍物
                    GAME_AREA[i][j] = ' ';  // 清除原位置
                }
            }
        }
    }
}

// 打印游戏区域
void printGameArea() {
    cout << "++++++++++++++++++++" << endl;
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            cout << GAME_AREA[i][j];
        }
        cout << endl;
    }
    cout << "++++++++++++++++++++" << endl;
}

// 判断小车是否离开左侧界面
void checkGameOver() {
    if (carCol < 0) {
        cout << "游戏结束，您输了！" << endl;
        exit(0);  // 退出游戏
    }
}

// 小车向上移动
void carMoveUp() {
    if (carRow > 0) {  // 小车不出界
        if (carCol < COLS - 1 && GAME_AREA[carRow - 1][carCol + 1] != '|') {
            carRow--;  // 小车向上移动
        } else if (carCol < COLS - 1 && GAME_AREA[carRow - 1][carCol + 1] == '|') {
            if (GAME_AREA[carRow][carCol + 1] != '|') {
                carCol--;  // 小车被推向左边
            }
        }
    }
}

// 小车向下移动
void carMoveDown() {
    if (carRow < ROWS - 1) {  // 小车不出界
        if (carCol < COLS - 1 && GAME_AREA[carRow + 1][carCol + 1] != '|') {
            carRow++;  // 小车向下移动
        } else if (carCol < COLS - 1 && GAME_AREA[carRow + 1][carCol + 1] == '|') {
            if (GAME_AREA[carRow][carCol + 1] != '|') {
                carCol--;  // 小车被推向左边
            }
        }
    }
}

// 小车向左移动
void carMoveLeft() {
    carCol--;  // 小车左移
}

// 小车向右移动
void carMoveRight() {
    if (carCol < COLS - 1 && GAME_AREA[carRow][carCol + 1] != '|') {
        carCol++;  // 小车可以正常向右移动
    } else if (carCol < COLS - 1 && GAME_AREA[carRow][carCol + 1] == '|') {
        if (GAME_AREA[carRow][carCol + 1] == '|') {
            carCol--;  // 情景1：如果右边被障碍物占据，小车保持原地，障碍物占领位置
        }
    }
}

int main() {
    srand(time(0));  // 随机种子
    initializeGameArea();  // 初始化游戏区域

    while (true) {
        randomGenerateObstacle();  // 随机生成障碍物
        printGameArea();  // 打印游戏区域

        // 获取玩家输入
        char input;
        cin >> input;

        // 清除小车的旧位置
        GAME_AREA[carRow][carCol] = ' ';

        // 根据玩家输入控制小车移动
        if (input == 'w') {
            carMoveUp();
        } else if (input == 'a') {
            carMoveLeft();
        } else if (input == 's') {
            carMoveDown();
        } else if (input == 'd') {
            carMoveRight();
        }

        // 更新障碍物位置
        updateObstacles();

        // 判断小车是否离开左侧界面
        checkGameOver();

        // 在循环最后更新小车在游戏区域中的位置
        GAME_AREA[carRow][carCol] = 'C';
    }

    return 0;
}
