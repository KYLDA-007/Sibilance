#pragma once

#include <QMainWindow>
#include <QPushButton>
#include <QStackedWidget>

struct Speaker
{
    QString name;
    QString brand;
    double impedance = 8;
    double power = 0;
    double sensitivity = 0;
    double fs = 0;
    double qts = 0;
    double vas = 0;
};
struct Panel {
    QString name;
    double width = 0;
    double height = 0;
};

QT_BEGIN_NAMESPACE
namespace Ui {
    class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    Ui::MainWindow *ui;
    QStackedWidget *pages;
    QList<Speaker> speakerData;
    QWidget *createMainPage();
    QWidget *createAudioPage();
    QWidget *createSpeakerPage();
    QWidget *createBoxPage();
    QWidget *createVentedPage();
    QString speakersFilePath() const;
    void saveSpeakers();
    void loadSpeakers();
};
