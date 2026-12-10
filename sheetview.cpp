#include "sheetview.h"
#include <QPainter>

SheetView::SheetView(QWidget *parent)
    : QWidget (parent)
{
    setMinimumSize(400, 220);
}

void SheetView::setSheetSize(double width, double height)
{
    sheetWidth = width;
    sheetHeight = height;
    update(); 
}
void SheetView::paintEvent(QPaintEvent *)
{
    if (sheetWidth <= 0 || sheetHeight <= 0)
    return;

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    const double margin = 30;
    double freeW = width() - 2 * margin;
    double freeH = height() - 2 * margin;
    double scale = qMin(freeW / sheetWidth, freeH / sheetHeight);
    QRectF sheet(margin, margin, sheetWidth * scale, sheetHeight * scale);

    painter.setPen(QPen(Qt::black, 2));
    painter.setBrush(QColor(222, 184, 135));
    painter.drawRect(sheet);

    painter.drawText(QRectF(sheet.left(), sheet.bottom() + 4, sheet.width(), 20),
Qt::AlignHCenter | Qt::AlignTop,
QString("%1 mm").arg(sheetWidth, 0, 'f', 0));

painter.save();
painter.translate(sheet.left() - 4, sheet.center().y());
painter.rotate(-90);
painter.drawText(QRectF(-sheet.height() / 2, -20, sheet.height(), 20),
Qt::AlignHCenter | Qt::AlignBottom,
QString("%1 mm").arg(sheetHeight, 0, 'f', 0));
painter.restore();
}