#include "Game.h"
#include "Constants.h"
#include <QKeyEvent>
#include <QBrush>
#include <QFont>

int worldMap[MAP_ROWS][MAP_COLS] = {
    {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}, 
    {1,2,2,2,2,2,2,2,2,2,2,2,2,1,1,2,2,2,2,2,2,2,2,2,2,2,2,1},
    {1,2,1,1,1,1,2,1,1,1,1,1,2,1,1,2,1,1,1,1,1,2,1,1,1,1,2,1},
    {1,3,1,1,1,1,2,1,1,1,1,1,2,1,1,2,1,1,1,1,1,2,1,1,1,1,3,1}, 
    {1,2,1,1,1,1,2,1,1,1,1,1,2,1,1,2,1,1,1,1,1,2,1,1,1,1,2,1},
    {1,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,1}, 
    {1,2,1,1,1,1,2,1,1,2,1,1,1,1,1,1,1,1,2,1,1,2,1,1,1,1,2,1},
    {1,2,1,1,1,1,2,1,1,2,1,1,1,1,1,1,1,1,2,1,1,2,1,1,1,1,2,1},
    {1,2,2,2,2,2,2,1,1,2,2,2,2,1,1,2,2,2,2,1,1,2,2,2,2,2,2,1},
    {1,1,1,1,1,1,2,1,1,1,1,1,0,1,1,0,1,1,1,1,1,2,1,1,1,1,1,1},
    {0,0,0,0,0,1,2,1,1,1,1,1,0,1,1,0,1,1,1,1,1,2,1,0,0,0,0,0}, 
    {0,0,0,0,0,1,2,1,1,0,0,0,0,0,0,0,0,0,0,1,1,2,1,0,0,0,0,0},
    {1,1,1,1,1,1,2,1,1,0,1,1,1,0,0,1,1,1,0,1,1,2,1,1,1,1,1,1}, 
    {0,0,0,0,0,0,2,0,0,0,1,0,0,0,0,0,0,1,0,0,0,2,0,0,0,0,0,0}, 
    {1,1,1,1,1,1,2,1,1,0,1,1,1,1,1,1,1,1,0,1,1,2,1,1,1,1,1,1}, 
    {0,0,0,0,0,1,2,1,1,0,0,0,0,0,0,0,0,0,0,1,1,2,1,0,0,0,0,0},
    {0,0,0,0,0,1,2,1,1,0,1,1,1,1,1,1,1,1,0,1,1,2,1,0,0,0,0,0},
    {1,1,1,1,1,1,2,1,1,0,1,1,1,1,1,1,1,1,0,1,1,2,1,1,1,1,1,1},
    {1,2,2,2,2,2,2,2,2,2,2,2,2,1,1,2,2,2,2,2,2,2,2,2,2,2,2,1},
    {1,2,1,1,1,1,2,1,1,1,1,1,2,1,1,2,1,1,1,1,1,2,1,1,1,1,2,1},
    {1,2,1,1,1,1,2,1,1,1,1,1,2,1,1,2,1,1,1,1,1,2,1,1,1,1,2,1}, 
    {1,3,2,2,1,1,2,2,2,2,2,2,2,0,0,2,2,2,2,2,2,2,1,1,2,2,3,1}, 
    {1,1,1,2,1,1,2,1,1,2,1,1,1,1,1,1,1,1,2,1,1,2,1,1,2,1,1,1},
    {1,1,1,2,1,1,2,1,1,2,1,1,1,1,1,1,1,1,2,1,1,2,1,1,2,1,1,1},
    {1,2,2,2,2,2,2,1,1,2,2,2,2,1,1,2,2,2,2,1,1,2,2,2,2,2,2,1},
    {1,2,1,1,1,1,1,1,1,1,1,1,2,1,1,2,1,1,1,1,1,1,1,1,1,1,2,1}, 
    {1,2,1,1,1,1,1,1,1,1,1,1,2,1,1,2,1,1,1,1,1,1,1,1,1,1,2,1},
    {1,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,1},
    {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}
};

Game::Game(QWidget *parent) : QGraphicsView(parent) {
    scene = new QGraphicsScene(0, 0, MAP_COLS*TILE_SIZE, MAP_ROWS*TILE_SIZE + HEADER_HEIGHT);
    setScene(scene);
    setBackgroundBrush(Qt::black);
    setFixedSize(MAP_COLS*TILE_SIZE + 5, MAP_ROWS*TILE_SIZE + HEADER_HEIGHT + 30);
    
    player = new PacmanPlayer(0, 0); 
    scene->addItem(player);
    player->setZValue(10); 
    
    ghosts.push_back(new Ghost(0, 0, RED, player));
    ghosts.push_back(new Ghost(0, 0, PINK, player));
    ghosts.push_back(new Ghost(0, 0, BLUE, player));
    ghosts.push_back(new Ghost(0, 0, ORANGE, player));
    for(auto g : ghosts) scene->addItem(g);

    scoreText = new QGraphicsTextItem("0");
    scoreText->setDefaultTextColor(Qt::white);
    scoreText->setPos(10, 5); 
    scoreText->setFont(QFont("Arial", 18, QFont::Bold));
    scene->addItem(scoreText);

    centerText = new QGraphicsTextItem("READY?");
    centerText->setDefaultTextColor(Qt::yellow);
    centerText->setFont(QFont("Arial", 16, QFont::Bold));
    centerText->setZValue(100); 
    scene->addItem(centerText);

    gameTimer = new QTimer(this);
    connect(gameTimer, SIGNAL(timeout()), this, SLOT(updateGame()));
    gameTimer->start(20); 

    powerTimer = new QTimer(this);
    powerTimer->setSingleShot(true);
    connect(powerTimer, SIGNAL(timeout()), this, SLOT(stopPowerMode()));

    resetGame();
}

