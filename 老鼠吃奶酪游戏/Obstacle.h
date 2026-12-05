#pragma once
#include"Gameobject.h"
class Obstacle :public GameObject {
	
	
public:
	Point getPos() const;
	Obstacle(int x_, int y_);
	Obstacle(Point p);
	virtual void draw() override;
};