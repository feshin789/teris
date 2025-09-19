#include "mainwindow.h"
#include "ui_mainwindow.h"
#include<QPaintEvent>
#include<QPainter>
#include"GameArea.h"
#include<QMessageBox>
#include<QDebug>
int highscore=0;

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setFixedSize(1500, 1200);
    ui->button_menu->setStyleSheet("QPushButton { background-color: #477783; color: #EAEEF1; }"
                                   "QPushButton:hover { background-color: #EAEEF1; color: #477783; }");
//    connect(ui->button_menu,&QPushButton::pressed,this,MainWindow::tomenu);
    //开发音乐功能
    playlist=new QMediaPlaylist;
    player=new QMediaPlayer;
    playlist->addMedia(QUrl::fromLocalFile("D:/Qt/Tetris/Media/1.mp3"));
    playlist->addMedia(QUrl::fromLocalFile("D:/Qt/Tetris/Media/2.mp3"));
    playlist->addMedia(QUrl::fromLocalFile("D:/Qt/Tetris/Media/3.mp3"));
    playlist->addMedia(QUrl::fromLocalFile("D:/Qt/Tetris/Media/4.mp3"));
    playlist->addMedia(QUrl::fromLocalFile("D:/Qt/Tetris/Media/5.mp3"));
    playlist->setCurrentIndex(0);
    playlist->setPlaybackMode(QMediaPlaylist::Loop);
    player->setPlaylist(playlist);
    ui->checkBox->setChecked(true);
    connect(ui->checkBox,&QCheckBox::stateChanged,this,MainWindow::on_checkBox_stateChanged);
    //记录游戏开始时间，暂停时不停止
    timer=new QTimer(this);
    connect(timer, &QTimer::timeout, this, &MainWindow::onTimerTimeout);
    timer->start(1000);
    //widgetGameArea 和 widgetNextArea 已在界面设计器内由普通QWidget分别提升成GameArea和NextArea
    //GameArea: 游戏区域
    //NextArea: 显示下个item的widget
    // 使用样式表来改变文本颜色
    ui->label->setStyleSheet("QLabel { color : #477783; }");
    ui->labelScore->setStyleSheet("QLabel { color : #477783; }");
    ui->labelSpeed->setStyleSheet("QLabel { color : #477783; }");
    ui->labelTime->setStyleSheet("QLabel { color : #477783; }");
    ui->label_2->setStyleSheet("QLabel { color : #477783; }");
    ui->label_3->setStyleSheet("QLabel { color : #477783; }");
    ui->label_4->setStyleSheet("QLabel { color : #477783; }");
    ui->label_5->setStyleSheet("QLabel { color : #477783; }");
    ui->label_6->setStyleSheet("QLabel { color : #EAEEF1; }");
    ui->label_HighScore->setStyleSheet("QLabel { color : #EAEEF1; }");
    connect(ui->widgetGameArea, &GameArea::sigUpdateScore, this, &MainWindow::slotUpdateScore);
    connect(ui->widgetGameArea, &GameArea::sigUpdateLevel, this, &MainWindow::slotUpdateLevel);
    connect(ui->widgetGameArea, &GameArea::sigUpdateNextItem, ui->widgetNextArea, &NextArea::slotUpdateNextItem);
    connect(ui->widgetGameArea, &GameArea::sigUpdateHighscore,this,&MainWindow::slotUpdateHighscore);
    //游戏主运行逻辑在GameArea内，不过按键消息因为是MainWindow接受，通过ui->widgetGameArea->KeyPressed()函数调用传递下去
    //GameArea通过信号sigUpdateScore、sigUpdateLevel 通知MainWindow更新界面的得分和关卡
    //GameArea通过信号sigUpdateNextItem 通知 NextArea 刷新下一个元素
    ui->widgetGameArea->NewGame();
    ui->pushButton->setStyleSheet("QPushButton { background-color: #477783; color: #EAEEF1; }"
                                  "QPushButton:hover { background-color: #EAEEF1; color: #477783; }");
    ui->pushButton_3->setStyleSheet("QPushButton { background-color: #477783; color: #EAEEF1; }"
                                    "QPushButton:hover { background-color: #EAEEF1; color: #477783; }");
