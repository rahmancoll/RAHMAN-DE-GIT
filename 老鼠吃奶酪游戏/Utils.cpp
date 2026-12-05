#include<iostream>
#include"Config.h"
#include"Utils.h"
Point::Point(int _x, int _y) : x(_x), y(_y) {}
//比较位置，位置相同的返回
bool  Point::operator==(const Point& other) const
{
	return (x == other.x && y == other.y);
}

int gridToPixelX (int col){
	// 屏幕上的 x = 左边距 + (列号 * 格子大小)
	// 比如第0列，x = 10 + 0*30 = 10
	// 比如第1列，x = 10 + 1*30 = 40
	 return MAP_OFFSET_X + col * BLOCK_SIZE;
}
int gridToPixelY (int row){

	// 屏幕上的 y = 上边距 + (行号 * 格子大小)
   // 比如第0行，y = 80 + 0*30 = 80
   // 比如第1行，y = 80 + 1*30 = 110
	return MAP_OFFSET_Y + row * BLOCK_SIZE;
}
int randomInt(int min, int max)
{
	// rand() % (max - min + 1) 能得到 0 到 (max-min)
   // 再加上 min，就得到了 min 到 max
	return rand() % (max - min+1) + min;
}