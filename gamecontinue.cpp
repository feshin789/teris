#include "gamecontinue.h"
#include "ui_gamecontinue.h"

GameContinue::GameContinue(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::GameContinue)
{
    ui->setupUi(this);
    setFixedSize(1500,1200);
    connect(ui->widgetGameArea, &GameArea::sigUpdateScore, this, &GameContinue::slotUpdateScore);
    connect(ui->widgetGameArea, &GameArea::sigUpdateLevel, this, &GameContinue::slotUpdateLevel);
    connect(ui->widgetGameArea, &GameArea::sigUpdateNextItem, ui->widgetNextArea, &NextArea::slotUpdateNextItem);

    ui->widgetGameArea->ContinueGame();

    ui->labelScore->setText(QString::number(readInformation("D:/Qt/tetris2/continue/score.txt")));
    ui->labelSpeed->setText(QString::number(readInformation("D:/Qt/tetris2/continue/level.txt")));
}

GameContinue::~GameContinue()
{
    delete ui;
}
void GameContinue::keyPressEvent(QKeyEvent *e)
{
    ui->widgetGameArea->KeyPressed(e->key());

}

void GameContinue::slotUpdateScore(int nScore)
{
    ui->labelScore->setText(QString::number(nScore));
}

void GameContinue::slotUpdateLevel(int nSpeed)
{
    ui->labelSpeed->setText(QString::number(nSpeed));
}

int GameContinue::readInformation(const QString& filepath){
    QFile file(filepath);
    int data;
    QTextStream in(&file);
    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        data=in.readLine().toInt();
    }
    return data;
}
void GameContinue::paintEvent(QPaintEvent *event){
    QPainter painter(this);
    painter.drawPixmap(rect(),QPixmap("D:/Qt/tetris2/images/bg9.webp"));
}

void GameContinue::on_pushButton_clicked()
{
    this->close();
}
