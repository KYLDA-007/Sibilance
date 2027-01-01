#include "bandpassgraph.h"
#include <QPainter>
#include <cmath>

BandpassGraph::BandpassGraph(QWidget *parent)
    : QWidget(parent)
    {
        setMinimumSize(400, 220);
    }

    void BandpassGraph::setResponse(double newLow, double newHigh, double newGain)
    {
        lowFreq = newLow;
        highFreq = newHigh;
        gain = newGain;
        update();
    }
    double BandpassGraph::xPos(double freq)
    {
        double graphWidth = width() - 80;
        double part = (std::log10(freq) - 1) / 2;
        return 50 + part *graphWidth;
    }

    double BandpassGraph::yPos(double db)
    {
        double graphHeight = height() - 60;
        double part = (12 - db) / 36;
        return 30 + part * graphHeight;
    }

    void BandpassGraph::paintEvent(QPaintEvent *)
    {
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);
        painter.fillRect(rect(), palette().color(QPalette::Base));
        QColor textColor = palette().color(QPalette::WindowText);

        QList<int> freqs = {10, 20, 50, 100, 200, 500, 1000};
        for (int i = 0; i < freqs.size(); i++) {
            painter.setPen(Qt::gray);
            painter.drawLine(QPointF(xPos(freqs[i]), yPos(12)), QPointF(xPos(freqs[i]), yPos(-24)));
            painter.setPen(textColor);
            painter.drawText(QPointF(xPos(freqs[i]) - 10, yPos(-24) + 18), QString::number(freqs[i]));
        }
        for (int db = 12; db >= -24; db -=6) {
            painter.setPen(Qt::gray);
            painter.drawLine(QPointF(xPos(10), yPos(db)), QPointF(xPos(1000), yPos(db)));
            painter.setPen(textColor);
            painter.drawText(QPointF(xPos(10) - 30, yPos(db) + 5), QString::number(db));
        }
        painter.drawText(10, 18, "dB");
        painter.drawText(width() - 28, height() - 35, "Hz");
        if (lowFreq <= 0 || highFreq <= 0) {
            return;
        }
        painter.setPen(QPen(textColor, 1, Qt::DashLine));
        painter.drawLine(QPointF(xPos(lowFreq), yPos(12)), QPointF(xPos(lowFreq), yPos(-24)));
        painter.drawLine(QPointF(xPos(highFreq), yPos(12)), QPointF(xPos(highFreq), yPos(-24)));

        painter.setPen(QPen(QColor(0, 170, 255), 2));
        double lastX = 0;
        double lastY = 0;
        for (double f = 10; f <= 1000; f = f * 1.03) {
            double low = f / lowFreq;
            double high = f / highFreq;
            double highPass = low * low / std::sqrt(1 + low * low * low * low);
            double lowPass = 1 / std::sqrt(1 + high * high * high * high);
            double db = gain + 20 * std::log10(highPass * lowPass);
            if (db < -24) {
                db = -24;
            }
            double x = xPos(f);
            double y = yPos(db);
            if (f > 10) {
                painter.drawLine(QPointF(lastX, lastY), QPointF(x, y));
            }
            lastX = x;
            lastY = y;
        }
    }