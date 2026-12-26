#include "crossoverview.h"
#include <QPainter>

CrossoverView::CrossoverView(QWidget *parent)
    : QWidget(parent)
{
    setFixedSize(440, 220);
}

void CrossoverView::setValues(double newCoil, double newCap, double newR1, double newR2, double newWooferCap, double newTweeterCoil)
{
    coil = newCoil;
    cap = newCap;
    r1 = newR1;
    r2 = newR2;
    wooferCap = newWooferCap;
    tweeterCoil = newTweeterCoil;
    update();
}


void CrossoverView::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    QColor lineColor = palette().color(QPalette::WindowText);
    painter.setPen(QPen(lineColor, 2));

    painter.drawEllipse(QPointF(40, 50), 4, 4);
    painter.drawEllipse(QPointF(40, 190), 4, 4);
    painter.drawText(QRectF(10, 40, 20, 20), Qt::AlignCenter,"+");
    painter.drawText(QRectF(10, 180, 20, 20), Qt::AlignCenter, "-");
    painter.drawText(QRectF(0, 110, 40, 20), Qt::AlignCenter, "AMP");

    painter.drawLine(QPointF(44, 50), QPointF(160, 50));
    painter.drawLine(QPointF(80, 50), QPointF(80, 130));
    painter.drawLine(QPointF(80, 130), QPointF(195, 130));

    for (int i = 0; i < 4; i++) {
        painter.drawArc(QRectF(160 + i * 20, 40, 20, 20), 0, 180 * 16);
    }
    painter.drawLine(QPointF(240, 50), QPoint(330, 50));
    painter.drawText(QRectF(140, 15, 120, 20), Qt::AlignCenter, QString("%1 mH").arg(coil, 0, 'f', 2));

    painter.drawLine(QPointF(195, 115), QPointF(195, 145));
    painter.drawLine(QPointF(205, 115), QPointF(205, 145));
    if (r1 > 0) {
        painter.drawLine(QPointF(205, 130), QPointF(240, 130));
        painter.drawRect(QRectF(240, 124, 40, 12));
        painter.drawText(QRectF(220, 104, 80, 20), Qt::AlignCenter, QString("%1 Ω").arg(r1, 0, 'f', 1));
        painter.drawLine(QPointF(280, 130), QPointF(330, 130));
        painter.drawLine(QPointF(300, 130), QPointF(300, 145));
        painter.drawRect(QRectF(294, 145, 12, 30));
        painter.drawText(QRectF(210, 150, 80, 20), Qt::AlignRight | Qt::AlignVCenter, QString("%1 Ω").arg(r2, 0, 'f', 1));
        painter.drawLine(QPointF(300, 175), QPointF(300, 190));
    } else {
        painter.drawLine(QPointF(205, 130), QPointF(330, 130));
    }
    painter.drawText(QRectF(140, 90, 120, 20), Qt::AlignCenter, QString("%1 µF").arg(cap, 0, 'f', 1));
    if (wooferCap > 0) {
        painter.drawLine(QPointF(285, 50), QPointF(285, 66));
        painter.drawLine(QPointF(275, 66), QPointF(295, 66));
        painter.drawLine(QPointF(275, 74), QPointF(295, 74));
        painter.drawLine(QPointF(285, 74), QPointF(285, 88));
        painter.drawLine(QPointF(277, 88), QPointF(293, 88));
        painter.drawLine(QPointF(280, 92), QPointF(290, 92));
        painter.drawText(QRectF(205, 60, 65, 20), Qt::AlignRight | Qt::AlignVCenter, QString("%1 µF").arg(wooferCap, 0, 'f', 1));
    }
    if (tweeterCoil > 0) {
        painter.drawLine(QPointF(222, 130), QPointF(222, 140));
        for (int i = 0; i < 3; i++) {
            painter.drawArc(QRectF(214, 140 + i * 13, 16, 13), 90 * 16, -100 *16);
        }
        painter.drawLine(QPointF(222, 179), QPointF(222, 190));
        painter.drawText(QRectF(140, 150, 75, 20), Qt::AlignRight | Qt::AlignVCenter, QString("%1 mH").arg(tweeterCoil, 0, 'f', 2));
    }
    int speakerY[2] = {50, 130};
    QString speakerName[2] = {"Woofer", "Tweeter"};
    if (tweeterCoil > 0) {
        speakerName[1] = "Tweeter -/+";
    }
    for (int i = 0; i < 2; i++) {
        int y = speakerY[i];
        painter.drawRect(QRectF(330, y - 8, 10, 16));
        QPolygonF cone;
        cone << QPointF(340, y - 8) << QPoint(356, y -20)
             << QPointF(356, y + 20) << QPointF(340, y + 8);
        painter.drawPolygon(cone);
        painter.drawLine(QPointF(356, y), QPointF(400, y));
        painter.drawText(QRectF(310, y + 20, 70, 20), Qt::AlignCenter, speakerName[i]);
        painter.drawText(QRectF(300, y + 20, 90, 20), Qt::AlignCenter, speakerName[i]);

    }
    painter.drawLine(QPointF(400, 50), QPoint(400, 190));
    painter.drawLine(QPointF(400, 190), QPoint(44, 190));

}