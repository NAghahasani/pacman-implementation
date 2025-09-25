#ifndef GAME_H
#define GAME_H

#include <QGraphicsView>
#include <QGraphicsScene>
#include <QGraphicsItem>
#include <QTimer>
#include <QPair>
#include "game_object.h"


/* Changeable game options */
#define BALL_SCORE      10          // score of balls
#define POWERBALL_SCORE 30          // score of powerballs
#define ENEMY_SCORE     400          // score of ghosts
#define INTERVAL        10          // move interval of pacman
#define NORMAL_INTERVAL 17          // move interval of normal ghosts
#define PANNIC_INTERVAL 12         // move interval of pannic ghosts
#define PANNIC_TIME     700       // interval number of pannic ghosts

/* Game control class */
class Game : public QGraphicsScene
{
    Q_OBJECT

public:
    enum GameStatus {Playing, Win, Lose};
    Game(int, int, int, int, QString);
    void start();
    void stop();
    void pacman_next_direction(GameObject::Dir);
    int get_score();

    GameObject ***map;
    Pacman *pacman;
    Enemy *enemy[Enemy::EnemyNum];
    QVector<GameObject*> powerball;
    GameStatus stat;

    friend class Pacman;
    friend class Enemy;


private slots:
    void pacman_handler();
    void enemy_handler(int);

private:
    int map_height, map_width;      // 20 x 29
    int map_size;                   // map_width * map_height
    int ball_num, eat_num, score;
    int geo_x, geo_y;

    QTimer *enemy_timer[Enemy::EnemyNum];
    QTimer *pacman_timer;

};

#endif // GAME_H
