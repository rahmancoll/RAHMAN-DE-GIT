#pragma once
#include <graphics.h>

#define CELL_SIZE 24

//====基础常量 ====
const int WINDOW_WIDTH = 1200;
const int WINDOW_HEIGHT = 900;

const int BLOCK_SIZE = 30;//一个格子为30*30的像素点

const int MAP_OFFSET_X = 0;
const int MAP_OFFSET_Y = 70;

//====派生计算常量，放原始常量的下面！！！====
const int COL_COUNT = (WINDOW_WIDTH - 2 * MAP_OFFSET_X) / BLOCK_SIZE;
const int ROW_COUNT = (WINDOW_HEIGHT - MAP_OFFSET_Y - 20) / BLOCK_SIZE;

//====颜色定义====
#define COLOR_BG RGB(30, 30, 45)      //背景色(深蓝灰)
#define COLOR_WALL RGB(100, 100, 110) //墙壁灰
#define COLOR_TRAP RGB(220, 40, 40)    //陷阱红
#define COLOR_CHEESE RGB(255,215,0)   //奶酪金
#define COLOR_MOUSE RGB(255, 200, 50)  //老鼠黄
#define COLOR_PATH RGB(50, 220, 50)    //路径绿
#define COLOR_SHORTEST RGB(200, 50,255)//最短路径紫
#define COLOR_TEXT RGB(255, 255, 255) //白色文字
