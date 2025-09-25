#include "game.h"


QPair<int, int> strategy1(Enemy* enemy) {
    Pacman *pacman = enemy->game->pacman;
    int dist_x = pacman->get_x() - enemy->get_x();
    int dist_y = pacman->get_y() - enemy->get_y();
    return QPair<int, int>(dist_x, dist_y);
}

QPair<int, int> strategy2(Enemy* enemy) {
    Pacman *pacman = enemy->game->pacman;
    int dist_x = pacman->get_x() - enemy->get_x();
    int dist_y = pacman->get_y() - enemy->get_y();
    switch(pacman->get_dir()) {
    case GameObject::Up:
        dist_y-=4;
        break;
    case GameObject::Down:
        dist_y+=4;
        break;
    case GameObject::Left:
        dist_x-=4;
        break;
    case GameObject::Right:
        dist_x+=4;
        break;
    default:
        break;
    }
    return QPair<int, int>(dist_x, dist_y);
}

QPair<int, int> strategy3(Enemy* enemy) {
    Pacman *pacman = enemy->game->pacman;
    Enemy *red_enemy = enemy->game->enemy[Enemy::Red];
    int dist_x = (pacman->get_x() - red_enemy->get_x()) * 2 - enemy->get_x();
    int dist_y = (pacman->get_y() - red_enemy->get_y()) * 2 - enemy->get_y();
    return QPair<int, int>(dist_x, dist_y);
}

QPair<int, int> strategy4(Enemy* enemy) {
    Pacman *pacman = enemy->game->pacman;
    int dist_x = pacman->get_x() - enemy->get_x();
    int dist_y = pacman->get_y() - enemy->get_y();
    if (dist_x * dist_x + dist_y * dist_y < 64) {
        dist_x = 2 - enemy->get_x();
        dist_y = 2 - enemy->get_y();
    }
    return QPair<int, int>(dist_x, dist_y);
}
