#ifndef NEXTAREA2_H
#define NEXTAREA2_H

#include <QObject>
#include <QWidget>
#include"item.h"
class NextArea2 : public QWidget
{
    Q_OBJECT
public:
    explicit NextArea2(QWidget *parent = nullptr);

signals:
protected:
    void paintEvent(QPaintEvent *);

public slots:
    void slotUpdateNextItem2(ItemType t, ItemDirection direction);

private:
    Item mItem;
};

#endif // NEXTAREA2_H
