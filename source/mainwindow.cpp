#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setWindowTitle(tr("PAC-MAN"));

    ui->graphicsView->setStyleSheet("QGraphicsView {border: none;}");
    ui->graphicsView->setBackgroundBrush(Qt::gray);
    ui->graphicsView->setFocusPolicy(Qt::NoFocus);

    int map_height = 20, map_width = 29;            // 20x29 game map
    int x = 50, y = 50;                             // x y in mainwindow
    int w = (map_width * GameObject::Width);
    int h = (map_height * GameObject::Width);

    ui->graphicsView->setGeometry(x, y, w, h);
    game = new Game(x, y, map_width, map_height, ":/game_objects/map_objects/map.txt");
    ui->graphicsView->setScene(game);
    initLabels();
    game->start();
}



void MainWindow::initLabels()
{
    score = new QLabel(this);
    score->setIndent(-80);
    score->setText("0");
    score->setStyleSheet("QLabel {font-family: Fixedsys;color: black;font-size: 20px;}");
    score->setGeometry(340, 12, 150, 26);


    score_timer = new QTimer(this);
    score_timer->start(25);
    connect(score_timer, SIGNAL(timeout()), this , SLOT(update_score()));

    ui->a->setStyleSheet("QLabel {font-family: Fixedsys;color: black;font-size: 18px;}");
     ui->b->setStyleSheet("QLabel {font-family: Fixedsys;color: black;font-size: 18px;}");
}


/* Update score UI */
void MainWindow::update_score()
{
    score->setText(QString::number(game->get_score()));
    if (game->stat == Game::Win) {
        score_timer->stop();
    } else if (game->stat == Game::Lose) {
        score_timer->stop();
    }
}


void MainWindow::keyPressEvent(QKeyEvent *e) {
    switch (e->key()) {
    case Qt::Key_1:
        game->pacman_next_direction(GameObject::Left);
        break;
    case Qt::Key_3:
        game->pacman_next_direction(GameObject::Right);
        break;
    case Qt::Key_2:
        game->pacman_next_direction(GameObject::Down);
        break;
    case Qt::Key_5:
        game->pacman_next_direction(GameObject::Up);
        break;


    }
}


MainWindow::~MainWindow()
{
    delete ui;
}

