#include "PathManager.h"
#include "Cheese.h"          // 需要 Cheese 的 iscollected() 和 getPos()
#include "Config.h"          // 颜色定义、格子大小
#include <graphics.h>        // EasyX 绘图
#include <queue>             // BFS 需要队列
#include <algorithm>         // reverse 函数

// 构造函数：不需要额外初始化
PathManager::PathManager() {}

// 添加坐标到历史路径
void PathManager::addPoint(int x, int y) {
    history.push_back(Point(x, y));
    // 限制链表长度，防止无限增长（比如玩家绕圈）
    if (history.size() > 1000) {
        history.pop_front(); // 移除最旧的点
    }
}

// 清空历史
void PathManager::clear() {
    history.clear();
}

// 绘制历史路径（在 render 中调用）
void PathManager::drawHistory() {
    // 设置颜色为绿色（Config.h 中定义的 COLOR_PATH）
    setfillcolor(COLOR_PATH);
    // 遍历链表中的每个点
    for (const auto& p : history) {
        // 计算格子的中心像素坐标
        int px = gridToPixelX(p.x) + BLOCK_SIZE / 2;
        int py = gridToPixelY(p.y) + BLOCK_SIZE / 2;
        // 画一个小圆点（半径 4）
        fillcircle(px, py, 4);
    }
}

// ========== 核心：BFS 求最短路径 ==========
std::vector<Point> PathManager::getShortestPath(
    int startX, int startY,
    const std::vector<std::vector<char>>& grid,
    const std::vector<Cheese>& cheeses)
{
    int rows = (int)grid.size();
    if (rows == 0) return {};   // 地图为空
    int cols = (int)grid[0].size();

    // visited 标记是否访问过，parent 记录每个格子是从哪里来的
    std::vector<std::vector<bool>> visited(rows, std::vector<bool>(cols, false));
    std::vector<std::vector<Point>> parent(rows, std::vector<Point>(cols, Point(-1, -1)));

    // BFS 队列
    std::queue<Point> q;
    q.push(Point(startX, startY));
    visited[startY][startX] = true;   // 注意：grid[行][列]，所以 visited[行][列]

    // 四个方向：上下左右（行偏移 dy，列偏移 dx）
    int dy[4] = { -1, 1, 0, 0 };
    int dx[4] = { 0, 0, -1, 1 };

    //主循环
    while (!q.empty()) {
        Point cur = q.front();
        q.pop();

        // --- 检查当前点是否位于某个未收集的奶酪上 ---
        for (const auto& c : cheeses) {
            if (!c.iscollected() && c.getPos() == cur) {
                // 找到了！回溯构建路径
                std::vector<Point> path;
                Point p = cur;
                // 从终点开始，沿着 parent 回溯到起点
                while (!(p.x == startX && p.y == startY)) {
                    path.push_back(p);
                    p = parent[p.y][p.x];
                    // 安全保护：如果 parent 无效，跳出
                    if (p.x == -1 && p.y == -1) break;
                }
                // 回溯得到的是从终点到起点的顺序，反转一下
                std::reverse(path.begin(), path.end());
                return path;
            }
        }

        // --- 扩展四个方向 ---
        for (int i = 0; i < 4; ++i) {
            int ny = cur.y + dy[i];
            int nx = cur.x + dx[i];
            // 边界检查
            if (ny < 0 || ny >= rows || nx < 0 || nx >= cols) continue;
            // 已访问、撞墙或踩陷阱（陷阱不可通行）
            if (visited[ny][nx] || grid[ny][nx] == '#' || grid[ny][nx] == '*') continue;
            // 标记访问，记录父节点，入队
            visited[ny][nx] = true;
            parent[ny][nx] = cur;
            q.push(Point(nx, ny));
        }
    }

    // 队列空了还没找到任何可达奶酪，返回空路径
    return {};
}


// ========== 吃完所有奶酪的完整路径（贪心策略） ==========
std::vector<Point> PathManager::getFullPath(
    int startX, int startY,
    const std::vector<std::vector<char>>& grid,
    const std::vector<Cheese>& cheeses)
{
    std::vector<Point> fullPath;       // 最终合并的完整路径
    std::vector<bool> eaten(cheeses.size(), false);  // 标记哪些奶酪已在路径中
    int curX = startX;
    int curY = startY;

    // 统计未收集的奶酪数量
    int remaining = 0;
    for (const auto& c : cheeses) {
        if (!c.iscollected()) remaining++;
    }

    while (remaining > 0) {
        // 构造目标列表：未收集且尚未加入路径的奶酪
        std::vector<Cheese> targets;
        for (size_t i = 0; i < cheeses.size(); i++) {
            if (!cheeses[i].iscollected() && !eaten[i]) {
                targets.push_back(cheeses[i]);
            }
        }
        if (targets.empty()) break;

        // 从当前位置 BFS 找最近的奶酪
        auto segment = getShortestPath(curX, curY, grid, targets);
        if (segment.empty()) break;  // 找不到可达奶酪，终止

        // 将这段路径加入完整路径
        for (const auto& p : segment) {
            fullPath.push_back(p);
        }

        // 找到到达的奶酪，标记为已加入路径
        Point endPt = segment.back();
        for (size_t i = 0; i < cheeses.size(); i++) {
            if (!eaten[i] && cheeses[i].getPos() == endPt) {
                eaten[i] = true;
                remaining--;
                break;
            }
        }

        // 从该奶酪位置继续找下一个
        curX = endPt.x;
        curY = endPt.y;
    }

    return fullPath;
}
     