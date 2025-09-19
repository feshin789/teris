#include "rankinglist.h"
#include "ui_rankinglist.h"
#include"menu.h"
#include<QPainter>
#include<QWidget>
#include<QMessageBox>
RankingList::RankingList(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::RankingList)
{
    ui->setupUi(this);
    setFixedSize(1200,1000);
    ui->button_menu->setStyleSheet("QPushButton { background-color: #DCD2C6; color: #800020; }"
                                  "QPushButton:hover { background-color: #800020; color: #DCD2C6; }");
//    connect(ui->button_menu,&QPushButton::pressed,this,RankingList::returnmenu);
}

RankingList::~RankingList()
{
    delete ui;
}
void RankingList::paintEvent(QPaintEvent* event){
    QPainter paint(this);
    paint.drawPixmap(rect(),QPixmap(":/new/prefix1/images/bg1.png"));
}

void RankingList::on_button_menu_clicked()
{
    Menu* menu=new Menu;
    menu->show();
    this->hide();
}
