#pragma once
#include<vector>
#include"Mouse.h"
#include"Obstacle.h"
#include"Trap.h"
#include"Cheese.h"
#include"MapGenerator.h"
#include"UIRenderer.h"
#include "PathManager.h"
class GameEngine {
private:
    PathManager path;          // 路径管理对象
    bool showShortest;         // 是否显示最短路径（按 Q 切换）
    int score;
    
    int level;
    void checkTrap();
    void checkEatCheese();//√
    void checkGameover();
    /// @brief 将字符二维地图解析，创建老鼠、奶酪、障碍物、陷阱对象，游戏启动仅执行一次
    void parseMapToObjects();//√

    /// @brief 处理键盘输入，读取上下左右按键，设置老鼠移动方向
    void handleInput();//√

    /// @brief 游戏逻辑更新：老鼠移动、碰撞检测、吃奶酪加分、踩陷阱、判断胜利，每一帧执行
    void update();

    /// @brief 渲染绘制，绘制背景、所有游戏物体、分数，只绘图，不修改游戏数据，每一帧执行
    void render();//√

    /// @brief 检查是否全部奶酪被吃完，返回true代表游戏胜利，只做判断不修改成员变量
    MapGenerator mapGen;                //地图生成器对象
    Mouse* mouse;                       //老鼠指针
    std::vector<Cheese> cheese;        //奶酪数组
    std::vector<Obstacle> obstacle;    //障碍物墙数组
    std::vector<Trap> trap;            //陷阱数组

                          
    bool isGameOver;  //游戏结束标记
    bool manualExit;  //玩家手动退出标记（按Esc结束游戏）
    bool canMove(Point p);
    UIRender ui;
public:
    GameEngine(); //无参默认构造函数声明

    GameEngine(int diff);   //构造函数 声明
    ~GameEngine();          //析构函数 声明
    void run();             //对外接口 声明


};
