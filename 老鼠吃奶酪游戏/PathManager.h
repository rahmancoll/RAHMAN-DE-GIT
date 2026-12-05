#pragma once
#include <list>      // 双向链表，用于存储历史路径
#include <vector>    // 用于返回最短路径
#include "Utils.h"   // Point 结构体

// 前置声明 Cheese 类，避免循环包含
class Cheese;

class PathManager {
private:
    // 用 std::list 存储老鼠走过的所有坐标（双向链表）
    std::list<Point> history;

public:
    PathManager();

    // 添加一个点（每次移动后调用）
    void addPoint(int x, int y);

    // 清空路径（新关卡开始时调用）
    void clear();

    // 绘制历史路径（绿色小圆点）
    void drawHistory();

    // 计算最短路径：从 (startX, startY) 到最近的未收集奶酪
    // 返回路径点集（不含起点，含终点），如果找不到则返回空向量
    std::vector<Point> getShortestPath(
        int startX, int startY,
        const std::vector<std::vector<char>>& grid,
        const std::vector<Cheese>& cheeses
    );

    // 计算吃完所有奶酪的完整路径（贪心策略：每次找最近的未收集奶酪，依次拼接）
    // 路径自动绕开墙壁和陷阱，返回所有路径点的合并结果
    std::vector<Point> getFullPath(
        int startX, int startY,
        const std::vector<std::vector<char>>& grid,
        const std::vector<Cheese>& cheeses
    );
};