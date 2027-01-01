#pragma once
#include <QWidget>

class BandpassGraph : public QWidget
{
    Q_OBJECT

    public:
        explicit BandpassGraph(QWidget *parent = nullptr);
        void setResponse(double newLow, double newHigh, double newGain);

    protected:
        void paintEvent(QPaintEvent *event) override;

    private:
        double xPos(double freq);
        double yPos(double db);
        double lowFreq = 0;
        double highFreq = 0;
        double gain = 0;
};