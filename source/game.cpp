#include "game.h"
#include <QString>
#include <QFile>
#include <QRandomGenerator>
#define W 20



Game::Game(int x, int y, int map_w, int map_h, QString map_src)
    : QGraphicsScene(x, y, W * map_w, W * map_h)
{   
    geo_x = x;
    geo_y = y;
    stat = Playing;

    // map pointers
    map_size = map_w * map_h;
    map_width = map_w;
    map_height = map_h;
    map = new GameObject**[map_height];
    for (int i = 0; i < map_height; i++) {
        map[i] = new GameObject*[map_width];
        for (int j = 0; j < map_width; j++)
            map[i][j] = nullptr;
    }

    ball_num = eat_num = score = 0;
    int enemy_counter = 0;
    QPixmap wallpix(":/game_objects/map_objects/wall.png");
    QPixmap ballpix(":/game_objects/map_objects/dot.png");
    QPixmap powerballpix(":/game_objects/map_objects/power_ball.png");
    QPixmap blankpix;
    QFile mapfile(map_src);
    mapfile.open(QIODevice::ReadOnly|QIODevice::Text);

    pacman = new Pacman();

    for (int i = 0; i < map_h; i++) {
        QByteArray line = mapfile.readLine();
        for (int j = 0; j < map_w; j++) {
            int tmp_x = x + (j * W);
            int tmp_y = y + (i * W);
            switch (line[j]) {
            case '1':
                map[i][j] = new GameObject(GameObject::Wall, wallpix);
                map[i][j]->setPos(tmp_x, tmp_y);
                addItem(map[i][j]);
                break;
            case '0':
                map[i][j] = new GameObject(GameObject::Ball, ballpix);
                map[i][j]->set_score(BALL_SCORE);
                map[i][j]->setPos(tmp_x, tmp_y);
                addItem(map[i][j]);
                ball_num++;
                break;
            case '4':
                map[i][j] = new GameObject(GameObject::PowerBall, powerballpix);
                map[i][j]->set_score(POWERBALL_SCORE);
                map[i][j]->setPos(tmp_x, tmp_y);
                addItem(map[i][j]);
                powerball.push_back(map[i][j]);
                ball_num++;
                break;
            case '3':
                map[i][j] = new GameObject(GameObject::Blank, blankpix);
                break;
            case 'p':
                pacman = new Pacman();
                pacman->game = this;
                pacman->setZValue(2);
                pacman->setPos(tmp_x, tmp_y);
                addItem(pacman);
                map[i][j] = pacman;
                break;
            case 'e':
                map[i][j] = new GameObject(GameObject::Blank, blankpix);
                enemy[enemy_counter] = new Enemy(enemy_counter);
                enemy[enemy_counter]->game = this;
                enemy[enemy_counter]->setZValue(2);
                enemy[enemy_counter]->_x = j;
                enemy[enemy_counter]->_y = i;
                enemy[enemy_counter]->set_score(ENEMY_SCORE);
                enemy[enemy_counter]->setPos(tmp_x, tmp_y);
                addItem(enemy[enemy_counter]);
                enemy_counter++;
                break;
            }
            if (map[i][j]) {
                map[i][j]->_x = j;
                map[i][j]->_y = i;
            }
        }
    }

    enemy[Enemy::Red]->chase_strategy = &strategy1;
    enemy[Enemy::Pink]->chase_strategy = &strategy2;
    enemy[Enemy::Green]->chase_strategy = &strategy3;
    enemy[Enemy::Yellow]->chase_strategy = &strategy4;
}


void Game::start()
{
    pacman_timer = new QTimer(this);
    connect(pacman_timer, SIGNAL(timeout()), this , SLOT(pacman_handler()));
    pacman_timer->start(INTERVAL);

    for (int i = 0; i < Enemy::EnemyNum; i++) {
        enemy_timer[i] = new QTimer(this);
        connect(enemy_timer[i], &QTimer::timeout, [=](){enemy_handler(i);} );
        enemy_timer[i]->start(NORMAL_INTERVAL);
    }
}


void Game::stop()
{
    pacman_timer->stop();
    for (int i = 0; i < Enemy::EnemyNum; i++) {
        enemy_timer[i]->stop();
    }
}


void Game::pacman_handler()
{
    pacman->move();
    if (stat == Win) {
        stop();
    }
}


void Game::enemy_handler(int enemy_num)
{
    enemy[enemy_num]->move();
    if (stat == Lose) {
        stop();
    }
}


void Game::pacman_next_direction(GameObject::Dir direction)
{
    pacman->set_next_dir(direction);
}

int Game::get_score()
{
    return score;
}

