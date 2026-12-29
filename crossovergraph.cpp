#include "crossovergraph.h"
#include <QPainter>
#include <cmath>

CrossoverGraph::CrossoverGraph(QWidget *parent)
    : QWidget(parent)
    {
        setMinimumSize(400, 220);
    }

    void CrossoverGraph::setCrossover(double newFreq, int newOrder)
    {
        crossFreq = newFreq;
        order = newOrder;
        update();
    }

    double CrossoverGraph::xPos(double freq)
    {
        double graphWidth = width() - 80;
        double part = (std::log10(freq) - 2) / 2.3;
        return 50 + part * graphWidth;
    }

    double CrossoverGraph::yPos(double db)
    {
        double graphHeight = height() - 60;
        double part = (6 - db) / 36;
        return 30 + part * graphHeight;
    }
    
    void CrossoverGraph::paintEvent(QPaintEvent *)
    {
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);
        painter.fillRect(rect(), palette().color(QPalette::Base));
        QColor textColor = palette().color(QPalette::WindowText);

        QList<int> freqs = {100, 200, 500, 1000, 2000, 5000, 10000, 20000};
        QStringList names = {"100", "200", "500", "1K", "2K", "5K", "10K", "20K"};
        for (int i = 0; i < freqs.size(); i++) {
            painter.setPen(Qt::gray);
            painter.drawLine(QPointF(xPos(freqs[i]), yPos(6)),
        QPointF(xPos(freqs[i]), yPos(-30)));
            painter.setPen(textColor);
            painter.drawText(QPointF(xPos(freqs[i]) - 10, yPos(-30) + 18), names[i]);
        }
        for (int db = 6; db >= -30; db -= 6) {
            painter.setPen(Qt::gray);
            painter.drawLine(QPointF(xPos(100), yPos(db)), QPointF(xPos(20000), yPos(db)));
            painter.setPen(textColor);
            painter.drawText(QPointF(xPos(100) - 30, yPos(db) + 5), QString::number(db));
        }
        painter.drawText(10, 18, "dB");
        painter.drawText(width() - 28, height() - 35, "Hz");
    }