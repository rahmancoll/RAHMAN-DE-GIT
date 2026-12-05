#include"Gameobject.h"
GameObject::GameObject(int _x, int _y):x(_x),y(_y){}
GameObject::GameObject(Point p) {
	x = p.x;
	y = p.y;

}
void GameObject::setPosition(int _x, int _y) {
	 x = _x;
	 y = _y;
 }
Point GameObject::getPosition() const {
	return Point(x, y);
}
