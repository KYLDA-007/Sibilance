#include "roomview.h"
#include <QPainter>

RoomView::RoomView(QWidget *parent)
    : QWidget(parent)
{
    setMinimumSize(400, 200);
}
void RoomView::setRoom(double newLength, double newWidth, double newHeight)
{
    roomLength = newLength;
    roomWidth = newWidth;
    roomHeight = newHeight;
    update();
}
void RoomView::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.fillRect(rect(), palette().color(QPalette::Base));

    const double left = 70;
    const double right = 25;
    const double maxFreq = 300;
    double plotWidth = width() - left - right;
    double rowHeight = (height() - 40) / 3;
    double axisY = 10 + 3 * rowHeight;
    QColor textColor = palette().color(QPalette::WindowText);

    painter.setPen(textColor);
    painter.drawLine(QPointF(left, axisY), QPointF(left + plotWidth, axisY));
    for (int f = 0; f <= maxFreq; f += 50) {
        double x = left + f / maxFreq * plotWidth;
        painter.drawLine(QPointF(x, axisY), QPointF(x, axisY + 4));
        painter.drawText(QRectF(x - 30, axisY + 6, 60, 20), Qt::AlignHCenter | Qt::AlignTop, QString("%1 Hz").arg(f));
    }
    QStringList names = {"Length", "Width", "Height"};
    QList<double> sizes = {roomLength, roomWidth, roomHeight};
        for (int i = 0; i < 3; i++) {
            double top = 10 + i *rowHeight;
            painter.setPen(textColor);
            painter.drawText(QRectF(0, top, left - 10, rowHeight), Qt::AlignRight | Qt::AlignVCenter, names[i]);
                if (sizes[i] <= 0) {
                    continue;
                }
                painter.setPen(QPen(QColor(0, 170, 255), 3));
                for (int n = 1; n <= 20; n++) {
                    double f = n * 343 / (2 * sizes[i]);
                    if (f > maxFreq) {
                        break;
                    }
                    double x = left + f / maxFreq * plotWidth;
                    painter.drawLine(QPointF(x, top + 6), QPointF(x, top + rowHeight - 6));
                }
        }
}