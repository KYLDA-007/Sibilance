#pragma once 
#include <QWidget>

class CrossoverGraph : public QWidget
{
    Q_OBJECT

    public:
        explicit CrossoverGraph(QWidget *parent = nullptr);
        void setCrossover(double newFreq, int newOrder);

    protected:
        void paintEvent(QPaintEvent *event) override;

    private:
        double xPos(double freq);
        double yPos(double db);
        double crossFreq = 0;
        int order = 0;
};