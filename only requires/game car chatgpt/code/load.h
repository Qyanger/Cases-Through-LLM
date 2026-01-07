#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <unistd.h>  // usleep()
using namespace std;

// 游戏配置类
class GameConfig {
    public:
        int bestScore = 0;  // 最佳坚持步数
        char carChar = 'C';  // 小车字符
        char obstacleChar = 'X';  // 障碍字符
        string bgmPath = "";  // BGM 路径
    
        // 从配置文件中读取数据
        void load(const string& filename) {
            ifstream configFile(filename);
            string line;
            
            if (!configFile.is_open()) {
                cerr << "无法打开配置文件!" << endl;
                return;
            }
    
            while (getline(configFile, line)) {
                stringstream ss(line);
                if (line.find("#最佳坚持步数") != string::npos) {
                    getline(configFile, line);  // 读取步数
                    bestScore = stoi(line);
                } 
                else if (line.find("#小汽车") != string::npos) {
                    getline(configFile, line);  // 读取小车字符
                    carChar = line[0];
                }
                else if (line.find("#障碍字符") != string::npos) {
                    getline(configFile, line);  // 读取障碍字符
                    obstacleChar = line[0];
                }
                else if (line.find("#BGM") != string::npos) {
                    getline(configFile, line);  // 读取BGM路径
                    bgmPath = line;
                }
            }
            configFile.close();
        }
    };