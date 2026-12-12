#pragma once

#include <QWidget>

class GraphView : public QWidget
{
    Q_OBJECT
    public:
        GraphView(QWidget *parent = nullptr);
        void setClosedBox(double newFc, double newQtc);
        void setVented(double newFs, double newQts, double newVas, double newVb, double newFb);

    protected:
        void paintEvent(QPaintEvent *event) override;

    private:
        double xPos(double freq);
        double yPos(double db);
        double fc = 0;
        double qtc = 0;
        double fs = 0;
        double qts = 0;
        double vas = 0;
        double vb = 0;
        double fb = 0;
};