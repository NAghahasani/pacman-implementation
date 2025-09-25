#include "game.h"
#include "chasing_strategy.cpp"
#include <QRandomGenerator>
#define W (GameObject::Width)

Enemy::Enemy(int clr) : GameObject(
    GameObject:: Enemy, QPixmap())
{
    color = (Color)clr;
    anim_index = 0;
    dir = Dir(QRandomGenerator::global()->generate() % 4);
    status = Normal;

    switch (color) {
    case Red:
        anim.push_back(QPixmap(":/game_objects/ghosts/reddown1.png"));
        anim.push_back(QPixmap(":/game_objects/ghosts/reddown2.png"));
        break;
    case Yellow:
        anim.push_back(QPixmap(":/game_objects/ghosts/yellowdown1.png"));
        anim.push_back(QPixmap(":/game_objects/ghosts/yellowdown2.png"));
        break;
    case Green:
        anim.push_back(QPixmap(":/game_objects/ghosts/greendown1.png"));
        anim.push_back(QPixmap(":/game_objects/ghosts/greendown2.png"));
        break;
    case Pink:
        anim.push_back(QPixmap(":/game_objects/ghosts/pinkdown1.png"));
        anim.push_back(QPixmap(":/game_objects/ghosts/pinkdown2.png"));
        break;
    }

    panic_anim.push_back(QPixmap(":/game_objects/ghosts/bl1.png"));
    panic_anim.push_back(QPixmap(":/game_objects/ghosts/bl2.png"));
    setPixmap(anim[0]);
}


Enemy::Color Enemy::get_color()
{
    return color;
}

void Enemy::moveup()
{
    QVector<QPixmap> *ptr;
    switch (status) {
    case Normal:
        ptr = &anim;
        break;
    case Panic:
        ptr = &panic_anim;
        break;
    }

    anim_index++;
    if (anim_index >= ptr->size()) {
        anim_index = 0;
    }
    setPixmap((*ptr)[anim_index]);
    setY(static_cast<int>(y()) - 1);
}

void Enemy::moveleft()
{
    QVector<QPixmap> *ptr;
    switch (status) {
    case Normal:
        ptr = &anim;
        break;
    case Panic:
        ptr = &panic_anim;
        break;
    }

    anim_index++;
    if (anim_index >= ptr->size()) {
        anim_index = 0;
    }
    setPixmap((*ptr)[anim_index]);
    setX(static_cast<int>(x()) - 1);
}

void Enemy::movedown()
{
    QVector<QPixmap> *ptr;
    switch (status) {
    case Normal:
        ptr = &anim;
        break;
    case Panic:
        ptr = &panic_anim;
        break;
    }

    anim_index++;
    if (anim_index >= ptr->size()) {
        anim_index = 0;
    }
    setPixmap((*ptr)[anim_index]);
    setY(static_cast<int>(y()) + 1);
}

void Enemy::moveright()
{
    QVector<QPixmap> *ptr;
    switch (status) {
    case Normal:
        ptr = &anim;
        break;
    case Panic:
        ptr = &panic_anim;
        break;
   }

    anim_index++;
    if (anim_index >= ptr->size()) {
        anim_index = 0;
    }
    setPixmap((*ptr)[anim_index]);
    setX(static_cast<int>(x()) + 1);
}


bool Enemy::check_dir(int i, int j)
{
    if (i < 0 || j < 0)
        return false;
    if (i >= game->map_height || j >= game->map_width)
        return false;
    if (game->map[i][j]->get_type()==Wall)
        return false;
return true;

}


    void Enemy::setdir_randomly(){

    QVector<Dir> directions;
    if (check_dir(_y, _x + 1)) {
        directions.push_back(Right);
    }
    if (check_dir(_y, _x - 1)) {
        directions.push_back(Left);
    }
    if (check_dir(_y + 1, _x)) {
        directions.push_back(Down);
    }
    if (check_dir(_y - 1, _x)) {
        directions.push_back(Up);
    }
    dir =directions.at(QRandomGenerator::global()->generate() % directions.size());
}


