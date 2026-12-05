#pragma once
#include<windows.h>
#include<iostream>
struct Point;
struct  Point {
	int x;
	int y;
	Point(int x = 0, int y = 0);
	bool  operator==(const Point& other) const;
};
//===========随机数==============
int randomInt(int min, int max);

// ========== 坐标转换（逻辑坐标 ↔ 像素坐标） ==========
int gridToPixelX(int col);
int gridToPixelY(int row);
Point pixelToGrid(int px, int py);