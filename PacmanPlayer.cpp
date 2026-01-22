#include "PacmanPlayer.h"
#include "Constants.h"

PacmanPlayer::PacmanPlayer(int startX, int startY) : GameObject(startX, startY) {
    nextDir = STOP;
}

void PacmanPlayer::paint(QPainter *painter, const QStyleOptionGraphicsItem *, QWidget *) {
    painter->setBrush(Qt::yellow);
    painter->setPen(Qt::NoPen);
    int p = 1;
    int s = TILE_SIZE - (p * 2);
    int startAngle = 30 * 16;
    int spanAngle = 300 * 16;
    if (currentDir == LEFT) startAngle = 210 * 16;
    else if (currentDir == UP) startAngle = 120 * 16;
    else if (currentDir == DOWN) startAngle = 300 * 16;
    painter->drawPie(p, p, s, s, startAngle, spanAngle);
}

void PacmanPlayer::setDirection(Direction d) { nextDir = d; }

void PacmanPlayer::move() {
    int x = pos().x();
    int y = pos().y();
    int gridY = y - HEADER_HEIGHT;
    if (gridY / TILE_SIZE == 13) {
        if (x < -TILE_SIZE / 2) { 
            setPos((MAP_COLS * TILE_SIZE) - TILE_SIZE / 2, y); 
            return; 
        }
        if (x > (MAP_COLS * TILE_SIZE) - TILE_SIZE / 2) { 
            setPos(-TILE_SIZE / 2, y); 
            return; 
        }
    }

    if (x % TILE_SIZE == 0 && gridY % TILE_SIZE == 0) {
        if (nextDir != STOP) {
            int nx = x, ny = y;
            if (nextDir == LEFT) nx -= TILE_SIZE;
            if (nextDir == RIGHT) nx += TILE_SIZE;
            if (nextDir == UP) ny -= TILE_SIZE;
            if (nextDir == DOWN) ny += TILE_SIZE;
            if (canMove(nx + TILE_SIZE/2, ny + TILE_SIZE/2)) {
                currentDir = nextDir;
                nextDir = STOP;
            }
        }
        int nx = x, ny = y;
        if (currentDir == LEFT) nx -= TILE_SIZE;
        if (currentDir == RIGHT) nx += TILE_SIZE;
        if (currentDir == UP) ny -= TILE_SIZE;
        if (currentDir == DOWN) ny += TILE_SIZE;
        if (!canMove(nx + TILE_SIZE/2, ny + TILE_SIZE/2)) currentDir = STOP;
    }

    if (currentDir == LEFT) setPos(x - PACMAN_SPEED, y);
    if (currentDir == RIGHT) setPos(x + PACMAN_SPEED, y);
    if (currentDir == UP) setPos(x, y - PACMAN_SPEED);
    if (currentDir == DOWN) setPos(x, y + PACMAN_SPEED);
}
