#include "doubleplayer.h"
#include "ui_doubleplayer.h"
#include<QPaintEvent>
#include<QPainter>
#include"gamearea.h"
#include<QMessageBox>

DoublePlayer::DoublePlayer(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::DoublePlayer)
{
    ui->setupUi(this);
    setFixedSize(2100,1200);
    connect(ui->gamearea1, &GameArea::sigUpdateScore,
            this, &DoublePlayer::slotUpdateScore1);
    connect(ui->gamearea1, &GameArea::sigUpdateLevel,
            this, &DoublePlayer::slotUpdateLevel1);
    connect(ui->gamearea1, &GameArea::sigUpdateNextItem,
            ui->nextarea1, &NextArea::slotUpdateNextItem);

    ui->gamearea1->NewGame();
    connect(ui->gamearea2, &GameArea2::sigUpdateScore2,
            this, &DoublePlayer::slotUpdateScore2);
    connect(ui->gamearea2, &GameArea2::sigUpdateLevel2,
            this, &DoublePlayer::slotUpdateLevel2);
    connect(ui->gamearea2, &GameArea2::sigUpdateNextItem2,
            ui->nextarea2, &NextArea2::slotUpdateNextItem2);

    ui->gamearea2->NewGame2();
    ui->pushButton->setStyleSheet("QPushButton { background-color: #2C2F3B; color: #FAC03D; }"
                                  "QPushButton:hover { background-color: #FAC03D; color: #2C2F3B; }");

    // 使用样式表来改变文本颜色
    ui->label->setStyleSheet("QLabel { color : #B13B2E; }");
    ui->labelscore1->setStyleSheet("QLabel { color : #B13B2E; }");
    ui->labelscore2->setStyleSheet("QLabel { color : #B13B2E; }");
    ui->labelspeed1->setStyleSheet("QLabel { color : #B13B2E; }");
    ui->labelspeed2->setStyleSheet("QLabel { color : #B13B2E; }");
    ui->label_3->setStyleSheet("QLabel { color : #B13B2E; }");
    ui->label_5->setStyleSheet("QLabel { color : #B13B2E; }");
    ui->label_7->setStyleSheet("QLabel { color : #B13B2E; }");
    ui->label_8->setStyleSheet("QLabel { color : #B13B2E; }");
    ui->label_9->setStyleSheet("QLabel { color : #B13B2E; }");
}

void DoublePlayer::slotUpdateScore1(int nScore)
{
    ui->labelscore1->setText(QString::number(nScore));
}

void DoublePlayer::slotUpdateLevel1(int nSpeed)
{
    ui->labelspeed1->setText(QString::number(nSpeed));
}
void DoublePlayer::slotUpdateScore2(int nScore)
{
    ui->labelscore2->setText(QString::number(nScore));
}

void DoublePlayer::slotUpdateLevel2(int nSpeed)
{
    ui->labelspeed2->setText(QString::number(nSpeed));
}

void DoublePlayer::keyPressEvent(QKeyEvent *e){
    ui->gamearea1->KeyPressed(e->key());
    ui->gamearea2->KeyPressed(e->key());
}
//void MainWindow::keyPressEvent(QKeyEvent *e)
//{
//    ui->widgetGameArea->KeyPressed(e->key());
//    QMainWindow::keyPressEvent(e);
//}
DoublePlayer::~DoublePlayer()
{
    delete ui;
}


void DoublePlayer::on_pushButton_clicked()
{
    this->close();
}

void DoublePlayer::paintEvent(QPaintEvent *event){
    QPainter paint(this);
    paint.drawPixmap(rect(),QPixmap(":/new/prefix1/images/bg2.png"));
}
