#include "register.h"
#include "ui_register.h"
#include"loginwidget.h"
#include<QPainter>
#include<QPixmap>
class LoginWidget;
Register::Register(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Register)
{
    ui->setupUi(this);
    setFixedSize(1300,1000);
    QPixmap *pix = new QPixmap("D:/Qt/tetris2/images/register.png");
    QSize sz = ui->label_image->size();
    ui->label_image->setPixmap(pix->scaled(sz));
}

Register::~Register()
{
    delete ui;
}

void Register::on_pushButton_2_clicked()
{
    LoginWidget *w=new LoginWidget;
    w->show();
    this->close();
}

void Register::on_pushButton_clicked()
{
        Init_sqlite();
        QString username = ui->lineEdit->text();
        QString password = ui->lineEdit_2->text();
        QString surepass = ui->lineEdit_3->text();
        //判断密码是否一致
        if(password == surepass)
        {
            QString sql=QString("insert into user(username,password) values('%1','%2');")
                    .arg(username).arg(password);
            //创建执行语句对象
            QSqlQuery query;
            //判断执行结果
            if(!query.exec(sql))
            {
                qDebug()<<"insert into error";
                QMessageBox::information(this,"注册认证","该账户已存在！");
            }
            else
            {
                qDebug()<<"insert into success";
                QMessageBox::information(this,"注册认证","注册成功！");
                LoginWidget *w = new LoginWidget;
                w->show();
                this->close();
            }

        }else{
            QMessageBox::information(this,"注册认证","两次密码输入不一致");
        }

}
