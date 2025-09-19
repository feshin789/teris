#ifndef GAMECONTINUE_H
#define GAMECONTINUE_H

#include <QWidget>
#include <QKeyEvent>
#include<QTimer>
#include<QLabel>
#include<QPainter>
#include<QPaintEvent>
namespace Ui {
class GameContinue;
}

class GameContinue : public QWidget
{
    Q_OBJECT

public:
    explicit GameContinue(QWidget *parent = nullptr);
    ~GameContinue();
    int readInformation(const QString& filepath);
protected:
    void keyPressEvent(QKeyEvent *e);
    void paintEvent(QPaintEvent *event);
private slots:
    void slotUpdateScore(int nScore);
    void slotUpdateLevel(int nSpeed);


    void on_pushButton_clicked();

private:
    Ui::GameContinue *ui;
    int mTime;
    bool Gamestatus;
    QTimer* timer;


};

#endif // GAMECONTINUE_H
