#pragma once

#include <QWidget>

class GraphView : public QWidget
{
    Q_OBJECT
    public:
        GraphView(QWidget *parent = nullptr);
    
    protected:
        void paintEvent(QPaintEvent *event) override;

    private:
        double xPos(double freq);
        double yPos(double db);
};