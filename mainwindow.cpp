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
#include <QListWidget>
#include <QFormLayout>
#include <QLineEdit>
#include <QDoubleSpinBox>
#include <QSpinBox>
#include <QMessageBox>
#include <cmath>
#include <QGridLayout>
#include <QComboBox>
#include <QFile>
#include <QDir>
#include <QStandardPaths>
#include <QJsonArray>
#include <QJsonObject>
#include <QJsonDocument>
#include <QPdfWriter>
#include <QTextDocument>
#include "sheetview.h"
#include "graphview.h"
#include "crossoverview.h"

static QLabel *info(const QString &text, const QString &tip) {
    QLabel *label = new QLabel(text + " ⓘ:");
    label->setToolTip(tip);
    return label;
}
static QList<Panel> cuttingList(double w, double h, double d, double t) 
{
    double outerW = w + 2 * t;
    double outerH = h + 2 * t;
    QList<Panel> panels;
    panels.append({"Front", outerW, outerH});
    panels.append({"Back", outerW, outerH});
    panels.append({"Side", d, outerH});
    panels.append({"Side", d, outerH});
    panels.append({"Top", w, d});
    panels.append({"Bottom", w, d});
    return panels;
}

static QString panelsText(const QList<Panel> &panels)
{
    QString text;
    for (const Panel &p : panels) {
        text += QString("%1: %2 x %3 mm\n")
            .arg(p.name)
            .arg(p.width, 0, 'f', 0)
            .arg(p.height, 0, 'f', 0);
    }
    return text.trimmed();
}
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    loadSpeakers();
   
    pages = new QStackedWidget;
    pages->addWidget(createMainPage());
    pages->addWidget(createAudioPage());
    pages->addWidget(createSpeakerPage());
    pages->addWidget(createBoxPage());
    pages->addWidget(createVentedPage());
    pages->addWidget(createAmpPage());
    pages->addWidget(createCrossoverPage());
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
        "#tile {font-size: 22px; border-radius: 20px; }"
        "QPushButton:hover {background-color: #60c242;}"
        "QPushButton:pressed {background-color: #287007;}"
        "QToolTip {background-color: #2b2b3a; color: #e0e0e0; border: 1px solid #5a5a8a; padding: 6px; font-size: 14px;}"
    );
}