void Game::resetGame() {
    score = 0;
    dotsLeft = 0;
    scoreText->setPlainText("0");
    
    QList<QGraphicsItem*> items = scene->items();
    for(auto item : items) {
        if(item->data(0).toString() == "dot" || item->data(0).toString() == "power") {
            scene->removeItem(item);
            delete item;
        }
    }
    
    drawMap();
    resetPositions();
}

void Game::resetPositions() {
    state = READY;
    centerText->setPlainText("READY?");
    centerText->setDefaultTextColor(Qt::yellow);
    centerText->setPos((MAP_COLS*TILE_SIZE)/2 - 60, 13 * TILE_SIZE + HEADER_HEIGHT + 20);
    centerText->show();
    
    player->setPos(13 * TILE_SIZE, 21 * TILE_SIZE + HEADER_HEIGHT);
    player->setDirection(STOP);
    
    ghosts[0]->setPos(12 * TILE_SIZE, 13 * TILE_SIZE + HEADER_HEIGHT); 
    ghosts[1]->setPos(13 * TILE_SIZE, 13 * TILE_SIZE + HEADER_HEIGHT); 
    ghosts[2]->setPos(14 * TILE_SIZE, 13 * TILE_SIZE + HEADER_HEIGHT); 
    ghosts[3]->setPos(15 * TILE_SIZE, 13 * TILE_SIZE + HEADER_HEIGHT); 
    
    for(auto g : ghosts) g->setScared(false);
}

void Game::drawMap() {
    dotsLeft = 0;
    static bool wallsDrawn = false;
    for(int r = 0; r < MAP_ROWS; r++) {
        for(int c = 0; c < MAP_COLS; c++) {
            int dx = c*TILE_SIZE, dy = r*TILE_SIZE + HEADER_HEIGHT;
            if (worldMap[r][c] == 1 && !wallsDrawn) {
                QGraphicsRectItem *wall = new QGraphicsRectItem(dx, dy, TILE_SIZE, TILE_SIZE);
                wall->setBrush(Qt::blue);
                wall->setPen(Qt::NoPen); 
                scene->addItem(wall);
            } else if (worldMap[r][c] == 2) {
                int s = 4, o = (TILE_SIZE-s)/2;
                QGraphicsEllipseItem *dot = new QGraphicsEllipseItem(dx+o, dy+o, s, s);
                dot->setBrush(QColor(255, 184, 174));
                dot->setZValue(-1); 
                dot->setData(0, "dot"); dot->setData(1, 10);
                scene->addItem(dot);
                dotsLeft++;
            } else if (worldMap[r][c] == 3) {
                int s = 10, o = (TILE_SIZE-s)/2;
                QGraphicsEllipseItem *p = new QGraphicsEllipseItem(dx+o, dy+o, s, s);
                p->setBrush(Qt::white);
                p->setData(0, "power"); p->setData(1, 50);
                scene->addItem(p);
                dotsLeft++;
            }
        }
    }
    wallsDrawn = true;
}

void Game::keyPressEvent(QKeyEvent *event) {
    if (state == READY) {
        state = RUNNING;
        centerText->hide();
        return;
    }
    if (state == GAMEOVER || state == WIN) {
        resetGame();
        return;
    }
    if (state == RUNNING) {
        if(event->key() == Qt::Key_Left) player->setDirection(LEFT);
        else if(event->key() == Qt::Key_Right) player->setDirection(RIGHT);
        else if(event->key() == Qt::Key_Up) player->setDirection(UP);
        else if(event->key() == Qt::Key_Down) player->setDirection(DOWN);
    }
}

void Game::updateGame() {
    if (state != RUNNING) return;
    player->move();
    for(auto g : ghosts) g->move();
    
    QList<QGraphicsItem*> colliding = player->collidingItems();
    for(auto item : colliding) {
        if (item->data(0).toString() == "dot") {
            score += item->data(1).toInt();
            scene->removeItem(item); delete item; dotsLeft--;
        } else if (item->data(0).toString() == "power") {
            score += item->data(1).toInt();
            scene->removeItem(item); delete item; dotsLeft--;
            for(auto g : ghosts) g->setScared(true);
            powerTimer->start(8000);
        } else {
            Ghost *g = dynamic_cast<Ghost*>(item);
            if (g && QLineF(player->pos(), g->pos()).length() < TILE_SIZE*0.7) {
                if (g->getScared()) {
                    g->setPos(13*TILE_SIZE, 15*TILE_SIZE + HEADER_HEIGHT);
                    g->setScared(false); score += 200;
                } else {
                    state = GAMEOVER;
                    centerText->setPlainText("GAME IS OVER");
                    centerText->setDefaultTextColor(Qt::red);
                    centerText->show();
                }
            }
        }
    }
    scoreText->setPlainText(QString::number(score));
    if (dotsLeft == 0) {
        state = WIN;
        centerText->setPlainText("YOU WON!\nSCORE: " + QString::number(score));
        centerText->setDefaultTextColor(Qt::green);
        centerText->show();
    }
}

void Game::stopPowerMode() { for(auto g : ghosts) g->setScared(false); }
