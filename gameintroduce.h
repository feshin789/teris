#ifndef GAMEINTRODUCE_H
#define GAMEINTRODUCE_H

#include <QWidget>
#include<QPaintEvent>
#include"menu.h"

class Menu;

namespace Ui {
class GameIntroduce;
}

class GameIntroduce : public QWidget
{
    Q_OBJECT

public:
    explicit GameIntroduce(QWidget *parent = nullptr);
    ~GameIntroduce();
signals:

public slots:
    void paintEvent(QPaintEvent *event);


private slots:
    void on_button_menu_clicked();

private:
    Ui::GameIntroduce *ui;
    Menu* menu;
};

#endif // GAMEINTRODUCE_H
