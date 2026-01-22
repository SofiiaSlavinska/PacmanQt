#ifndef GHOST_H
#define GHOST_H

#include "GameObject.h"
#include "PacmanPlayer.h"

enum GhostType { RED, PINK, BLUE, ORANGE };

class Ghost : public GameObject {
private:
    GhostType type;
    bool isScared;
    PacmanPlayer* playerRef; 

public:
    Ghost(int x, int y, GhostType t, PacmanPlayer* p);
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *, QWidget *) override;
    void move() override;
    void setScared(bool scared);
    bool getScared() const { return isScared; }
};

#endif 
