#ifndef GAME_H
#define GAME_H

#include <QGraphicsView>
#include <QGraphicsScene>
#include <QTimer>
#include <QVector>
#include <QKeyEvent>
#include <QGraphicsTextItem>
#include "PacmanPlayer.h"
#include "Ghost.h"

enum GameState { READY, RUNNING, GAMEOVER, WIN };

class Game : public QGraphicsView {
    Q_OBJECT
private:
    QGraphicsScene *scene;
    PacmanPlayer *player;
    QVector<Ghost*> ghosts;
    QTimer *gameTimer;
    QTimer *powerTimer;
    
    int score;
    int dotsLeft; 
    
    QGraphicsTextItem *scoreText;
    QGraphicsTextItem *centerText; 
    GameState state;

public:
    Game(QWidget *parent = nullptr);
    void keyPressEvent(QKeyEvent *event) override;
    void drawMap();
    void resetGame(); 
    void resetPositions(); 

public slots:
    void updateGame();
    void stopPowerMode();
};

#endif 
