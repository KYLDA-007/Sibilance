#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    connect(ui->buttonPreamp, &QPushButton::clicked,
        this, &MainWindow::Preamps);


}

MainWindow::~MainWindow()
{
    delete ui;
}
void MainWindow::Preamps()
{
    ui-> stackedWidget-> setCurrentIndex(1);
}