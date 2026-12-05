#include"Cheese.h"
#include<graphics.h>
#include"Config.h"
Cheese::Cheese(int _x, int _y , int _value ) :GameObject(_x,_y), value(_value), collected(false)
{
}
Cheese::Cheese(Point p) : GameObject(p), value(10), collected(false) {
}
Point Cheese::getPos() const {
	return Point{ x, y };
}
void Cheese::setcollected(bool flag) {
	collected = flag;
}
bool Cheese::iscollected() const { return collected; }
int Cheese::getvalue() const { return value; }
void Cheese::draw() {
	if (collected) return;
	static IMAGE img;
	static bool loaded = false;
	if (!loaded) {
		loadimage(&img, "cheese.png", BLOCK_SIZE, BLOCK_SIZE);
		loaded = true;
	}
	int px = gridToPixelX(x);
	int py = gridToPixelY(y);
	putimage(px, py, &img);
}
