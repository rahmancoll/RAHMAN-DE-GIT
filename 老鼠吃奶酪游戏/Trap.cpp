#include"Trap.h"
#include"Config.h"
#include<graphics.h>
Trap::Trap(int _x, int _y) :GameObject(_x, _y) {

}
Point Trap::getPos() const {
    return Point{ x, y };
}
Trap::Trap(Point p) :GameObject(p) {

}
void Trap::draw() {
    static IMAGE img;
    static bool loaded = false;
    if (!loaded) {
        loadimage(&img, "trap.png", BLOCK_SIZE, BLOCK_SIZE);
        loaded = true;
    }
    int px = gridToPixelX(this->x);
    int py = gridToPixelY(this->y);
    putimage(px, py, &img);
}
