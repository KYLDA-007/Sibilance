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
void SheetView::setKerf(double newKerf)
{
    kerf = newKerf;
    update();
}
void SheetView::setPanels(const QList<Panel> &newPanels)
{
    panels = newPanels;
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
    painter.setPen(QPen(Qt::black, 1));
    painter.setBrush(QColor(250, 235, 205));
    double x = 0;
    double y = 0;
    double rowHeight = 0;
    int missing = 0;
    for (const Panel &p : panels) {
        if (x > 0 && x + p.width > sheetWidth) {
            x = 0;
            y += rowHeight + kerf;
            rowHeight = 0;
        }
        if (x + p.width > sheetWidth || y + p.height > sheetHeight) {
            missing++;
            continue;
        }
        QRectF rect(sheet.left() + x * scale, sheet.top() + y * scale, p.width * scale, p.height * scale);
        painter.drawRect(rect);
        painter.drawText(rect, Qt::AlignCenter, QString("%1\n%2 x %3").arg(p.name).arg(p.width, 0, 'f', 0).arg(p.height, 0, 'f', 0));
        x += p.width + kerf;
        rowHeight = qMax(rowHeight, p.height);
    }
    painter.setPen(palette().color(QPalette::WindowText));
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
if (missing > 0) {
    painter.setPen(Qt::red);
    painter.drawText(QRectF(sheet.left(), 4, width() - 2 * margin, 20),
Qt::AlignLeft | Qt::AlignVCenter, QString("%1 panels do not fit").arg(missing));
}
}