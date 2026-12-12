#pragma once

#include <QWidget>

class GraphView : public QWidget
{
    Q_OBJECT
    public:
        GraphView(QWidget *parent = nullptr);
        void setClosedBox(double newFc, double newQtc);

    protected:
        void paintEvent(QPaintEvent *event) override;

    private:
        double xPos(double freq);
        double yPos(double db);
        double fc = 0;
        double qtc = 0;
};