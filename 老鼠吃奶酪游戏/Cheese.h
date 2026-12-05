#pragma once
#include"Gameobject.h"
class Cheese :public GameObject {
private:
	
	int value;
	bool collected;

public:
	Cheese(int _x=0,int _y=0,int _value=1);
	Cheese(Point p);
	Point getPos() const;
	virtual void draw()override;
	void setcollected(bool flag);
	bool iscollected()const;
	int getvalue()const;
};