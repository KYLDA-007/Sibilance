#include "graphview.h"
#include <QPainter>
#include <cmath>

GraphView::GraphView(QWidget *parent)
    : QWidget(parent)
    {
        setMinimumSize(400, 220);
    }
    double GraphView::xPos(double freq)
    {
        double graphWidth = width() - 80;
        double part = (std::log10(freq) - 1) / 2;
        return 50 + part * graphWidth;
    }
    double GraphView::yPos(double db)
    {
        double graphHeight = height() - 60;
        double part = (6 - db) / 36;
        return 30 + part * graphHeight;
    }
    void GraphView::paintEvent(QPaintEvent *)
    {
        QPainter painter(this);
        QColor textColor = palette().color(QPalette::WindowText);
        QList<int> freqs = {10, 20, 50, 100, 200, 500, 1000};
            for (int f : freqs) {
                painter.setPen(Qt::gray);
                painter.drawLine(xPos(f), yPos(6), xPos(f), yPos(-30));
                painter.setPen(textColor);
                painter.drawText(xPos(f) - 10, yPos(-30) + 18, QString::number(f));
            }
           for (int db = 6; db >= -30; db -= 6) {
            painter.setPen(Qt::gray);
            painter.drawLine(xPos(10), yPos(db), xPos(1000), yPos(db));
            painter.setPen(textColor);
            painter.drawText(xPos(10) - 30, yPos(db) + 5, QString::number(db));
           }
           painter.drawText(10, 18, "dB");
           painter.drawText(width() - 28, height() - 35, "Hz");  
    }