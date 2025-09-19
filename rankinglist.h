#ifndef RANKINGLIST_H
#define RANKINGLIST_H
#include"menu.h"
#include <QWidget>
#include<QPaintEvent>

class Menu;

namespace Ui {
class RankingList;
}

class RankingList : public QWidget
{
    Q_OBJECT

public:
    explicit RankingList(QWidget *parent = nullptr);
    ~RankingList();
signals:

public slots:
    void paintEvent(QPaintEvent *event);

private slots:
    void on_button_menu_clicked();

private:
    Ui::RankingList *ui;
    Menu* menu;

};

#endif // RANKINGLIST_H
