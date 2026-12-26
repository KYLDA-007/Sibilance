#pragma once
#include <QWidget>
class CrossoverView : public QWidget
{
    Q_OBJECT
public:
        CrossoverView(QWidget *parent = nullptr);
        void setValues(double newCoil, double newCap, double newR1, double newR2, double newWooferCap, double newTweeterCoil);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    double coil = 0;
    double cap = 0;
    double r1 = 0;
    double r2 = 0;
    double wooferCap = 0;
    double tweeterCoil = 0;
};