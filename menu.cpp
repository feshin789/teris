#include "menu.h"
#include "ui_menu.h"
#include<QPainter>
#include"loginwidget.h"
#include<QMessageBox>


Menu::Menu(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Menu)
{
    ui->setupUi(this);
    setFixedSize(1000,800);

    // 设置背景色和前景色，鼠标悬停时改变颜色，添加额外的伪状态
    ui->button1->setStyleSheet("QPushButton { background-color: #3E3F4C; color: #BE98AA; }"
                                  "QPushButton:hover { background-color: #BE98AA; color: #3E3F4C; }");
    ui->button2->setStyleSheet("QPushButton { background-color: #3E3F4C; color: #BE98AA; }"
                                  "QPushButton:hover { background-color: #BE98AA; color: #3E3F4C; }");
    ui->button3->setStyleSheet("QPushButton { background-color: #3E3F4C; color: #BE98AA; }"
                                  "QPushButton:hover { background-color: #BE98AA; color: #3E3F4C; }");
    ui->button4->setStyleSheet("QPushButton { background-color: #3E3F4C; color: #BE98AA; }"
                                  "QPushButton:hover { background-color: #BE98AA; color: #3E3F4C; }");
    ui->button5->setStyleSheet("QPushButton { background-color: #3E3F4C; color: #BE98AA; }"
                                  "QPushButton:hover { background-color: #BE98AA; color: #3E3F4C; }");

//    connect(ui->button1,&QPushButton::pressed,this,&Menu::toUserLogin);
//    connect(ui->button2,&QPushButton::pressed,this,&Menu::toTurister);
//    connect(ui->button3,&QPushButton::pressed,this,&Menu::toRankingList);
//    connect(ui->button4,&QPushButton::pressed,this,&Menu::toQuit);
//    connect(ui->button5,&QPushButton::pressed,this,&Menu::toIntroduce);

}

Menu::~Menu()
{
    delete ui;
}
void Menu::paintEvent(QPaintEvent* event){
    QPainter paint(this);
    paint.drawPixmap(rect(),QPixmap(":/new/prefix1/images/bg8.png"));
}

void Menu::on_button1_clicked()
{
    this->hide();
    login=new LoginWidget;
    login->show();
}

void Menu::on_button2_clicked()
{
    this->hide();
    w=new MainWindow;
    w->show();
}

void Menu::on_button3_clicked()
{
    this->hide();
    play=new DoublePlayer;
    play->show();
}

void Menu::on_button4_clicked()
{
    this->close();
}

void Menu::on_button5_clicked()
{
    this->hide();
    introduce=new GameIntroduce;
    introduce->show();
}