MainWindow::~MainWindow()
{
    delete ui;
}
QWidget *MainWindow::createMainPage()
{
    QLabel *label1 = new QLabel ("Sibilance");                  
    label1->setAlignment(Qt::AlignTop | Qt::AlignHCenter);
    QFont font = label1->font();
    font.setPointSize(70);
    label1->setFont(font);                                         
    QPushButton *button1 = new QPushButton("Audio");
    QWidget *central = new QWidget;
    QVBoxLayout *layout = new QVBoxLayout(central);
    QPushButton *speakers = new QPushButton("Speaker\ndatabase");
    QPushButton *box = new QPushButton("Box\ncalculator");
    button1->setFixedSize(220, 160);
    speakers->setFixedSize(220, 160);
    box->setFixedSize(220, 160);
    button1->setObjectName("tile");
    speakers->setObjectName("tile");
    box->setObjectName("tile");
    QPushButton *vented = new QPushButton("Bass\nreflex");
    vented->setFixedSize(220, 160);
    vented->setObjectName("tile");
    QPushButton *amp = new QPushButton("Amplifier");
    amp->setFixedSize(220, 160);
    amp->setObjectName("tile");
    QPushButton *cross = new QPushButton("Crossover");
    cross->setFixedSize(220, 160);
    cross->setObjectName("tile");
    QGridLayout *grid = new QGridLayout;
    grid->setSpacing(20);
    grid->addWidget(button1, 0, 0);
    grid->addWidget(speakers, 0, 1);
    grid->addWidget(box, 0, 2);
    grid->addWidget(vented, 0, 3);
    grid->addWidget(amp, 1, 0);
    grid->addWidget(cross, 1, 1);
    layout->addWidget(label1);
    layout->addLayout(grid);
    layout->setAlignment(grid, Qt::AlignHCenter);
    layout->addStretch();
    connect(button1, &QPushButton::clicked, this, [this](){
        pages->setCurrentIndex(1);
    });

    connect(speakers, &QPushButton::clicked, this, [this](){
        pages->setCurrentIndex(2);
    });
      connect(box, &QPushButton::clicked, this, [this]() {
        pages->setCurrentIndex(3);
    });
    connect(vented, &QPushButton::clicked, this, [this](){
        pages->setCurrentIndex(4);
    });
    connect(amp, &QPushButton::clicked, this, [this](){
        pages->setCurrentIndex(5);
    });
    connect(cross, &QPushButton::clicked, this, [this](){
        pages->setCurrentIndex(6);
    });

    return central;
}
QWidget *MainWindow::createAudioPage()
{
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
    QLabel *label3 = new QLabel("Choose your audio from device.");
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
    connect(buttonBack, &QPushButton::clicked, this, [this](){
        pages->setCurrentIndex(0);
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

    return page2;
}
QWidget *MainWindow::createSpeakerPage()
{   

    QWidget *speakerdatabase = new QWidget;
    QLabel *titlespeakers = new QLabel("Speakers database");
    QVBoxLayout *layoutspeaker = new QVBoxLayout(speakerdatabase);
    QPushButton *backfromspeakers = new QPushButton("back");
    backfromspeakers->setFixedSize(150, 50);
    QListWidget *speakerList = new QListWidget;
    for (const Speaker &s : speakerData) {
        speakerList->addItem(s.name);
    }
    QPushButton *addSpeaker = new QPushButton("add");
    addSpeaker->setFixedSize(150, 50);
    QPushButton *deleteSpeaker = new QPushButton("delete");
    deleteSpeaker->setFixedSize(150, 50);
    QLineEdit *nameEdit = new QLineEdit;
    QLineEdit *brandEdit = new QLineEdit;
    QDoubleSpinBox *impedanceEdit = new QDoubleSpinBox;
    impedanceEdit->setRange(0, 100);
    impedanceEdit->setSuffix(" Ω");
    QDoubleSpinBox *powerEdit = new QDoubleSpinBox;
    powerEdit->setRange(0, 10000);
    powerEdit->setSuffix(" W");
    QDoubleSpinBox *sensitivityEdit = new QDoubleSpinBox;
    sensitivityEdit->setRange(0, 150);
    sensitivityEdit->setSuffix(" dB");
    QDoubleSpinBox *fsEdit = new QDoubleSpinBox;
    fsEdit->setRange(0, 500);
    fsEdit->setSuffix(" Hz");
    QDoubleSpinBox *qtsEdit = new QDoubleSpinBox;
    qtsEdit->setRange(0, 2);
    qtsEdit->setDecimals(3);
    qtsEdit->setSingleStep(0.01);
    QDoubleSpinBox *vasEdit = new QDoubleSpinBox;
    vasEdit->setRange(0, 1000);
    vasEdit->setSuffix(" l");
    QFormLayout *form = new QFormLayout;
    form->addRow("Name:", nameEdit);
    form->addRow("Brand:", brandEdit);
    form->addRow("Impedance:", impedanceEdit);
    form->addRow("Power:", powerEdit);
    form->addRow("Sensitivity:", sensitivityEdit);
    form->addRow("Fs:", fsEdit);
    form->addRow("Qts:", qtsEdit);
    form->addRow("Vas:", vasEdit);
     QPushButton *saveSpeaker = new QPushButton("Save");
    form->addRow(saveSpeaker);
    QHBoxLayout *row = new QHBoxLayout;
    row->addWidget(speakerList);
    row->addLayout(form);
    QHBoxLayout *buttonsRow = new QHBoxLayout;
    buttonsRow->addWidget(addSpeaker);
    buttonsRow->addWidget(deleteSpeaker);
    layoutspeaker->addLayout(buttonsRow);
    layoutspeaker->setAlignment(buttonsRow, Qt::AlignHCenter);
    layoutspeaker->addLayout(row);
    titlespeakers->setAlignment(Qt::AlignCenter);
    layoutspeaker->insertWidget(0, titlespeakers);
    layoutspeaker->addWidget(backfromspeakers, 0, Qt::AlignBottom | Qt::AlignHCenter);
    QFont font4 = titlespeakers->font();
    font4.setPointSize(60);
    titlespeakers->setFont(font4);
  

    
     connect(backfromspeakers, &QPushButton::clicked, this, [this](){
        pages->setCurrentIndex(0);    
    });  
    connect(addSpeaker, &QPushButton::clicked, this,
        [=](){
        Speaker s;
        s.name = nameEdit->text().trimmed();
        if (s.name.isEmpty()) {
            s.name = "New speaker";
        }
        s.brand = brandEdit->text();
        s.impedance = impedanceEdit->value();
        s.power = powerEdit->value();
        s.sensitivity = sensitivityEdit->value();
        s.fs = fsEdit->value();
        s.qts = qtsEdit->value();
        s.vas = vasEdit->value();
        speakerData.append(s);
        speakerList->addItem(s.name);
        speakerList->setCurrentRow(speakerList->count() - 1);
        saveSpeakers();
    });
    connect(speakerList, &QListWidget::currentRowChanged, this,
        [=](int row){
            if (row < 0) {
                return;
            }
            const Speaker &s = speakerData[row];
            nameEdit->setText(s.name);
            brandEdit->setText(s.brand);
            impedanceEdit->setValue(s.impedance);
            powerEdit->setValue(s.power);
            sensitivityEdit->setValue(s.sensitivity);
            fsEdit->setValue(s.fs);
            qtsEdit->setValue(s.qts);
            vasEdit->setValue(s.vas);
        });
                    connect(saveSpeaker, &QPushButton::clicked, this,
                [=](){
                    int row = speakerList->currentRow();
                    if (row < 0) {
                        return;
                    }
                    Speaker &s = speakerData[row];
                    s.name = nameEdit->text().trimmed();
                    if (s.name.isEmpty()) {
                        s.name = "New speaker";
                        nameEdit->setText(s.name);
                    }
                    s.brand = brandEdit->text();
                    s.impedance = impedanceEdit->value();
                    s.power = powerEdit->value();
                    s.sensitivity = sensitivityEdit->value();
                    s.fs = fsEdit->value();
                    s.qts = qtsEdit->value();
                    s.vas = vasEdit->value();
                    speakerList->item(row)->setText(s.name);
                    saveSpeakers();
                });

                connect(deleteSpeaker, &QPushButton::clicked, this, [=](){
        int row = speakerList->currentRow();
        if (row < 0) {
            return;
        }
        QMessageBox::StandardButton answer = QMessageBox::question(
            this, "Delete speaker",
            "Really delete \"" + speakerData[row].name + "\"?");

            if (answer != QMessageBox::Yes) {
                return;
            }
        delete speakerList->takeItem(row);
        speakerData.removeAt(row);
        saveSpeakers();
    });
    return speakerdatabase;  
}  
QWidget *MainWindow::createBoxPage()
{
    QWidget *boxPage = new QWidget;
    QLabel *boxcalc = new QLabel("Box calculator");
    QPushButton *backfrombox = new QPushButton("back");
    backfrombox->setFixedSize(150, 50);
    QFont boxfont = boxcalc->font();
    boxfont.setPointSize(40);
    boxcalc->setFont(boxfont);
    boxcalc->setAlignment(Qt::AlignHCenter | Qt::AlignTop);
    QVBoxLayout *boxlayout = new QVBoxLayout(boxPage);
    boxlayout->addWidget(boxcalc);
    QDoubleSpinBox *fsEdit = new QDoubleSpinBox;
    fsEdit->setRange(0, 500);
    fsEdit->setSuffix(" Hz");
    QDoubleSpinBox *qtsEdit = new QDoubleSpinBox;
    qtsEdit->setRange(0, 2);
    qtsEdit->setDecimals(3);
    qtsEdit->setSingleStep(0.01);
    QDoubleSpinBox *vasEdit = new QDoubleSpinBox;
    vasEdit->setRange(0, 1000);
    vasEdit->setSuffix(" l");
    QDoubleSpinBox *qtcEdit = new QDoubleSpinBox;
    qtcEdit->setRange(0.5, 1.5);
    qtcEdit->setDecimals(3);
    qtcEdit->setSingleStep(0.01);
    qtcEdit->setValue(0.707);
    QDoubleSpinBox *wallEdit = new QDoubleSpinBox;
    wallEdit->setRange(3, 50);
    wallEdit->setSuffix(" mm");
    wallEdit->setValue(18);
    QDoubleSpinBox *sheetWEdit = new QDoubleSpinBox;
    sheetWEdit->setRange(100, 5000);
    sheetWEdit->setDecimals(0);
    sheetWEdit->setSuffix(" mm");
    sheetWEdit->setValue(2500);
    QDoubleSpinBox *sheetHEdit = new QDoubleSpinBox;
    sheetHEdit->setRange(100, 5000);
    sheetHEdit->setDecimals(0);
    sheetHEdit->setSuffix(" mm");
    sheetHEdit->setValue(1250);
    QDoubleSpinBox *kerfEdit = new QDoubleSpinBox;
    kerfEdit->setRange(0, 10);
    kerfEdit->setDecimals(1);
    kerfEdit->setSuffix(" mm");
    kerfEdit->setValue(4);
    QHBoxLayout *sheetRow = new QHBoxLayout;
    sheetRow->addWidget(sheetWEdit, 1);
    sheetRow->addWidget(new QLabel("x"));
    sheetRow->addWidget(sheetHEdit, 1);
    QLabel *resultLabel = new QLabel;
    QLabel *sizeLabel = new QLabel;
    QLabel *cutLabel = new QLabel;
    QComboBox *speakerCombo = new QComboBox;
    QFormLayout *boxForm = new QFormLayout;
    boxForm->addRow(info("Speaker", "Pick a speaker from your database to fill in Fs, Qts and Vas.\nChoose --custom-- to type the values yourself."), speakerCombo);
    boxForm->addRow(info("Fs", "Resonance frequency of the speaker in free air.\nYou find it in the speaker datasheet."), fsEdit);
    boxForm->addRow(info("Qts", "Total Q factor - how much the speaker resonance is damped.\nYou find it in the speaker datasheet."), qtsEdit);
    boxForm->addRow(info("Vas", "Equivalent volume - air volume as stiff as the speaker suspension.\nBigger Vas needs a bigger box."), vasEdit);
    boxForm->addRow(info("Target Qtc", "Q of the speaker inside the box - how the bass will sound:\n0.5 = tight dry bass, big box\n0.707 = flat deep, the usual choice\n1.0+ = punchy bass with peak, small box\nQtc must be bigger than Qts."), qtcEdit);
    boxForm->addRow(info("Wall thickness", "Thickness of the boards, usually 18 mm MDF.\nUsed only for the outside size."), wallEdit);
    boxForm->addRow(info("Result", "Volume - air volume inside the box.\nFc - resonance of the speaker in the box.\nF3 - where the bass drops by 3 dB (how low the box plays)."), resultLabel);
    boxForm->addRow(info("Box size (W x H x D)", "Golden ratio box 0.618 : 1 : 1.618.\nInside = air space, Outside = with the walls."), sizeLabel);
    boxForm->addRow(info("Cutting list", "Boards to cut, in mm.\nFront and back cover the whole box, sides go between them,\ntop and bottom fit between the sides .\nHoles for the speaker are not included."), cutLabel);
    boxForm->addRow(info("Sheet size (W x H)", "Size of the board you buy, in mm.\nThe drawing below follows these values."),sheetRow);
    boxForm->addRow(info("Saw kerf", "Width of the saw blade cut.\nThis much wood is lost with every cut, usually 3-4 mm."), kerfEdit);

    QFont resultFont = resultLabel->font();
    resultFont.setPointSize(16);
    resultLabel->setFont(resultFont);
    sizeLabel->setFont(resultFont);
    cutLabel->setFont(resultFont);
    boxlayout->addLayout(boxForm);
    SheetView *sheetView = new SheetView;
    GraphView *graphView = new GraphView;
    QHBoxLayout *drawRow = new QHBoxLayout;
    drawRow->addWidget(sheetView, 1);
    drawRow->addWidget(graphView, 1);
    boxlayout->addLayout(drawRow, 1);
    QPushButton *pdfBox = new QPushButton("Export PDF");
    pdfBox->setFixedSize(200, 50);
    boxlayout->addWidget(pdfBox, 0, Qt::AlignHCenter);
    boxlayout->addStretch();
    boxlayout->addWidget(backfrombox, 0, Qt::AlignHCenter);
    connect(backfrombox, &QPushButton::clicked, this, [this](){
        pages->setCurrentIndex(0);
    });
    auto calculate = [fsEdit, qtsEdit, vasEdit, qtcEdit, wallEdit, resultLabel, sizeLabel, cutLabel, sheetView, graphView]() {
        double fs = fsEdit->value();
        double qts = qtsEdit->value();
        double vas = vasEdit->value();
        double qtc = qtcEdit->value();
        if (fs <= 0  || qts <= 0 || vas <= 0) {
            resultLabel->setText("Fill in Fs, Qts and Vas");
            sizeLabel->clear();
            cutLabel->clear();
            sheetView->setPanels({});
            graphView->setClosedBox(0, 0);
            graphView->setVented(0, 0, 0, 0, 0);
            return;
        }

        if (qtc <= qts) {
            resultLabel->setText("Qtc must be bigger than Qts");
            sizeLabel->clear();
            cutLabel->clear();
            sheetView->setPanels({});
            graphView->setClosedBox(0, 0);
            graphView->setVented(0, 0, 0, 0, 0);
            return;
        }
        double ratio = qtc / qts;
        double vb = vas / (ratio * ratio - 1);
        double fc = fs * ratio;
        double a = 1 / (qtc *qtc) - 2;
        double f3 = fc * std::sqrt((a + std::sqrt(a * a + 4)) / 2);

        resultLabel->setText(QString("Volume: %1 l, Fc: %2 Hz, F3: %3 Hz")
    .arg(vb, 0, 'f', 1 )
    .arg(fc, 0, 'f', 1 )
    .arg(f3, 0, 'f', 1 ));
        double v = vb * 1000000;
        double w = std::cbrt(v / (0.618 * 1.618));
        double h = w * 1.618;
        double d = w * 0.618;
        double t = wallEdit->value();

        sizeLabel->setText(QString("Inside: %1 x %2 x %3 mm\nOutside: %4 x %5 x %6 mm")
            .arg(w, 0, 'f', 0).arg(h, 0, 'f', 0).arg(d, 0, 'f', 0)
            .arg(w + 2 * t, 0, 'f', 0).arg(h + 2 * t, 0, 'f', 0).arg(d + 2 * t, 0, 'f', 0));
            QList<Panel> panels = cuttingList(w, h, d, t);
            cutLabel->setText(panelsText(panels));
            sheetView->setPanels(panels);
            graphView->setClosedBox(fc, qtc);
            if (qts <= 0.5) {
                double ventVb = 15 * vas * std::pow(qts, 2.87);
                double ventFb = 0.42 * fs * std::pow(qts, -0.9);
                graphView->setVented(fs, qts, vas, ventVb, ventFb);
            } else {
                graphView->setVented(0, 0, 0, 0, 0);
            }
    };
    connect(fsEdit, &QDoubleSpinBox::valueChanged, this, calculate);
    connect(qtsEdit, &QDoubleSpinBox::valueChanged, this, calculate);
    connect(vasEdit, &QDoubleSpinBox::valueChanged, this, calculate);
    connect(qtcEdit, &QDoubleSpinBox::valueChanged, this, calculate);
    connect(wallEdit, &QDoubleSpinBox::valueChanged, this, calculate);
    auto updateSheet = [sheetWEdit, sheetHEdit, kerfEdit, sheetView]() {
        sheetView->setSheetSize(sheetWEdit->value(), sheetHEdit->value());
        sheetView->setKerf(kerfEdit->value());
    };
    connect(sheetWEdit, &QDoubleSpinBox::valueChanged, this, updateSheet);
    connect(sheetHEdit, &QDoubleSpinBox::valueChanged, this, updateSheet);
    connect(kerfEdit, &QDoubleSpinBox::valueChanged, this, updateSheet);
    updateSheet();
    auto switchToCustom = [speakerCombo]() {
        speakerCombo->setCurrentIndex(0);
    };
    connect(fsEdit, &QDoubleSpinBox::valueChanged, this, switchToCustom);
    connect(qtsEdit, &QDoubleSpinBox::valueChanged, this, switchToCustom);
    connect(vasEdit, &QDoubleSpinBox::valueChanged, this, switchToCustom);
    connect(pages, &QStackedWidget::currentChanged, this, [=](int index){
        if (pages->widget(index) != boxPage) {
            return;
        }
        speakerCombo->clear();
        speakerCombo->addItem("--custom--");
        for (const Speaker &s : speakerData) {
            speakerCombo->addItem(s.name);
        }
    });
    connect(speakerCombo, &QComboBox::currentIndexChanged, this, [=](int index){
        if (index <= 0){
            return;
        }
        const Speaker &s = speakerData[index - 1];
        QSignalBlocker blockFs(fsEdit);
        QSignalBlocker blockQts(qtsEdit);
        QSignalBlocker blockVas(vasEdit);
        fsEdit->setValue(s.fs);
        qtsEdit->setValue(s.qts);
        vasEdit->setValue(s.vas);
        calculate();
    });
    connect(pdfBox, &QPushButton::clicked, this, [=](){
        if (sizeLabel->text().isEmpty()) {
            QMessageBox::warning(this, "Export PDF","Nothing to export - fill in Fs, Qts and Vas first,");
            return;
        }
        QString path = QFileDialog::getSaveFileName(this, "Export PDF", "closed_box.pdf", "DPF files (*.pdf)");
        if (path.isEmpty()) {
            return;
        }
        if (!path.endsWith(".pdf")) {
            path+= ".pdf";
        }
        QString speaker = speakerCombo->currentText();
        if (speakerCombo->currentIndex() <= 0) {
            speaker = "Custom values";
        }
        QString html = QString(
            "<h1>Closed box</h1>"
            "<h3>Speaker</h3>"
            "<p>%1<br>Fs: %2 Hz, Qts: %3, Vas: %4 l</p>"
            "<h3>Design</h3>"
            "<p>Target Qtc: %5<br>%6</p>"
            "<h3>Box size (W x H x D)</h3>"
            "<p>%7<br>Wall thickness: %8 mm</p>")
            .arg(speaker)
            .arg(fsEdit->value(), 0, 'f', 1)
            .arg(qtsEdit->value(), 0, 'f', 3)
            .arg(vasEdit->value(), 0 , 'f', 1)
            .arg(qtcEdit->value(), 0, 'f', 3)
            .arg(resultLabel->text())
            .arg(sizeLabel->text().replace("\n", "<br>"))
            .arg(wallEdit->value(), 0, 'f', 0);
            QPdfWriter writer(path);
            writer.setPageSize(QPageSize(QPageSize::A4));
            QTextDocument doc;
            doc.setHtml(html);
            doc.print(&writer);
            QMessageBox::information(this, "Export PDF", "Saved to:\n" + path);
    });
    calculate();
    return boxPage;

}
QWidget *MainWindow::createVentedPage()
{
    QWidget *ventedPage = new QWidget;
    QLabel *ventedTitle = new QLabel("Bass reflex calculator");
    QFont ventedFont = ventedTitle->font();
    ventedFont.setPointSize(40);
    ventedTitle->setFont(ventedFont);
    ventedTitle->setAlignment(Qt::AlignHCenter | Qt::AlignTop);
    QPushButton *backFromVented = new QPushButton("back");
    backFromVented->setFixedSize(150,50);
    QVBoxLayout *ventedLayout = new QVBoxLayout(ventedPage);
    ventedLayout->addWidget(ventedTitle);
    QComboBox *speakerCombo = new QComboBox;
    QDoubleSpinBox *fsEdit = new QDoubleSpinBox;
    fsEdit->setRange(0, 500);
    fsEdit->setSuffix(" Hz");
    QDoubleSpinBox *qtsEdit = new QDoubleSpinBox;
    qtsEdit->setRange(0, 2);
    qtsEdit->setDecimals(3);
    qtsEdit->setSingleStep(0.01);
    QDoubleSpinBox *vasEdit = new QDoubleSpinBox;
    vasEdit->setRange(0, 1000);
    vasEdit->setSuffix(" l");
    QDoubleSpinBox *portEdit = new QDoubleSpinBox;
    portEdit->setRange(2, 30);
    portEdit->setSuffix(" cm");
    portEdit->setValue(10);
    QSpinBox *portCountEdit = new QSpinBox;
    portCountEdit->setRange(1, 4);
    QDoubleSpinBox *wallEdit = new QDoubleSpinBox;
    wallEdit->setRange(3, 50);
    wallEdit->setSuffix(" mm");
    wallEdit->setValue(18);
    QLabel *resultLabel = new QLabel;
    QFont resultFont = resultLabel->font();
    resultFont.setPointSize(16);
    resultLabel->setFont(resultFont);
    QLabel *portLabel = new QLabel;
    portLabel->setFont(resultFont);
    QLabel *sizeLabel = new QLabel;
    sizeLabel->setFont(resultFont);

    QFormLayout *ventForm = new QFormLayout;
    ventForm->addRow(info("Speaker", "Pick a speaker from your database to fill in Fs, Qts and Vas.\nChoose --custom-- to type the values yourself."), speakerCombo);
    ventForm->addRow(info("Fs", "Resonance frequency of the speaker in free air.\nyou find it in the apeaker datasheet."), fsEdit);
    ventForm->addRow(info("Qts", "Total Q factor - how much the speaker resonance is damped.\nBass reflex works best with Qts between 0.2 and 0.5."), qtsEdit);
    ventForm->addRow(info("Vas", "Equivalent volume - air volume as stiff as the speaker suspension.\nBigger Vas needs a bigger box."), vasEdit);
    ventForm->addRow(info("Port diameter", "Inner diameter of the port tube.\nBigger diameter = less air noise, but a longer port."), portEdit);
    ventForm->addRow(info("Number of ports", "More ports = more air area and less noise,\nbut every port must be longer."), portCountEdit);
    ventForm->addRow(info("Wall thickness", "Thickness of the boards, usually 18 mm MDF.\nUsed only for the outside size."), wallEdit);
    ventForm->addRow(info("Result", "Volume - air volume inside the box.\nFb - frequency the port is tuned to.\nF3 - where the bass drops by 3 dB (how low the box plays)."), resultLabel);
    ventForm->addRow(info("Port", "How long each port tube must be.\nIt has to fit inside the box."),portLabel);
    ventForm->addRow(info("Box size (W x H x D)", "Golden ratio box 0.618 : 1 : 1.618.\nInside = air space, Outside = with the walls."), sizeLabel);
    ventedLayout->addLayout(ventForm);
    GraphView *graphView = new GraphView;
    ventedLayout->addWidget(graphView, 1);
    
    ventedLayout->addStretch();
    ventedLayout->addWidget(backFromVented, 0, Qt::AlignHCenter);
    connect(backFromVented, &QPushButton::clicked, this, [this](){
        pages->setCurrentIndex(0);
    });
    connect(pages, &QStackedWidget::currentChanged, this, [=] (int index){
        if (pages->widget(index) != ventedPage){
            return;
        }
        speakerCombo->clear();
        speakerCombo->addItem("--custom--");
        for (const Speaker &s : speakerData) {
            speakerCombo->addItem(s.name);
        }
    });
    auto calculate = [fsEdit, qtsEdit, vasEdit, portEdit, portCountEdit, portLabel, resultLabel, wallEdit, sizeLabel, graphView]() {
        double fs = fsEdit->value();
        double qts = qtsEdit->value();
        double vas = vasEdit->value();
        if (fs <= 0 || qts <= 0 || vas <= 0) {
            resultLabel->setText("Fill in Fs, Qts and Vas");
            portLabel->clear();
            sizeLabel->clear();
            graphView->setVented(0, 0, 0, 0, 0);
            return;
        }
        if (qts > 0.5) {
            resultLabel->setText("Qts is too high for bass reflex, use closed box");
            portLabel->clear();
            sizeLabel->clear();
            graphView->setVented(0, 0, 0, 0, 0);
            return;
        }
        double vb = 15 * vas * std::pow(qts, 2.87);
        double fb = 0.42 * fs * std::pow(qts, -0.9);
        double f3 = 0.26 * fs * std::pow(qts, -1.4);
        resultLabel->setText(QString("Volume: %1 l, Fb: %2 Hz, F3: %3 Hz")
        .arg(vb, 0, 'f', 1)
        .arg(fb, 0, 'f', 1)
        .arg(f3, 0, 'f', 1));
        double d = portEdit->value();
        int n = portCountEdit->value();
        double length = 23562.5 * d * d * n / (fb * fb * vb) - 0.732 * d;
        double w = std::cbrt(vb * 1000000 / (0.618 * 1.618));
        double h = w * 1.618 ;
        QString portText = QString("%1 x Ø%2 cm, length %3 cm")
            .arg(n)
            .arg(d, 0, 'f', 1)
            .arg(length, 0, 'f', 1);
            if(length <= 0) {
                portText = "Port too short - use bigger diameter or more ports";
            } else if (length * 10 > h) {
                portText += "\nToo long for the box - use smaller diameter or fewer ports";
            }
            portLabel->setText(portText);
            double depth = w * 0.618;
            double t = wallEdit->value();
            sizeLabel->setText(QString("Inside: %1 x %2 x %3 mm\nOutside: %4 x %5 x %6 mm")
            .arg(w, 0, 'f', 0)
            .arg(h, 0, 'f', 0)
            .arg(depth, 0, 'f', 0)
            .arg(w + 2 * t, 0, 'f', 0)
            .arg(h + 2 * t, 0, 'f', 0)
            .arg(depth + 2 * t, 0, 'f', 0));
            graphView->setVented(fs, qts, vas, vb, fb);
    };
        connect(fsEdit, &QDoubleSpinBox::valueChanged, this, calculate);
        connect(qtsEdit, &QDoubleSpinBox::valueChanged, this, calculate);
        connect(vasEdit, &QDoubleSpinBox::valueChanged, this, calculate);
        connect(portEdit, &QDoubleSpinBox::valueChanged, this, calculate);
        connect(portCountEdit, &QSpinBox::valueChanged, this, calculate);
        connect(wallEdit, &QDoubleSpinBox::valueChanged, this, calculate);
        auto switchToCustom = [speakerCombo]() {
            speakerCombo->setCurrentIndex(0);
        };
        connect(fsEdit, &QDoubleSpinBox::valueChanged, this, switchToCustom);
        connect(qtsEdit, &QDoubleSpinBox::valueChanged, this, switchToCustom);
        connect(vasEdit, &QDoubleSpinBox::valueChanged, this, switchToCustom);
        connect(speakerCombo, &QComboBox::currentIndexChanged, this, [=](int index) {
            if (index <= 0) {
                return;
            }
            const Speaker &s = speakerData[index - 1];
            QSignalBlocker blockFs(fsEdit);
            QSignalBlocker blockQts(qtsEdit);
            QSignalBlocker blockVas(vasEdit);
            fsEdit->setValue(s.fs);
            qtsEdit->setValue(s.qts);
            vasEdit->setValue(s.vas);
            calculate();
        });
        calculate();

    return ventedPage;
}
QWidget *MainWindow::createAmpPage()
{
    QWidget *ampPage = new QWidget;
    QLabel *ampTitle = new QLabel("Amplifier");
    QFont ampFont = ampTitle->font();
    ampFont.setPointSize(40);
    ampTitle->setFont(ampFont);
    ampTitle->setAlignment(Qt::AlignHCenter | Qt::AlignTop);
    QPushButton *backFromAmp = new QPushButton("back");
    backFromAmp->setFixedSize(150, 50);
    QVBoxLayout *ampLayout = new QVBoxLayout(ampPage);
    ampLayout->addWidget(ampTitle);
    QDoubleSpinBox *sensEdit = new QDoubleSpinBox;
    sensEdit->setRange(70, 110);
    sensEdit->setSuffix(" dB");
    sensEdit->setValue(88);
    QDoubleSpinBox *powerEdit = new QDoubleSpinBox;
    powerEdit->setRange(0.1, 1000);
    powerEdit->setSuffix(" W");
    powerEdit->setValue(50);
    QDoubleSpinBox *impEdit = new QDoubleSpinBox;
    impEdit->setRange(1, 32);
    impEdit->setSuffix(" Ω");
    impEdit->setValue(8);
    QDoubleSpinBox *distEdit = new QDoubleSpinBox;
    distEdit->setRange(0.5, 20);
    distEdit->setSingleStep(0.5);
    distEdit->setSuffix(" m");
    distEdit->setValue(2);
    QLabel *splLabel = new QLabel;
    QLabel *elecLabel = new QLabel;
    QFont resultFont = splLabel->font();
    resultFont.setPointSize(16);
    splLabel->setFont(resultFont);
    elecLabel->setFont(resultFont);

    QFormLayout *ampForm = new QFormLayout;
    QComboBox *speakerCombo = new QComboBox;
    ampForm->addRow(info("Speaker", "Pick a speaker from your database to fill in sensitivity and impedance.\nChoose --custom-- to type the values yourself."), speakerCombo);
    ampForm->addRow(info("Sensitivity", "How loud the speaker plays with 1W at 1m.\nYou find it in the speaker datasheet, usually 85-95 dB."), sensEdit);
    ampForm->addRow(info("Amplifier power", "Power of the amplifier for one speaker, in watts (RMS)."), powerEdit);
    ampForm->addRow(info("Impedance", "Impedance of the speaker, usually 4 or 8 ohms."), impEdit);
    ampForm->addRow(info("Distance", "How far you sit form the speaker."), distEdit);
    ampForm->addRow(info("Max loudness", "How loud one speaker plays at full power\nat your distance."), splLabel);
    ampForm->addRow(info("Voltage and current", "What the amplifier must give to the speaker at full power."), elecLabel);
    ampLayout->addLayout(ampForm);
    ampLayout->addStretch();
    ampLayout->addWidget(backFromAmp, 0, Qt::AlignHCenter);
    connect(backFromAmp, &QPushButton::clicked, this, [this](){
        pages->setCurrentIndex(0);
    });
    auto calculate = [sensEdit, powerEdit, impEdit, distEdit, splLabel, elecLabel](){
        double sens = sensEdit->value();
        double power = powerEdit->value();
        double imp = impEdit->value();
        double dist = distEdit->value();
        double spl = sens + 10 * std::log10(power) - 20 * std::log10(dist);
        double volts = std::sqrt(power * imp);
        double amps = std::sqrt(power / imp);
        splLabel->setText(QString("%1 dB").arg(spl, 0, 'f', 1));
        elecLabel->setText(QString("%1 V, %2 A").arg(volts, 0, 'f', 1).arg(amps, 0, 'f', 1));
    };
    connect(sensEdit, &QDoubleSpinBox::valueChanged, this, calculate);
    connect(powerEdit, &QDoubleSpinBox::valueChanged, this, calculate);
    connect(impEdit, &QDoubleSpinBox::valueChanged, this, calculate);
    connect(distEdit, &QDoubleSpinBox::valueChanged, this, calculate);
    calculate();
    auto switchToCustom = [speakerCombo]() {
        speakerCombo->setCurrentIndex(0);
    };
    connect(sensEdit, &QDoubleSpinBox::valueChanged, this, switchToCustom);
    connect(impEdit, &QDoubleSpinBox::valueChanged, this, switchToCustom);
    connect(pages, &QStackedWidget::currentChanged, this, [=](int index){
        if (pages->widget(index) != ampPage) {
            return;
        }
        speakerCombo->clear();
        speakerCombo->addItem("--custom--");
        for (const Speaker &s : speakerData) {
            speakerCombo->addItem(s.name);
        }
    });
    connect(speakerCombo, &QComboBox::currentIndexChanged, this, [=](int index){
        if (index <= 0) {
            return;
        }
        const Speaker &s = speakerData[index - 1];
        QSignalBlocker blockSens(sensEdit);
        QSignalBlocker blockImp(impEdit);
        if (s.sensitivity > 0) {
            sensEdit->setValue(s.sensitivity);
        }
        impEdit->setValue(s.impedance);
        calculate();
    });
    return ampPage;
}
QWidget *MainWindow::createCrossoverPage()
{
    QWidget *crossPage = new QWidget;
    QLabel *crossTitle = new QLabel("Crossover");
    QFont crossFont = crossTitle->font();
    crossFont.setPointSize(40);
    crossTitle->setFont(crossFont);
    crossTitle->setAlignment(Qt::AlignHCenter | Qt::AlignTop);
    QPushButton *backFromCross = new QPushButton("back");
    backFromCross->setFixedSize(150, 50);
    QVBoxLayout *crossLayout = new QVBoxLayout(crossPage);
    crossLayout->addWidget(crossTitle);

    QDoubleSpinBox *freqEdit = new QDoubleSpinBox;
    freqEdit->setRange(100, 10000);
    freqEdit->setDecimals(0);
    freqEdit->setSingleStep(100);
    freqEdit->setSuffix(" Hz");
    freqEdit->setValue(2500);
    QDoubleSpinBox *wooferEdit = new QDoubleSpinBox;
    wooferEdit->setRange(1, 32);
    wooferEdit->setSuffix(" Ω");
    wooferEdit->setValue(8);
    QDoubleSpinBox *tweeterEdit = new QDoubleSpinBox;
    tweeterEdit->setRange(1, 32);
    tweeterEdit->setSuffix(" Ω");
    tweeterEdit->setValue(8);
    QLabel *coilLabel = new QLabel;
    QLabel *capLabel = new QLabel;
    QFont resultFont = coilLabel->font();
    resultFont.setPointSize(16);
    coilLabel->setFont(resultFont);
    capLabel->setFont(resultFont);
    QFormLayout *crossForm = new QFormLayout;
    crossForm->addRow(info("Crossover frequency", "Where the sound is split between the woofer and the tweeter.\nUsually 2000-3500 Hz for a two-way speaker."), freqEdit);
    QComboBox *wooferCombo = new QComboBox;
    QComboBox *tweeterCombo = new QComboBox;
    crossForm->addRow(info("Woofer", "Pick a woofer from your database to fill in its impedance.\nChoose --custom-- to type the value yourself."), wooferCombo);
    crossForm->addRow(info("Woofer impedance", "Impedance of the woofer, usually 4 or 8 ohms."), wooferEdit);
    crossForm->addRow(info("Tweeter", "Pick a tweeter from your database to fill in its impedance.\nChoose --custom-- to type the value yourself."), tweeterCombo);
    crossForm->addRow(info("tweeter impedance", "Impedance of the tweeter, usually 4, 6 or 8 ohms."), tweeterEdit);
    crossForm->addRow(info("woofer coil", "Coil in series with the woofer.\nIt lets the bass throught and stops the high tones."), coilLabel);
    crossForm->addRow(info("Tweeter capacitor", "Capacitor in series with the tweeter.\nIt lets the high tones through and stops the bass"), capLabel);

    crossLayout->addLayout(crossForm);
    CrossoverView *crossView = new CrossoverView;
    crossLayout->addWidget(crossView, 0, Qt::AlignHCenter);
    crossLayout->addStretch();
    crossLayout->addWidget(backFromCross, 0, Qt::AlignHCenter);
    connect(backFromCross, &QPushButton::clicked, this, [this](){
        pages->setCurrentIndex(0);
    });
    auto calculate = [freqEdit, wooferEdit, tweeterEdit, coilLabel, capLabel, crossView]() {
        double pi = 3.14159;
        double f = freqEdit->value();
        double rWoofer = wooferEdit->value();
        double rTweeter = tweeterEdit->value();
        double coil = rWoofer / (2 * pi * f) * 1000;
        double cap = 1 / (2 * pi * f * rTweeter) * 1000000;
        coilLabel->setText(QString("%1 mH").arg(coil, 0, 'f', 2));
        capLabel->setText(QString("%1 µF").arg(cap, 0,'f', 1));
        crossView->setValues(coil, cap);
    };
    connect(freqEdit, &QDoubleSpinBox::valueChanged, this, calculate);
    connect(wooferEdit, &QDoubleSpinBox::valueChanged, this, calculate);
    connect(tweeterEdit, &QDoubleSpinBox::valueChanged, this, calculate);
    calculate();
    connect(wooferEdit, &QDoubleSpinBox::valueChanged, this, [wooferCombo](){
        wooferCombo->setCurrentIndex(0);
    });
    connect(tweeterEdit, &QDoubleSpinBox::valueChanged, this, [tweeterCombo]() {
        tweeterCombo->setCurrentIndex(0);
    });
    connect(pages, &QStackedWidget::currentChanged, this, [=](int index){
        if (pages->widget(index) != crossPage){
            return;
        }
        wooferCombo->clear();
        tweeterCombo->clear();
        wooferCombo->addItem("--custom--");
        tweeterCombo->addItem("--custom--");
        for (const Speaker &s : speakerData) {
            wooferCombo->addItem(s.name);
            tweeterCombo->addItem(s.name);
        }
    });
    connect(wooferCombo, &QComboBox::currentIndexChanged, this, [=](int index){
        if (index <= 0) {
            return;
        }
        const Speaker &s = speakerData[index - 1];
        QSignalBlocker blockWoofer(wooferEdit);
        wooferEdit->setValue(s.impedance);
        calculate();
    });
    connect(tweeterCombo, &QComboBox::currentIndexChanged, this, [=](int index){
        if (index <= 0) {
            return;
        }
        const Speaker &s = speakerData[index - 1];
        QSignalBlocker blockTweeter(tweeterEdit);
        tweeterEdit->setValue(s.impedance);
        calculate();
    });
    return crossPage;
    }
QString MainWindow::speakersFilePath() const
{
    QString dir = 
    QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
        QDir().mkpath(dir);
        return dir + "/speakers.json";
}
void MainWindow::saveSpeakers()
{
    QJsonArray array;

    for (const Speaker &s : speakerData) {
        QJsonObject obj;
        obj["name"] = s.name;
        obj["brand"] = s.brand;
        obj["impedance"] = s.impedance;
        obj["power"] = s.power;
        obj["sensitivity"] = s.sensitivity;
        obj["fs"] = s.fs;
        obj["qts"] = s.qts;
        obj["vas"] = s.vas;
        array.append(obj);
    }
    QFile file(speakersFilePath());
    if (!file.open(QIODevice::WriteOnly)) {
    QMessageBox::warning(this, "Save failed", "Could not save speakers to:\n" + file.fileName());
        return;
    }
    file.write(QJsonDocument(array).toJson());
}
void MainWindow::loadSpeakers()
{
    QFile file(speakersFilePath());
    if (!file.open(QIODevice::ReadOnly)) {
        return;
    }
    QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
    const QJsonArray array = doc.array();

    for (const QJsonValue &value : array) {
        const QJsonObject obj = value.toObject();
        Speaker s;
        s.name = obj["name"].toString();
        s.brand = obj["brand"].toString();
        s.impedance = obj["impedance"].toDouble();
        s.power = obj["power"].toDouble();
        s.sensitivity = obj["sensitivity"].toDouble();
        s.fs = obj["fs"].toDouble();
        s.qts = obj["qts"].toDouble();
        s.vas = obj["vas"].toDouble();
        speakerData.append(s);
    }
}