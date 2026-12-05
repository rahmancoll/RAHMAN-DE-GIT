#include"MapGenerator.h"
#include <queue>
MapGenerator::MapGenerator(int diff ) {
    difficulty = diff;
    row = 25;   
    col = 40;

}
bool MapGenerator::isMapConnect()
{
    //BFS完整代码
    int dir[4][2] = { {-1,0},{0,1},{1,0},{0,-1} };
    std::vector<std::vector<bool>>visited(row, std::vector<bool>(col, false));//盒子里面再套一个盒子，生成一张二维地图，每一个都标记false
    std::queue<Point>q;
    Point startPt;
    startPt.x = mouseStart.x;
    startPt.y= mouseStart.y;
    q.push(startPt);
    visited[startPt.y][startPt.x] = true;
    while (!q.empty()) {
        Point cur = q.front();
        q.pop();
        for (int i = 0; i < 4; i++){
            int nx = cur.x + dir[i][0];
            int ny = cur.y + dir[i][1];
            if (nx >= 0 && nx < col && ny >= 0 && ny < row) {
                if (grid[ny][nx] != '#' && grid[ny][nx] != '*' && !visited[ny][nx]) {
                    visited[ny][nx] = true;
                    Point nextPt;
                    nextPt.x = nx;
                    nextPt.y = ny;
                    q.push(nextPt);

                }


            }

            }

    }
    // BFS扩散全部完成，现在扫描全部奶酪
    for (int y = 0; y < row; y++)
    {
        for (int x = 0; x < col; x++)
        {
            if (grid[y][x] == '@' && !visited[y][x])
            {
                //发现奶酪，但是访问不到 → 地图无效
                return false;
            }
        }
    }
    // ==========================================================

    //所有奶酪都可达
    return true;
}


std::vector<std::vector<char>>& MapGenerator::getGrid() { 
	return grid;
}
std::vector<Cheese*>& MapGenerator::getcheese() {
	return cheese; 
}
Point MapGenerator::getMouseStart() const
{ 
	return mouseStart; 
}
void MapGenerator::setDifficulty(int d)
{
    //限制范围，防止传入离谱数字
  if (d < 1) d = 1;
    if (d > 3) d = 3;
    difficulty = d;
}
void MapGenerator::generate() {
    do {
        // 固定墙体数量，不随难度线性增加；难度通过陷阱数量和奶酪数量体现
        int wall_count = 60; // 固定生成 60 个内墙点

        //四周安装围墙
        grid.assign(row, std::vector<char>(col, ' '));
        for (int x = 0; x < col; x++) {
            grid[0][x] = '#';
        }
        for (int x = 0; x < col; x++) {
            grid[row - 1][x] = '#';

        }
        for (int y = 0; y < row; y++) {
            grid[y][0] = '#';
            grid[y][col - 1] = '#';
        }
        //内部随机生成围墙
        for (int i = 0; i < wall_count; i++)
        {
            int x = randomInt(1, col - 2);
            int y = randomInt(1, row - 2);
            if (grid[y][x] == ' ') {
                grid[y][x] = '#';
            }
        }
        //内部随机生成奶酪
        int cheeseCount = 20 - difficulty * 3;
        
        for (int i = 0; i < cheeseCount; i++)
        {
            int x = randomInt(1, col - 2);
            int y = randomInt(1, row - 2);
            if (grid[y][x] == ' ') {
                grid[y][x] = '@';
            }
        }
        //内部随机生成陷阱, 使陷阱数量随难度更明显地增加
        int trapCount = 5 + difficulty * 10;

        for (int i = 0; i < trapCount; i++)
        {
            int x = randomInt(1, col - 2);
            int y = randomInt(1, row - 2);
            if (grid[y][x] == ' ') {
                grid[y][x] = '*';
            }
        }

        //老鼠的出生点
        for (;;)
        {
            int sx = randomInt(1, col - 2);
            int sy = randomInt(1, row - 2);
            // 必须是空白空地，不能出现在墙/奶酪/陷阱上面
            if (grid[sy][sx] == ' ')
            {
                mouseStart.x = sx;
                mouseStart.y = sy;
                grid[sy][sx] = 'M';
                break;
            }
        }
    } while (!isMapConnect());
    
}
