#ifndef GAMEOBJECT_H
#define GAMEOBJECT_H

#include <QGraphicsItem>
#include <QPainter>
#include "Constants.h"

enum Direction { STOP, UP, DOWN, LEFT, RIGHT };

class GameObject : public QGraphicsItem {
protected:
    int startX, startY;
    Direction currentDir;

public:
    GameObject(int x, int y) : startX(x), startY(y), currentDir(STOP) {
        setPos(x * TILE_SIZE, y * TILE_SIZE + HEADER_HEIGHT);
    }

    virtual void move() = 0;
    
    int getGridX() const { return pos().x() / TILE_SIZE; }
    int getGridY() const { return (pos().y() - HEADER_HEIGHT) / TILE_SIZE; }

    bool canMove(int x, int y) {
        int gridY = (y - HEADER_HEIGHT);
        int c = x / TILE_SIZE;
        int r = gridY / TILE_SIZE;
        if (c < 0 || c >= MAP_COLS) return true; 
        if (r < 0 || r >= MAP_ROWS) return false;
        extern int worldMap[MAP_ROWS][MAP_COLS]; 
        if (worldMap[r][c] == 1) return false;
        return true;
    }

    QRectF boundingRect() const override {
        return QRectF(0, 0, TILE_SIZE, TILE_SIZE);
    }
};
#endif
