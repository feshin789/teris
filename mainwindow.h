#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QKeyEvent>
#include <QMainWindow>
#include<QMediaPlaylist>
#include<QMediaPlayer>
#include<QTimer>
#include<QLabel>

#include"menu.h"
// 假设这是全局最高分
extern int highscore;
class Menu;

struct GameProgress {
    int level;
    int score;

    // 为了使QDataStream能够序列化GameProgress结构，我们需要提供一个友元函数
    friend QDataStream &operator<<(QDataStream &out, const GameProgress &gp) {
        out << gp.level << gp.score;
        return out;
    }

    // 从QDataStream中反序列化GameProgress结构
    friend QDataStream &operator>>(QDataStream &in, GameProgress &gp) {
        in >> gp.level >> gp.score;
        return in;
    }
};


namespace Ui {
    class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = 0);
    ~MainWindow();

    void saveGameProgress(const QString &fileName, const GameProgress &progress);
    GameProgress loadGameProgress(const QString &fileName);
    void updatehighscore();
    void saveHistoryToFile(const int& score, const QString& filePath);
    void sortHistoryFromFile(const QString& Inputpath,const QString& outputPath);
    int loadHistoryFromFile(const QString& filepath);

protected:
    void keyPressEvent(QKeyEvent *e);


private slots:
    void slotUpdateScore(int nScore);
    void slotUpdateLevel(int nSpeed);
    void slotUpdateHighscore(int nhighscore);
    void on_checkBox_stateChanged(int arg1);

    void on_button_menu_clicked();

    void on_pushButton_clicked();

    void on_pushButton_3_clicked();

signals:

public slots:
    void paintEvent(QPaintEvent *event);


    void onTimerTimeout();
private:
    Ui::MainWindow *ui;
    Menu* menu;
    QMediaPlaylist* playlist;
    QMediaPlayer* player;

    int mTime;
    bool Gamestatus;
    QTimer* timer;
    int seconds=0;

};

#endif
