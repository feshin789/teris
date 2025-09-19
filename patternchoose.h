#ifndef PATTERNCHOOSE_H
#define PATTERNCHOOSE_H

#include <QWidget>
#include<QPaintEvent>
#include<QPainter>

#include"mainwindow.h"
#include"gamecontinue.h"

class MainWindow;
class GameContinue;
namespace Ui {
class PatternChoose;
}

class PatternChoose : public QWidget
{
    Q_OBJECT

public:
    explicit PatternChoose(QWidget *parent = nullptr);
    ~PatternChoose();
signals:

public slots:
    void paintEvent(QPaintEvent *event);

private slots:
    void on_pushButton_clicked();

    void on_pushButton_2_clicked();

private:
    Ui::PatternChoose *ui;
    MainWindow* w;
    GameContinue* game;
};

#endif // PATTERNCHOOSE_H
