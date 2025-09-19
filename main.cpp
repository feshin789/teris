#include "mainwindow.h"
#include <QApplication>
#include"menu.h"
#include"gameintroduce.h"
#include"loginwidget.h"
#include"rankinglist.h"
#include"patternchoose.h"
#include"register.h"
#include"gamecontinue.h"
int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    //MainWindow w;
    //GameIntroduce w;
    Menu w;
    //RankingList w;
    //LoginWidget w;
    //PatternChoose w;
    //GameContinue w;
    //Register w;
    w.show();
    return a.exec();

}
