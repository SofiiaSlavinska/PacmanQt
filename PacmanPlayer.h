#ifndef PACMANPLAYER_H
#define PACMANPLAYER_H

#include "GameObject.h" 

class PacmanPlayer : public GameObject {
private:
    Direction nextDir;

public:
    PacmanPlayer(int startX, int startY);
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *, QWidget *) override;
    void setDirection(Direction d);
    void move() override;
    Direction getDirection() const { return currentDir; }
};

#endif
