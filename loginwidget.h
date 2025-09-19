#ifndef LOGINWIDGET_H
#define LOGINWIDGET_H

#include <QWidget>
#include<QMessageBox>
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>
#include <QDebug>

#include"menu.h"
#include"patternchoose.h"
#include"register.h"
class Register;
class Menu;

void Init_sqlite();

namespace Ui {
class LoginWidget;
}

class LoginWidget : public QWidget
{
    Q_OBJECT

public:
    explicit LoginWidget(QWidget *parent = nullptr);
    ~LoginWidget();


signals:

public slots:



private slots:
    void on_button_register_clicked();

    void on_button_menu_clicked();

    void on_button_login_clicked();

private:
    Ui::LoginWidget *ui;
    Menu* menu;
    Register *s;



};

#endif // LOGINWIDGET_H
