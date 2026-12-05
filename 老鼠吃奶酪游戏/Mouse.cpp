#include"Mouse.h"
#include"Config.h"
#include <graphics.h> 
Mouse::Mouse(Point p) : GameObject(p) {
    lives = 3;
    score = 0;
    level = 1;
}

Point Mouse::getPos() const
{
    return Point{ x, y };
}

void Mouse::setPos(const Point& p)
{
    x = p.x;
    y = p.y;
}

//=========展示函数==============
int Mouse::getlives() const { return lives; }
int Mouse::getscore() const { return score; }
int Mouse::getlevel() const { return level; }
//==========老鼠移动========
void Mouse::move(int dx, int dy) {
    x += dx;
    y += dy;
}
//==========增加分数======
void Mouse::addscore(int value) {
     score += value;

}
//=========损失生命值=========
void Mouse::loselife() {
    lives--;
}
void Mouse::rest(int startx, int starty) {
    x = startx;
    y = starty;
    lives = 3;
    score = 0;
    level = 1;


}
void Mouse::draw() {
    static IMAGE img;
    static bool loaded = false;
    if (!loaded) {
        loadimage(&img, "mouse.png", BLOCK_SIZE, BLOCK_SIZE);
        loaded = true;
    }
    int px = gridToPixelX(x);
    int py = gridToPixelY(y);
    putimage(px, py, &img);
}
