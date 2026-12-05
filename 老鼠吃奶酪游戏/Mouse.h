#pragma once
#include"Gameobject.h"
class Mouse :public GameObject{
private:
	int lives;//生命值
	int score;//分数
	int level;//关卡
public:
	Mouse(Point p);
	Point getPos() const;
	void setPos(const Point& p);
	void draw() override;
	void move(int x,int y);//移动函数
	void addscore(int value);//加分函数
	void loselife();//扣除生命值
	void rest(int startx, int starty);//重置到起点
	int getscore()const;
	int getlives()const;
	int getlevel()const;


};