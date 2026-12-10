#pragma once
#include <QWidget>
class SheetView : public QWidget
{
    Q_OBJECT

public:
    explicit SheetView(QWidget *parent = nullptr);
    void setSheetSize(double width, double height);

    protected:
        void paintEvent(QPaintEvent *event) override;

    private:
        double sheetWidth = 2500;
        double sheetHeight = 1250;
};