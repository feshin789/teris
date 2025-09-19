#include "nextarea2.h"

NextArea2::NextArea2(QWidget *parent) : QWidget(parent)
{

}
void NextArea2::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    switch(mItem.mType)
    {
    case ItemType_Line:{
        painter.setBrush(QColor("#477783"));
        painter.setPen(QPen(QColor("#FBF219"), 1));
        break;
    }
    case ItemType_T:{
        painter.setBrush(QColor("#F7C6B5"));
        painter.setPen(QPen(QColor("#FBF219"), 1));
        break;
    }
    case ItemType_L1:{
        painter.setBrush(QColor("#4B698F"));
        painter.setPen(QPen(QColor("#FBF219"), 1));
        break;
    }
    case ItemType_L2:{
        painter.setBrush(QColor("#95B5D3"));
        painter.setPen(QPen(QColor("#FBF219"), 1));
        break;
    }
    case ItemType_Square:{
        painter.setBrush(QColor("#856478"));
        painter.setPen(QPen(QColor("#FBF219"), 1));
        break;
    }
    case ItemType_Z:{
        painter.setBrush(QColor("#6992A1"));
        painter.setPen(QPen(QColor("#FBF219"), 1));
        break;
    }
    case ItemType_S:{
        painter.setBrush(QColor("#DCA0B2"));
        painter.setPen(QPen(QColor("#FBF219"), 1));
        break;
    }
    default:
        break;
    }

    int xStart = 80;    //为了绘制在显示下一个方块区域的中部
    int yStart = 10;
    int w = 20;
    int h = 20;
    for(QPoint pt : mItem.Points())
    {
        int x = xStart + pt.x() * w;
        int y = yStart + pt.y() * h;
        painter.drawRect(x, y, w, h);
    }

    update();
}

void NextArea2::slotUpdateNextItem2(ItemType type, ItemDirection direction)
{
    mItem.InitPoints(type, direction);
}
