#pragma once
#include<iostream>
#include"Utils.h"
class GameObject {
protected:
	int x;
	int y;
public:
	
	GameObject(int _x, int _y);
	GameObject(Point p);
	void setPosition(int _x, int _y);
	Point getPosition() const;
	virtual void draw() = 0;
};