#include"Obstacle.h"
#include"Config.h"
#include<graphics.h>
Obstacle::Obstacle(int _x, int _y):GameObject( _x, _y) {

}
Point Obstacle::getPos() const {
   return Point{ x, y };
}
Obstacle::Obstacle(Point p) : GameObject(p) {

}
void Obstacle::draw() {
    
    int  px = gridToPixelX(this->x);
    int py = gridToPixelY(this->y);
    setfillcolor(RGB(156,87,27));
    fillrectangle(px, py, px + BLOCK_SIZE, py + BLOCK_SIZE);
}