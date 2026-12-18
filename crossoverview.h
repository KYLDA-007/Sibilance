#pragma once
#include <QWidget>
class CrossoverView : public QWidget
{
    Q_OBJECT
public:
        CrossoverView(QWidget *parent = nullptr);
        void setValues(double newCoil, double newCap);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    double coil = 0;
    double cap = 0;
};