void Enemy::chase_pacman()
{
    // false if the adjacent block is a wall
    bool allowed[5] = {false, false, false, false, false};
    QVector<Dir> directions;
    if (check_dir(_y, _x + 1)) {
        allowed[Right] = true;
        directions.push_back(Right);
    }
    if (check_dir(_y, _x - 1)) {
        allowed[Left] = true;
        directions.push_back(Left);
    }
    if (check_dir(_y + 1, _x)) {
        allowed[Down] = true;
        directions.push_back(Down);
    }
    if (check_dir(_y - 1, _x)) {
        allowed[Up] = true;
        directions.push_back(Up);
    }

    Dir backward_dir;
    switch (dir) {
    case Up:
        backward_dir = Down;
        break;
    case Down:
        backward_dir = Up;
        break;
    case Left:
        backward_dir = Right;
        break;
    case Right:
        backward_dir = Left;
        break;
    case Stop:
        backward_dir = Stop;
        break;
    }

    // Change direction only when ghost is
    // not at an intersection in order to
    // avoid oscillation.
    if (directions.size() > 2) {
        if(status==Normal){
        QPair<int, int> vector = chase_strategy(this);
        int dist_x = vector.first;
        int dist_y = vector.second;
        if (dist_y > 0) {
            if (allowed[Down] && dir != Up) {
                dir = Down;
            } else {
                if (dist_x >= 0) {
                    if (allowed[Right]) {
                        dir = Right;
                    } else if (allowed[Left]) {
                        dir = Left;
                    }
                } else {
                    if (allowed[Left]) {
                        dir = Left;
                    } else if (allowed[Right]) {
                        dir = Right;
                    }
                }
            }
        } else if (dist_y < 0) {
            if (allowed[Up] && dir != Down) {
                dir = Up;
            } else {
                if (dist_x >= 0) {
                    if (allowed[Right]) {
                        dir = Right;
                    } else if (allowed[Left]) {
                        dir = Left;
                    }
                } else {
                    if (allowed[Left]) {
                        dir = Left;
                    } else if (allowed[Right]) {
                        dir = Right;
                    }
                }
            }
        } else if (dist_x > 0) {
            if (allowed[Right] && dir != Left) {
                dir = Right;
            } else {
                if (allowed[Up]) {
                    dir = Up;
                } else if(allowed[Down]) {
                    dir = Down;
                }
            }
        } else if (dist_x < 0) {
            if (allowed[Left] && dir != Right) {
                dir = Left;
            } else {
                if (allowed[Up]) {
                    dir = Up;
                } else if(allowed[Down]) {
                    dir = Down;
                }
            }
        }
    }
    else{

                    int dist_x = game->pacman->get_x() - _x;
                    int dist_y = game->pacman->get_y() - _y;
                    if (dist_y < 0) {
                        if (allowed[Down] && dir != Up) {
                            dir = Down;
                        } else {
                            if (dist_x >= 0) {
                                if (allowed[Left]) {
                                    dir = Left;
                                } else if (allowed[Right]) {
                                    dir = Right;
                                }
                            } else {
                                if (allowed[Right]) {
                                    dir = Right;
                                } else if (allowed[Left]) {
                                    dir = Left;
                                }
                            }
                        }
                    } else if (dist_y > 0) {
                        if (allowed[Up] && dir != Down) {
                            dir = Up;
                        } else {
                            if (dist_x >= 0) {
                                if (allowed[Left]) {
                                    dir = Left;
                                } else if (allowed[Right]) {
                                    dir = Right;
                                }
                            } else {
                                if (allowed[Right]) {
                                    dir = Right;
                                } else if (allowed[Left]) {
                                    dir = Left;
                                }
                            }
                        }
                    } else if (dist_x < 0) {
                        if(allowed[Right] && dir != Left) {
                            dir = Right;
                        } else {
                            if (allowed[Up]) {
                                dir = Up;
                            } else if(allowed[Down]) {
                                dir = Down;
                            }
                        }
                    } else if (dist_x > 0) {
                        if(allowed[Left] && dir != Right) {
                            dir = Left;
                        } else {
                            if (allowed[Up]) {
                                dir = Up;
                            } else if(allowed[Down]) {
                                dir = Down;
                            }
                        }
                    }
                }
        }
    else if (directions.size() == 2) {
        if(status==Normal){
        if (allowed[dir] == false) {
            // enemy is on a corner
            if (directions[0] == backward_dir) {
                dir = directions[1];
            } else {
                dir = directions[0];
            }
        }
    }
       else{
            if (allowed[dir] == false) {
                // ghost is on a corner
                if (directions[0] == backward_dir) {
                    dir = directions[1];
                } else {
                    dir = directions[0];
                }
            }
        }
    }
}
void Enemy::move()
{
    if (status == Panic) {
        panic_time--;
        if (panic_time <= 0 && is_hidden==0) {
            status = Normal;
            game->enemy_timer[color]->setInterval(NORMAL_INTERVAL);
        }
    }

    int en_x = static_cast<int>(x());
    int en_y = static_cast<int>(y());
    int __x = (en_x - game->geo_x) / W;           // block x coordinate in map
    int __y = (en_y - game->geo_y) / W;           // block y coordinate in map
    int x_remainder = (en_x - game->geo_x) % W;   // remainder x pixel to fit a block
    int y_remainder = (en_y - game->geo_y) % W;   // remainder y pixel to fit a block

    /* When enemy completely fits a block,
     * decide whether to change direction. */
    if (x_remainder == 0 && y_remainder == 0) {
        // update enemy's coordinate in map
        _x = __x;
        _y = __y;
            chase_pacman();
        }

    switch (dir) {
    case Stop:
        break;
    case Up:
        moveup();
        break;
    case Down:
        movedown();
        break;
    case Left:
        moveleft();
        break;
    case Right:
        moveright();
        break;
    }

    /* Test if hitting pacman */
    if (collidesWithItem(game->pacman, Qt::IntersectsItemShape)){
        if (status == Normal) {
            game->stat = Game::Lose;
        } else if (status == Panic&& this->is_hidden==0) {
            game->score +=this->get_score();
            is_hidden=1;
            this->hide();
        }
    }
}
