#include "Ghost.h"
#include "Constants.h"
#include <QRandomGenerator>
#include <cmath>

Ghost::Ghost(int x, int y, GhostType t, PacmanPlayer* p) 
    : GameObject(x, y), type(t), isScared(false), playerRef(p) {
    currentDir = RIGHT;
    setZValue(1);
}

void Ghost::setScared(bool scared) { isScared = scared; }

void Ghost::paint(QPainter *painter, const QStyleOptionGraphicsItem *, QWidget *) {
    if (isScared) painter->setBrush(Qt::blue);
    else {
        if (type == RED) painter->setBrush(Qt::red);
        else if (type == PINK) painter->setBrush(Qt::magenta);
        else if (type == BLUE) painter->setBrush(Qt::cyan);
        else painter->setBrush(QColor(255, 165, 0));
    }
    painter->setPen(Qt::NoPen);
    int p = 2;
    int s = TILE_SIZE - (p * 2);
    painter->drawChord(p, p, s, s, 0, 180 * 16);
    painter->drawRect(p, p + s/2, s, s/2);
}

void Ghost::move() {
    int x = pos().x();
    int y = pos().y();
    int gridY = y - HEADER_HEIGHT;
    if (gridY / TILE_SIZE == 13) {
        if (x < -TILE_SIZE/2) { setPos(MAP_COLS*TILE_SIZE - TILE_SIZE/2, y); return; }
        if (x > MAP_COLS*TILE_SIZE - TILE_SIZE/2) { setPos(-TILE_SIZE/2, y); return; }
    }

    if (x % TILE_SIZE == 0 && gridY % TILE_SIZE == 0) {
        QVector<Direction> moves;
        if (canMove(x, y - TILE_SIZE)) moves.push_back(UP);
        if (canMove(x, y + TILE_SIZE)) moves.push_back(DOWN);
        if (canMove(x - TILE_SIZE, y)) moves.push_back(LEFT);
        if (canMove(x + TILE_SIZE, y)) moves.push_back(RIGHT);

        if (moves.size() > 1) {
            Direction opp = STOP;
            if (currentDir == UP) opp = DOWN; else if (currentDir == DOWN) opp = UP;
            else if (currentDir == LEFT) opp = RIGHT; else if (currentDir == RIGHT) opp = LEFT;
            moves.removeAll(opp);
        }

        if (!moves.empty()) {
            if (isScared || type == ORANGE) {
                 currentDir = moves[QRandomGenerator::global()->bounded(moves.size())];
            } else {
                int tx = playerRef->pos().x(), ty = playerRef->pos().y();
                if (type == PINK || type == BLUE) {
                    Direction pd = playerRef->getDirection();
                    if(pd == LEFT) tx -= 4*TILE_SIZE; else if(pd == RIGHT) tx += 4*TILE_SIZE;
                    else if(pd == UP) ty -= 4*TILE_SIZE; else if(pd == DOWN) ty += 4*TILE_SIZE;
                }
                double minDist = 1e9;
                Direction best = moves[0];
                for (Direction d : moves) {
                    int nx = x, ny = y;
                    if(d == LEFT) nx -= TILE_SIZE; else if(d == RIGHT) nx += TILE_SIZE;
                    else if(d == UP) ny -= TILE_SIZE; else if(d == DOWN) ny += TILE_SIZE;
                    double dist = std::hypot(nx - tx, ny - ty);
                    if (dist < minDist) { minDist = dist; best = d; }
                }
                currentDir = best;
            }
        }
    }

    if (currentDir == LEFT) setPos(x - GHOST_SPEED, y);
    if (currentDir == RIGHT) setPos(x + GHOST_SPEED, y);
    if (currentDir == UP) setPos(x, y - GHOST_SPEED);
    if (currentDir == DOWN) setPos(x, y + GHOST_SPEED);
}
