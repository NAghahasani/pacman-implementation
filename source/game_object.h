#ifndef GAMEOBJECT_H
#define GAMEOBJECT_H

#include <QGraphicsView>
#include <QGraphicsScene>
#include <QGraphicsItem>
#include <QTimer>
#include <QVector>

class Game;

class GameObject : public QGraphicsPixmapItem
{
public:
    enum ObjectType {Ball, Wall, Pacman, Enemy, Blank, PowerBall};
    enum Dir {Up = 0, Down = 1, Left = 2, Right = 3, Stop = 4};
    static const int Width = 20;

    GameObject(ObjectType, QPixmap);
    ObjectType get_type();
    int get_x();
    int get_y();
    int get_score();
    void set_score(int);
    void set_dir(Dir);
    void set_next_dir(Dir);
    Dir get_dir();
    Dir get_next_dir();

    friend class Game;
    friend class Enemy;

protected:
    int _x, _y;
    Dir dir;
    Dir next_dir;
    ObjectType type;
    int score;
};



class Pacman : public GameObject
{
public:
    Pacman();
    void move();
    Game *game;

    friend class Game;

private:
    void moveup();
    void movedown();
    void moveleft();
    void moveright();
    void eat_ball(int, int);
    bool check_dir(int, int);

    QVector<QPixmap> anim[4];
    int anim_index;
};


class Enemy : public GameObject
{
public:
    enum Color {Red = 0, Yellow = 1, Pink = 2, Green = 3};
     enum Status {Normal, Panic};
    const static int EnemyNum = 4;
    Game *game;

    Enemy(int);
    void move();
    Color get_color();

    friend class Game;
    friend class Pacman;

private:
    int is_hidden=0;
    int panic_time;
    void moveup();
    void movedown();
    void moveleft();
    void moveright();

    void setdir_randomly();
    void chase_pacman();
    void dodge_pacman();
    QPair<int, int> (*chase_strategy)(Enemy*);
    bool check_dir(int, int);

    Color color;
    Status status;
    QVector<QPixmap> anim;
    QVector<QPixmap> panic_anim;
    int anim_index;
};



QPair<int, int> strategy1(Enemy*);
QPair<int, int> strategy2(Enemy*);
QPair<int, int> strategy3(Enemy*);
QPair<int, int> strategy4(Enemy*);

#endif // GAMEOBJECT_H
