#include "gameintroduce.h"
#include "ui_gameintroduce.h"
#include<QPainter>
#include<QMessageBox>
GameIntroduce::GameIntroduce(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::GameIntroduce)
{
    ui->setupUi(this);
    setFixedSize(1200,1000);
    ui->button_menu->setStyleSheet("QPushButton { background-color: #E7CD79; color: #467897; }"
                                  "QPushButton:hover { background-color: #467897; color: #E7CD79; }");
//    connect(ui->button_menu,&QPushButton::pressed,this,&GameIntroduce::tomenu);
}

GameIntroduce::~GameIntroduce()
{
    delete ui;
}
void GameIntroduce::paintEvent(QPaintEvent* event){
    QPainter paint(this);
    paint.drawPixmap(rect(),QPixmap(":/new/prefix1/images/bg4.png"));
}


void GameIntroduce::on_button_menu_clicked()
{
    menu=new Menu;
    menu->show();
    this->hide();
}
