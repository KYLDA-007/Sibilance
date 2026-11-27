#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QLabel>
#include <QPushButton>
#include <QBoxLayout>
#include <QStackedWidget>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    QLabel *label1 = new QLabel ("Sibilance");
    label1->setAlignment(Qt::AlignTop | Qt::AlignHCenter);
    QFont font = label1->font();
    font.setPointSize(70);
    label1->setFont(font);
    QPushButton *button1 = new QPushButton("pre-amps");
    QWidget *central = new QWidget;
    QVBoxLayout *layout = new QVBoxLayout(central);
    layout->addWidget(label1);
    layout->addWidget(button1);
    QWidget *page2 = new QWidget;
    QStackedWidget *pages = new QStackedWidget;
    pages->addWidget(central);
    pages->addWidget(page2);
    setCentralWidget(pages);
    connect(button1, &QPushButton::clicked, this, [pages](){
        pages->setCurrentIndex(1);
    });
}

MainWindow::~MainWindow()
{
    delete ui;
}
void MainWindow::Preamps()
{
    ui-> stackedWidget-> setCurrentIndex(1);
}