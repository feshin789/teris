#include "patternchoose.h"
#include "ui_patternchoose.h"

PatternChoose::PatternChoose(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::PatternChoose)
{
    ui->setupUi(this);
    setFixedSize(800,600);
    ui->pushButton->setStyleSheet("QPushButton { background-color: #3E3F4C; color: #BE98AA; }"
                                  "QPushButton:hover { background-color: #BE98AA; color: #3E3F4C; }");
    ui->pushButton_2->setStyleSheet("QPushButton { background-color: #3E3F4C; color: #BE98AA; }"
                                  "QPushButton:hover { background-color: #BE98AA; color: #3E3F4C; }");
//    connect(ui->pushButton,&QPushButton::clicked,this,&PatternChoose::on_pushButton_clicked);
//    connect(ui->pushButton_2,&QPushButton::clicked,this,&PatternChoose::on_pushButton_2_clicked);
}

PatternChoose::~PatternChoose()
{
    delete ui;
}

void PatternChoose::paintEvent(QPaintEvent *event){
    QPainter paint(this);
    paint.drawPixmap(rect(),QPixmap(":/new/prefix1/images/bg8.png"));
}


void PatternChoose::on_pushButton_clicked()
{
    w=new MainWindow;
    w->show();
    this->hide();
}

void PatternChoose::on_pushButton_2_clicked()
{
    game=new GameContinue;
    game->show();
    this->hide();
}
