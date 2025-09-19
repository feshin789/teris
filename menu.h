#ifndef MENU_H
#define MENU_H

#include <QWidget>
#include<QPaintEvent>

#include "loginwidget.h"
#include "mainwindow.h"
#include "gameintroduce.h"
#include"doubleplayer.h"
class RankingList;
class LoginWidget;
class MainWindow;
class GameIntroduce;
class DoublePlayer;
namespace Ui {
class Menu;
}

class Menu : public QWidget
{
    Q_OBJECT

public:
    explicit Menu(QWidget *parent = nullptr);
    ~Menu();
signals:

public slots:
    void paintEvent(QPaintEvent *event);




private slots:
    void on_button1_clicked();//登录注册

    void on_button2_clicked();//游客登录

    void on_button3_clicked();//排行榜

    void on_button4_clicked();//退出游戏

    void on_button5_clicked();//关于游戏

private:
    Ui::Menu *ui;
    LoginWidget *login;//登录界面
    MainWindow* w;//游戏界面
    DoublePlayer* play;//双人对战游戏
    GameIntroduce* introduce;//游戏介绍页面
};

#endif // MENU_H
