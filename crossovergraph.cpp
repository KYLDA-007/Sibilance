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
        if (crossFreq <= 0) {
            return;
        }

        painter.setPen(QPen(textColor, 1, Qt::DashLine));
        painter.drawLine(QPointF(xPos(crossFreq), yPos(6)), QPointF(xPos(crossFreq), yPos(-30)));

        double lastX = 0;
        double lastWoofer = 0;
        double lastTweeter = 0;
        for (double f = 100; f <= 20000; f = f * 1.03) {
            double r = f / crossFreq;
            double woofer = 0;
            double tweeter = 0;
            if (order == 0) {
                woofer = 1 / std::sqrt(1 + r * r);
                tweeter = r / std::sqrt(1 + r * r);
            } else {
                woofer = 1 / (1 + r * r);
                tweeter = r * r / (1 + r * r );
            }
            double wooferDb = 20 * std::log10(woofer);
            double tweeterDb = 20 * std::log10(tweeter);
            if (wooferDb < -30) {
                wooferDb = -30;
            }
            if (tweeterDb < -30) {
                tweeterDb = -30;
            }
            double x = xPos(f);
            double wooferY = yPos(wooferDb);
            double tweeterY = yPos(tweeterDb);
            if (f > 100) {
                painter.setPen(QPen(QColor(0, 170, 255), 2));
                painter.drawLine(QPointF(lastX, lastWoofer), QPointF(x, wooferY));
                painter.setPen(QPen(QColor(255, 140, 0), 2));
                painter.drawLine(QPointF(lastX, lastTweeter), QPointF(x, tweeterY)); 
            }
            lastX = x;
            lastWoofer = wooferY;
            lastTweeter = tweeterY;
        }
        painter.setPen(QPen(QColor(80, 200, 120), 2, Qt::DashLine));
        painter.drawLine(QPointF(xPos(100), yPos(0)), QPointF(xPos(20000), yPos(0)));

       painter.setPen(QColor(0, 170, 255));
       painter.drawText(QPointF(xPos(100) + 10, yPos(3)), "Woofer");
       painter.setPen(QColor(255, 140, 0));
       painter.drawText(QPointF(xPos(100) + 80, yPos(3)), "Tweeter");
       painter.setPen(QColor(80, 200, 120));
       painter.drawText(QPointF(xPos(100) + 150, yPos(3)), "Together");
    }