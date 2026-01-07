#include <iostream>
#include <vector>
#include <ctime>
#include <cstdlib>

using namespace std;

const int ROWS = 8;
const int COLS = 20;
const char PLAYER = 'C';
const char OBSTACLE = '|';
const int SPAWN_RATE = 30;

char grid[ROWS][COLS];
int player_row = ROWS/2;
int player_col = COLS/2;
vector<pair<int, int>> obstacles;

void clearScreen() {
    cout << "\033[2J\033[1;1H";
}

void initialize() {
    for(int i=0; i<ROWS; i++)
        for(int j=0; j<COLS; j++)
            grid[i][j] = ' ';
    
    grid[player_row][player_col] = PLAYER;
    srand(time(NULL));
}

void drawGame() {
    cout << endl;
    cout << "+";
    for(int j=0; j<COLS; j++) cout << "-";
    cout << "+\n";

    for(int i=0; i<ROWS; i++) {
        cout << "|";
        for(int j=0; j<COLS; j++) {
            cout << grid[i][j];
        }
        cout << "|\n";
    }

    cout << "+";
    for(int j=0; j<COLS; j++) cout << "-";
    cout << "+\n";
}

void processObstacleMovement() {
    // 阶段1: 处理玩家连接的障碍链
    int chain_length = 0;
    while (player_col + chain_length + 1 < COLS &&
           grid[player_row][player_col + chain_length + 1] == OBSTACLE) {
        chain_length++;
    }

    // 执行整体左移
    if (chain_length > 0) {
        if (player_col > 0) {
            // 保存链数据并移动
            for(int i = chain_length; i >= 0; i--) {
                int src_col = player_col + i;
                int dst_col = src_col - 1;
                
                grid[player_row][dst_col] = grid[player_row][src_col];
                grid[player_row][src_col] = ' ';
            }
            player_col--;
        } else {
            // 触发边界推出
            player_col = -1;
            return;
        }
    }

    // 阶段2: 处理其他障碍物并回收越界障碍
    vector<pair<int, int>> new_obstacles;
    for(int r=0; r<ROWS; r++) {
        for(int c=0; c<COLS; c++) {
            if(grid[r][c] == OBSTACLE) {
                // 跳过已处理的障碍链
                if(r == player_row && c >= player_col && c <= player_col + chain_length)
                    continue;

                // 执行左移
                if(c > 0) {
                    if(grid[r][c-1] == ' ') {
                        grid[r][c-1] = OBSTACLE;
                        grid[r][c] = ' ';
                        new_obstacles.emplace_back(r, c-1);
                    } else {
                        new_obstacles.emplace_back(r, c);
                    }
                }
                // 到达最左端后移除
                else if(c == 0) {
                    grid[r][c] = ' ';
                }
            }
        }
    }
    obstacles = new_obstacles;
}

void spawnObstacle() {
    if(rand()%100 < SPAWN_RATE) {
        int r = rand()%ROWS;
        if(grid[r][COLS-1] == ' ') {
            grid[r][COLS-1] = OBSTACLE;
            obstacles.emplace_back(r, COLS-1);
        }
    }
}

bool checkGameOver() {
    // 唯一结束条件：玩家被推出左边界
    return player_col < 0;
}

int main() {
    initialize();
    char input;
    
    while(true) {
        drawGame();
        cout << "控制 (W/A/S/D/Q): ";
        cin >> input;
        input = tolower(input);
        
        if(input == 'q') break;
        
        // 保存旧位置
        int old_row = player_row;
        int old_col = player_col;
        
        // 处理玩家移动
        switch(input) {
            case 'w': player_row = max(0, player_row-1); break;
            case 's': player_row = min(ROWS-1, player_row+1); break;
            case 'a': player_col = max(0, player_col-1); break;
            case 'd': player_col = min(COLS-1, player_col+1); break;
            default: continue;
        }
        
        // 清除旧位置
        grid[old_row][old_col] = ' ';
        
        // 处理障碍物系统
        processObstacleMovement();
        spawnObstacle();
        
        // 更新玩家位置
        grid[player_row][player_col] = PLAYER;
        
        // 结束检测
        if(checkGameOver()) {
            drawGame();
            cout << "游戏结束！小汽车被推出道路！" << endl;
            break;
        }
    }
    
    return 0;
}