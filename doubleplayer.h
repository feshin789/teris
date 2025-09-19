#ifndef DOUBLEPLAYER_H
#define DOUBLEPLAYER_H

#include <QMainWindow>
#include <QKeyEvent>
#include <QMainWindow>

#include<QTimer>
#include<QLabel>
#include<QPaintEvent>
#include<QPainter>

QT_BEGIN_NAMESPACE
namespace Ui { class DoublePlayer; }
QT_END_NAMESPACE

class DoublePlayer : public QMainWindow
{
    Q_OBJECT

public:
    DoublePlayer(QWidget *parent = nullptr);
    ~DoublePlayer();

private:
    Ui::DoublePlayer *ui;

protected:
    void keyPressEvent(QKeyEvent *e);


private slots:
    void slotUpdateScore1(int nScore);
    void slotUpdateLevel1(int nSpeed);
    void slotUpdateScore2(int nScore);
    void slotUpdateLevel2(int nSpeed);


    void on_pushButton_clicked();

signals:


public slots:
    void paintEvent(QPaintEvent *event);




private:
    int mTime;
    bool Gamestatus;
    QTimer* timer;
    int seconds=0;

};
#endif // DOUBLEPLAYER_H