//    connect(ui->pushButton,&QPushButton::pressed,this,&MainWindow::restart);
//    connect(ui->pushButton_3,&QPushButton::pressed,this,&MainWindow::GameOver);
    sortHistoryFromFile("D:/Qt/tetris2/HighScore/highscore.txt","D:/Qt/tetris2/HighScore/highestscore.txt");
    updatehighscore();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::keyPressEvent(QKeyEvent *e)
{
    ui->widgetGameArea->KeyPressed(e->key());
    QMainWindow::keyPressEvent(e);
}

void MainWindow::slotUpdateScore(int nScore)
{
    ui->labelScore->setText(QString::number(nScore));
}

void MainWindow::slotUpdateLevel(int nSpeed)
{
    ui->labelSpeed->setText(QString::number(nSpeed));
}

void MainWindow::slotUpdateHighscore(int nhighscore){
    saveHistoryToFile(nhighscore,"D:/Qt/tetris2/HighScore/highscore.txt");
}

void MainWindow::paintEvent(QPaintEvent *event){
    QPainter paint(this);
    paint.drawPixmap(rect(),QPixmap(":/new/prefix1/images/bg2.png"));
}

void MainWindow::on_checkBox_stateChanged(int arg1)
{
    if(arg1==Qt::Checked)
        player->play();
    else
        player->stop();
}

void MainWindow::onTimerTimeout(){
    // 更新秒数
    seconds++;
    ui->labelTime->setText(QString::number(seconds) + "s");
}


void MainWindow::on_button_menu_clicked()
{
    timer->stop();
    Menu* menu=new Menu;
    menu->show();
    this->hide();
}

void MainWindow::on_pushButton_clicked()
{
    ui->widgetGameArea->NewGame();
    seconds=0;
}
void MainWindow::on_pushButton_3_clicked()
{
    this->close();
    timer->stop();

    // 假设这是当前的游戏进度
    GameProgress currentProgress = {ui->labelSpeed->text().toInt(), ui->labelScore->text().toInt()};
    // 保存到文件
    saveGameProgress("game_progress.dat", currentProgress);
}
void MainWindow::saveGameProgress(const QString &fileName, const GameProgress &progress) {
    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly)) {
        qDebug() << "Cannot open file for writing:" << file.errorString();
        return;
    }

    QDataStream out(&file);
    // 可以在这里写入版本信息，以便之后检查兼容性
    out << progress;
    file.close();
}

GameProgress MainWindow::loadGameProgress(const QString &fileName) {
    GameProgress progress;
    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly)) {
        qDebug() << "Cannot open file for reading:" << file.errorString();
        return progress; // 返回一个默认或空的游戏进度对象
    }

    QDataStream in(&file);

    in >> progress;
    file.close();

    return progress;
}


void MainWindow::updatehighscore(){
    highscore=loadHistoryFromFile("D:/Qt/tetris2/HighScore/highestscore.txt");
    ui->label_HighScore->setText(QString::number(highscore));
}
// 保存历史记录到文件
void MainWindow::saveHistoryToFile(const int& score, const QString& filePath) {
    QFile file(filePath);
    if (file.open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text)) {
        QTextStream out(&file);
        out << score<<"\n";
        file.close();
    }
    else{
        qDebug()<<"文件打开失败";
    }
}
// 排序
void MainWindow::sortHistoryFromFile(const QString& InputPath,const QString& outputPath) {
        QFile file(InputPath);
        if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
            qDebug() << "Cannot open file for reading:" << InputPath;
            return;
        }

        QVector<int> numbers;
        QTextStream in(&file);
        while (!in.atEnd()) {
            bool ok;
            int number = in.readLine().toInt(&ok);
            if (ok) {
                numbers.append(number);
            }
        }
        file.close();

        // 使用std::sort进行排序，这里使用std::greater<int>进行从大到小排序
        std::sort(numbers.begin(), numbers.end(), std::greater<int>());

        // 将排序后的数据写入新文件
        QFile outputFile(outputPath);
        if (!outputFile.open(QIODevice::WriteOnly | QIODevice::Text)) {
            qDebug() << "Cannot open file for writing:" << outputPath;
            return;
        }

        QTextStream out(&outputFile);
        for (int number : numbers) {
            out << number << "\n";
        }
        qDebug() << "Data sorted and written successfully.";

}
//从文件读取历史记录
int MainWindow::loadHistoryFromFile(const QString &filepath){
    QFile file(filepath);
    int score;
    QTextStream in(&file);
    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        score=in.readLine().toInt();
    }
    return score;
}



