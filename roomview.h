#pragma once
#include <QWidget>

class RoomView : public QWidget
{
    Q_OBJECT

public:
    explicit RoomView(QWidget *parent = nullptr);
    void setRoom(double newLength, double newWidth, double newHeight);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    double roomLength = 0;
    double roomWidth = 0;
    double roomHeight = 0;
};