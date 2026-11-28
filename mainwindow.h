#pragma once

#include <QMainWindow>
#include <QPushButton>
#include <QStackedWidget>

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

    private slots:
        void Preamps();

private:
    Ui::MainWindow *ui;
    QStackedWidget *pages;
    QWidget *createMainPage();
    QWidget *createAudioPage();
    QWidget *createSpeakerPage();
};
