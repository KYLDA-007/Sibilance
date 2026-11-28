#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QLabel>
#include <QPushButton>
#include <QBoxLayout>
#include <QStackedWidget>
#include <QFileDialog>
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QUrl>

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
    QPushButton *button1 = new QPushButton("Audio");
    button1->setFixedSize(150, 50);
    QWidget *central = new QWidget;
    QWidget *speakerdatabase = new QWidget;
    QVBoxLayout *layout = new QVBoxLayout(central);
    QVBoxLayout *layoutspeaker = new QVBoxLayout(speakerdatabase);
    QPushButton *speakers = new QPushButton("Speaker database");
    QPushButton *backfromspeakers = new QPushButton("back");
    backfromspeakers->setFixedSize(150, 50);
    layoutspeaker->addWidget(backfromspeakers, 0, Qt::AlignBottom | Qt::AlignHCenter);
    layoutspeaker->addWidget(speakers);
    layout->addWidget(label1);
    layout->addWidget(button1, 0, Qt::AlignBottom | Qt::AlignHCenter);
    layout->addWidget(speakers);
    QWidget *page2 = new QWidget;
    QLabel *label2 = new QLabel("Audio");
    label2->setAlignment(Qt::AlignTop | Qt::AlignHCenter);
    QFont font2 = label2->font();
    font2.setPointSize(60);
    label2->setFont(font2);
    QVBoxLayout *layout2 = new QVBoxLayout(page2);
    QPushButton *buttonBack = new QPushButton("back");
    QPushButton *buttonopen = new QPushButton("Open");
    QLabel *labelFile = new QLabel("No file");
    QPushButton *buttonplay = new QPushButton("Play");
    buttonplay->hide();
    QLabel *label3 = new QLabel("Choose your audio from devise.");
    QFont font3 = label3->font();
    font3.setPointSize(25);
    label3->setFont(font3);
    label3->setAlignment(Qt::AlignCenter);
    QMediaPlayer *player = new QMediaPlayer(this);
    QAudioOutput *audioOutput = new QAudioOutput(this);
    player->setAudioOutput(audioOutput);
    audioOutput->setVolume(0.5);
    buttonBack->setFixedSize(150, 50);
    layout2->addWidget(label2);
    layout2->addWidget(label3);
    layout2->addWidget(buttonopen, 0, Qt::AlignCenter);
    buttonopen->setFixedSize(200, 75);
    layout2->addWidget(labelFile);
    layout2->addWidget(buttonplay, 0, Qt::AlignCenter);
    buttonplay->setFixedSize(150, 50);
    layout2->addWidget(buttonBack, 0, Qt::AlignCenter);
    QStackedWidget *pages = new QStackedWidget;
    pages->addWidget(central);
    pages->addWidget(page2);
    pages->addWidget(speakerdatabase);
    setCentralWidget(pages);
    setStyleSheet (
        "QWidget {"
        " background-color: #1e1e1e;"
        " color: #e0e0e0;"
        "}"
        "QPushButton {"
        " border-radius: 12px;"
        " border: 1px solid #5a5a8a;"
        " padding: 12px;"
        " font-size: 25px;"
        "}"

        "QPushButton:hover {background-color: #60c242;}"
        "QPushButton:pressed {background-color: #287007;}"
    );
    connect(button1, &QPushButton::clicked, this, [pages](){
        pages->setCurrentIndex(1);
    });
    connect(buttonBack, &QPushButton::clicked, this, [pages](){
        pages->setCurrentIndex(0);
    });
    connect(speakers, &QPushButton::clicked, this, [pages](){
        pages->setCurrentIndex(2);
    });
    connect(backfromspeakers, &QPushButton::clicked, this, [pages](){
        pages->setCurrentIndex(0);
    });
    connect(buttonopen, &QPushButton::clicked, this, [this, labelFile, player, buttonplay] () {
        QString path = QFileDialog::getOpenFileName(
            this, "Open audio file", QString(),
            "Audio files (*.mp3 *.wav *.ogg *.flac)");

            if (path.isEmpty()) {
                return;
            }
            labelFile->setText(path);
            player->setSource(QUrl::fromLocalFile(path));
            buttonplay-> setText("Play");
            buttonplay->show();
    });
    connect(buttonplay, &QPushButton::clicked, this, [player, buttonplay](){
        if (player->playbackState() == QMediaPlayer::PlayingState) {
            player->pause();
            buttonplay->setText("Play");
        } else {
            player->play();
            buttonplay->setText("Pause");
        }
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