#pragma once
#include"Gameobject.h"
class Trap :public GameObject {
	
	
public:
	Point getPos() const;
	Trap(int x_, int y_);
	Trap(Point p);
	virtual void draw() override;
};