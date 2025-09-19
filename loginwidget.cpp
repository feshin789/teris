#include "loginwidget.h"
#include "ui_loginwidget.h"
#include<QPainter>
#include<QPixmap>
class PatternChoose;

void Init_sqlite() {
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName("users.db");
    if (!db.open()) {
        qDebug() << "Error: Connection with database failed: " << db.lastError().text();
    }

    // 创建表
    QString createTable=QString("create table if not exists user(id integer primary key autoincrement,"
                            "username ntext unique not NULL,"
                            "password ntext not NULL)");


    QSqlQuery query;

    if (!query.exec(createTable)){
        qDebug() << "Error: Unable to create table";
    }
    else{
        qDebug()<<"create table successfully";
    }
}

LoginWidget::LoginWidget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::LoginWidget)
{
    ui->setupUi(this);
    setFixedSize(1300,1000);
    QPixmap *pix = new QPixmap("D:/Qt/tetris2/images/login.png");
    QSize sz = ui->label_image->size();
    ui->label_image->setPixmap(pix->scaled(sz));



//    connect(ui->button_menu,&QPushButton::pressed,this,&LoginWidget::tomenu);
//    connect(ui->button_login,&QPushButton::clicked,this,&LoginWidget::userlogin);
//    connect(ui->button_register,&QPushButton::clicked,this,&LoginWidget::on_button_register_clicked);
    //初始化数据库
    Init_sqlite();

}

LoginWidget::~LoginWidget()
{
    delete ui;
}



void LoginWidget::on_button_register_clicked()
{

    s=new Register;
    s->show();
    this->hide();
}

void LoginWidget::on_button_menu_clicked()
{
    menu=new Menu;
    menu->show();
    this->hide();
}

void LoginWidget::on_button_login_clicked()
{
    Init_sqlite();
    QString username = ui->lineEdit->text();
    QString password = ui->lineEdit_2->text();

    QString sql=QString("select * from user where username='%1' and password='%2'")
                .arg(username).arg(password);
    //创建执行语句对象
    QSqlQuery query(sql);

    if(!query.next())
        {
            qDebug()<<"Login error";
           // QMessageBox::information(this,"登录认证","登录失败,账户或者密码错误");
            QMessageBox msgBox;
            msgBox.setWindowTitle("登录认证");
            msgBox.setText("登录失败,账户或者密码错误");
            msgBox.setIcon(QMessageBox::Critical); // 或者使用其他图标
            // 设置样式表
            msgBox.setStyleSheet("QLabel { color : black; background-color : white; }"); // 可能需要为其他组件也设置样式
            // 显示消息框
            msgBox.exec();
        }
        else
        {
            qDebug()<<"Login success";
            //QMessageBox::information(this,"登录认证","登录成功");
            QMessageBox msgBox;
            msgBox.setWindowTitle("登录认证");
            msgBox.setText("登录成功");
            msgBox.setIcon(QMessageBox::Information); // 或者使用其他图标
            // 设置样式表
            msgBox.setStyleSheet("QLabel { color : black; background-color : white; }"); // 可能需要为其他组件也设置样式
            // 显示消息框
            msgBox.exec();
            //登录成功后可以跳转到其他页面
            PatternChoose* w = new PatternChoose;
            w->show();
            this->close();
        }
}
