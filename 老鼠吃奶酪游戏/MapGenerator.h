#pragma once
#include "Utils.h"
#include<vector>
#include"Obstacle.h"
#include"Trap.h"
#include"Cheese.h"
using namespace std;
class MapGenerator {
private:
	bool isMapConnect();
	int row;
	int col;
	int difficulty;
	std::vector<std::vector<char>> grid;//创造地图，二维逻辑地图
	std::vector<Obstacle*>obstacle;//存放墙体
	std::vector<Trap*>trap;//存放陷阱
	std::vector<Cheese*>cheese;//存放奶酪
	Point mouseStart ;                 // 老鼠初始位置
public:
	Point getMouseStart()const;
	MapGenerator(int diff = 1);
	void setDifficulty(int d); // 设置游戏难度
	void generate();                     // 核心生成逻辑
	           // 连通性检测
	// Getter（返回引用，避免拷贝大对象）
	std::vector<std::vector<char>>& getGrid();//不写&会复制整个盒子，地图大的时候会运行很慢
	std::vector<Cheese*>& getcheese();
	};