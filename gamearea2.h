#ifndef GAMEAREA2_H
#define GAMEAREA2_H

#include <QObject>
#include <QWidget>
#include"item.h"
class GameArea2 : public QWidget
{
    Q_OBJECT
public:
    explicit GameArea2(QWidget *parent = nullptr);

signals:
    void DrawBKRects2();         //用作背景的方块
    void DrawFixedRects2();      //下落后已固定不动的方块
    void DrawCurItem2();         //当前下落中的方块

    void NewGame2();                     //开始游戏
    void KeyPressed(int key);

    bool HitSide2();             //判断当前下落方块是否超左右边界
    bool HitBottom2();           //判断当前下落方块是否达到底部
    bool HitTop2();              //判断当前下落方块是否达到顶部
    void AddToFixedRects2();     //把当前方块加入到底层固定方块
    void DeleteFullRows2();      //消除一行

    int GetLevelTime2(int level);   //获取不同等级关卡对应的定时器时间，关卡越高，时间越快(短)。比如1关=1s,2关=900ms,3关=800ms

signals:
    void sigUpdateNextItem2(ItemType type, ItemDirection direction);
    void sigUpdateScore2(int nScore);
    void sigUpdateLevel2(int nSpeed);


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
};

#endif // GAMEAREA2_H
