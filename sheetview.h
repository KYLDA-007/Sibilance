#pragma once
#include <QWidget>
#include <QList>
#include "panel.h"
class SheetView : public QWidget
{
    Q_OBJECT

public:
    explicit SheetView(QWidget *parent = nullptr);
    void setSheetSize(double width, double height);
    void setPanels(const QList<Panel> &newPanels);
    void setKerf(double newKerf);

    protected:
        void paintEvent(QPaintEvent *event) override;

    private:
        double sheetWidth = 2500;
        double sheetHeight = 1250;
        double kerf = 4;
        QList<Panel> panels;
};