#ifndef GAMEAREA_H
#define GAMEAREA_H

#include "Item.h"
#include <QWidget>
#include<QFile>
#include<QTextStream>
#include<QDebug>
class GameArea : public QWidget
{
	Q_OBJECT
public:
	explicit GameArea(QWidget *parent = nullptr);

    void DrawBKRects();         //用作背景的方块
	void DrawFixedRects();      //下落后已固定不动的方块
	void DrawCurItem();         //当前下落中的方块

    void NewGame();                     //开始游戏
    void ContinueGame();                //继续游戏
	void KeyPressed(int key);

	bool HitSide();             //判断当前下落方块是否超左右边界
	bool HitBottom();           //判断当前下落方块是否达到底部
	bool HitTop();              //判断当前下落方块是否达到顶部
    void AddToFixedRects();     //把当前方块加入到底层固定方块
    void DeleteFullRows();      //消除一行

	int GetLevelTime(int level);   //获取不同等级关卡对应的定时器时间，关卡越高，时间越快(短)。比如1关=1s,2关=900ms,3关=800ms
    void saveLevelToFile(const int& level, const QString& filePath);
    void saveScoreToFile(const int& score, const QString& filePath);
    int loadLevelFromFile(const QString &filepath);
    int loadScoreFromFile(const QString &filepath);
    void SavecuritemToFile(const QList<QPoint>& pointlist,const QString& filepath);
    QList<QPoint> loadcuritemFromFile(const QString& filepath);
signals:
	void sigUpdateNextItem(ItemType type, ItemDirection direction);
    void sigUpdateScore(int nScore);           //向MainWindow中发送分数信息
    void sigUpdateLevel(int nSpeed);           //向MainWindow中发送关卡信息
    void sigUpdateHighscore(int nhighscore);
    void sigPause(bool bPaused);

protected:
	void paintEvent(QPaintEvent *);
	void timerEvent(QTimerEvent*);

private:
	Item mFixItems;     //已落下、固定住了的方块们
	Item mCurItem;      //当前移动中的方块
	Item mNextItem;     //下一个方块

	int mTimerID;       //定时器ID
	int mScore;         //得分
	int mLevel;         //关卡
    int tplayed;        //游戏进行时间
    bool mPaused;       //是否暂停

    int mhighscore;
};

#endif
