#include "graphview.h"
#include <QPainter>
#include <cmath>

GraphView::GraphView(QWidget *parent)
    : QWidget(parent)
    {
        setMinimumSize(400, 220);
    }
    void GraphView::setClosedBox(double newFc, double newQtc)
    {
        fc = newFc;
        qtc = newQtc;
        update();
    }
    void GraphView::setVented(double newFs, double newQts, double newVas, double newVb, double newFb)
    {
        fs = newFs;
        qts = newQts;
        vas = newVas;
        vb = newVb;
        fb = newFb;
        update();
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
           if (fc > 0) {
            painter.setPen(QPen(QColor(0, 170, 255), 2));
            double lastX = 0;
            double lastY = 0;
            for (double f = 10; f <= 1000; f = f * 1.05) {
                double r = f / fc;
                double a = 1 - r * r;
                double b = r / qtc;
                double gain = r * r / std::sqrt(a * a + b * b);
                double db = 20 * std::log10(gain);
                if (db < -30)
                   (db = -30);
                if (db > 6)
                   (db = 6);
                double x = xPos(f);
                double y = yPos(db);
                if (f > 10)
                    painter.drawLine(lastX, lastY, x, y);
                lastX = x;
                lastY = y;
            }
            painter.setPen(textColor);
           }
           if (fb > 0) {
            painter.setPen(QPen(QColor(255, 140, 0), 2));
            double ql = 7;
            double h = fb / fs;
            double alpha = vas / vb;
            double a = h * h;
            double b = a / qts + h / ql;
            double c = 1 + a + alpha + h / (qts * ql);
            double d = 1 / qts + h / ql;
            double lastX = 0;
            double lastY = 0;
            for (double f = 10; f <= 1000; f = f * 1.05) {
                double r = f / fs;
                double r2 = r * r;
                double re = r2 * r2 - c * r2 + a;
                double im = r * (d * r2 - b);
                double gain = r2 * r2 / std::sqrt(re * re + im * im);
                double db = 20 * std::log10(gain);
                if (db < -30)
                    db = -30;
                if (db > 6)
                    db = 6;
                double x = xPos(f);
                double y = yPos(db);
                if (f > 10)
                    painter.drawLine(lastX, lastY, x, y);
                lastX = x;
                lastY = y;
            }
            painter.setPen(textColor);
           }
           if (fc > 0) {
            painter.setPen(QColor(0, 170, 255));
            painter.drawText(xPos(1000) - 90, yPos(-24), "Closed box");
           }
           if (fb > 0) {
                painter.setPen(QColor(255, 140, 0));
                painter.drawText(xPos(1000) - 90, yPos(-24) + 18, "Bass reflex");
           }
           painter.setPen(textColor);
           painter.drawText(10, 18, "dB");
           painter.drawText(width() - 28, height() - 35, "Hz");  
    }