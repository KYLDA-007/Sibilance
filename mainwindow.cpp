#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QLabel>
#include <QPushButton>
#include <QBoxLayout>
#include <QStackedWidget>
#include <QFileDialog>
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
#include <QDockWidget>
#include <QMenuBar>
#include <QStatusBar>
#include <QGroupBox>
#include <QTabWidget>
#include "roomview.h"
#include "crossovergraph.h"
#include "bandpassgraph.h"

static QLabel *info(const QString &text, const QString &tip) {
    QLabel *label = new QLabel(text + " ⓘ:");
    label->setToolTip(tip);
    return label;
}
static QWidget *pageHeader(const QString &title, const QString &subtitle)
{
    QWidget *header = new QWidget;
    QVBoxLayout *layout = new QVBoxLayout(header);
    QLabel *titleLabel = new QLabel(title);
    QFont titleFont = titleLabel->font();
    titleFont.setPointSizeF(titleFont.pointSizeF() * 1.777);
    titleLabel->setFont(titleFont);
    QLabel *subtitleLabel = new QLabel(subtitle);
    subtitleLabel->setForegroundRole(QPalette::PlaceholderText);
    layout->addWidget(titleLabel);
    layout->addWidget(subtitleLabel);
    return header;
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
static QString roomModes(double size)
{
    QString text;
    for (int n = 1; n <= 4; n++) {
        double f = n * 343 / (2 * size);
        text += QString("%1 Hz, ").arg(f, 0, 'f', 0);
    }
    text.chop(2);
    return text;
}
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    loadSpeakers();
   
    pages = new QStackedWidget;
    pages->addWidget(createBoxPage());
    pages->addWidget(createVentedPage());
    pages->addWidget(createBandpassPage());
    pages->addWidget(createCrossoverPage());
    pages->addWidget(createAmpPage());
    pages->addWidget(createRoomPage());
    pages->addWidget(createWiringPage());
    pages->addWidget(createSpeakerPage());
    setCentralWidget(pages);

    QListWidget *toolList = new QListWidget;
    toolList->addItem("Closed box");
    toolList->addItem("Bass reflex");
    toolList->addItem("Bandpass");
    toolList->addItem("Crossover");
    toolList->addItem("Amplifier");
    toolList->addItem("Room modes");
    toolList->addItem("Speaker wiring");
    toolList->addItem("Speakers");
    QDockWidget * toolDock = new QDockWidget("Tools");
    toolDock->setObjectName("toolDock");
    toolDock->setWidget(toolList);
    addDockWidget(Qt::LeftDockWidgetArea, toolDock);
    connect(toolList, &QListWidget::currentRowChanged, pages, &QStackedWidget::setCurrentIndex);
    toolList->setCurrentRow(0);

    QMenu *fileMenu = menuBar()->addMenu("File");
    fileMenu->addAction("Quit", this, &QWidget::close);
    QMenu *viewMenu = menuBar()->addMenu("View");
    viewMenu->addAction(toolDock->toggleViewAction());
    QMenu *helpMenu = menuBar()->addMenu("Help");
    helpMenu->addAction("About Sibilance", this, [this](){
        QMessageBox::about(this, "About Sibilance", "Sibilance - DIY audio helper");
    });
    if (speakerData.size() == 1) {
        statusBar()->showMessage("1 speaker in database");
    } else {
        statusBar()->showMessage(QString("%1 speakers in database").arg(speakerData.size()));
    }
}

MainWindow::~MainWindow()
{
    delete ui;
}
QWidget *MainWindow::createSpeakerPage()
{   

    QWidget *speakerdatabase = new QWidget;
    QVBoxLayout *layoutspeaker = new QVBoxLayout(speakerdatabase);
    layoutspeaker->addWidget(pageHeader("Speakers", "Your speaker database, used by all calculations"));
    QListWidget *speakerList = new QListWidget;
    for (const Speaker &s : speakerData) {
        speakerList->addItem(s.name);
    }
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
    QDoubleSpinBox *sdEdit = new QDoubleSpinBox;
    sdEdit->setRange(0, 2000);
    sdEdit->setSuffix(" cm2");
    QDoubleSpinBox *xmaxEdit = new QDoubleSpinBox;
    xmaxEdit->setRange(0, 30);
    xmaxEdit->setSuffix(" mm");
    QPushButton *addSpeaker = new QPushButton("Add");
    QPushButton *deleteSpeaker = new QPushButton("Delete");
    QPushButton *saveSpeaker = new QPushButton("Save");

    QGroupBox *listBox = new QGroupBox("Speakers");
    QVBoxLayout *listLayout = new QVBoxLayout(listBox);
    listLayout->addWidget(speakerList, 1);
    QHBoxLayout *buttonsRow = new QHBoxLayout;
    buttonsRow->addWidget(addSpeaker);
    buttonsRow->addWidget(deleteSpeaker);
    buttonsRow->addStretch();
    listLayout->addLayout(buttonsRow);

    QGroupBox *generalBox = new QGroupBox("General");
    QFormLayout *generalForm = new QFormLayout(generalBox);
    generalForm->addRow("Name", nameEdit);
    generalForm->addRow("Brand",brandEdit);
    generalForm->addRow("Impedance", impedanceEdit);
    generalForm->addRow("Power", powerEdit);
    generalForm->addRow("Sensitivity", sensitivityEdit);

    QGroupBox *tsBox = new QGroupBox("Thiele-Small parameters");
    QFormLayout *tsForm = new QFormLayout(tsBox);
    tsForm->addRow("Fs", fsEdit);
    tsForm->addRow("Qts", qtsEdit);
    tsForm->addRow("Vas", vasEdit);
    tsForm->addRow("Sd", sdEdit);
    tsForm->addRow("Xmax", xmaxEdit);

    QVBoxLayout *detailColumn = new QVBoxLayout;
    detailColumn->addWidget(generalBox);
    detailColumn->addWidget(tsBox);
    detailColumn->addWidget(saveSpeaker, 0, Qt::AlignRight);
    detailColumn->addStretch();

    QHBoxLayout *columns = new QHBoxLayout;
    columns->addWidget(listBox, 1);
    columns->addLayout(detailColumn, 1);
    layoutspeaker->addLayout(columns, 1);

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
        s.sd = sdEdit->value();
        s.xmax = xmaxEdit->value();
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
            sdEdit->setValue(s.sd);
            xmaxEdit->setValue(s.xmax);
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
                    s.sd = sdEdit->value();
                    s.xmax = xmaxEdit->value();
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
    QVBoxLayout *boxLayout = new QVBoxLayout(boxPage);
    boxLayout->addWidget(pageHeader("Closed box", "Sealed box volume, size and cutting list"));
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

    QGroupBox *speakerBox = new QGroupBox("Speaker");
    QFormLayout *speakerForm = new QFormLayout(speakerBox);
    speakerForm->addRow(info("Speakers", "Pick a speaker from your database to fill in Fs, Qts and Vas.\nChoose --custom-- to type the values youself."), speakerCombo);
    speakerForm->addRow(info("Fs", "Resonance frequency of the speaker in free air.\nYou find it in the speaker datasheet."), fsEdit);
    speakerForm->addRow(info("Qts", "Total Q factor - how much the speaker resonance is damped.\nYou find it in the speaker datasheet."), qtsEdit);
    speakerForm->addRow(info("Vas", "Equivalent volume - air volume as stiff as the speaker suspension.\nBigger Vas needs a bigger box."), vasEdit);

    QGroupBox *designBox = new QGroupBox("Box");
    QFormLayout *designForm = new QFormLayout(designBox);
    designForm->addRow(info("Target Qtc", "Q of the apeaker inside the box - how the bass will sound:\n0.5 = tight dry bass, big box\n0.707 = flat deep, the usual choice\n1.0+ = punchy bass with peak, small box\nQtc must be bigger than Qts."), qtcEdit);
    designForm->addRow(info("Wall thickness", "Thickness of the boards, usually 18 mm MDF.\nUsed only for the outside size."), wallEdit);

    QGroupBox *sheetBox = new QGroupBox("Sheet");
    QFormLayout *sheetForm = new QFormLayout(sheetBox);
    sheetForm->addRow(info("Size (W x H)", "Size of the board you buy, in mm.\nThe cutting plan folows these values."), sheetRow);
    sheetForm->addRow(info("Saw kerf", "Width of the saw blade cut.\nThis much wood is lost with every cut, usually 3-4mm."), kerfEdit);

    QVBoxLayout *inputColumn = new QVBoxLayout;
    inputColumn->addWidget(speakerBox);
    inputColumn->addWidget(designBox);
    inputColumn->addWidget(sheetBox);
    inputColumn->addStretch();

    QLabel *resultLabel = new QLabel;
    QLabel *sizeLabel = new QLabel;
    QLabel *cutLabel = new QLabel;
    SheetView *sheetView = new SheetView;
    GraphView *graphView = new GraphView;
    QTabWidget *drawTabs = new QTabWidget;
    drawTabs->addTab(graphView, "Frequency responce");
    drawTabs->addTab(sheetView, "Cutting plan");
    QPushButton *pdfBox = new QPushButton("Export PDF...");
    QPushButton *openBox = new QPushButton("Open design...");
    QPushButton *saveBox = new QPushButton("Save design...");

    QGroupBox *resultBox = new QGroupBox("Results");
    QVBoxLayout *resultLayout = new QVBoxLayout(resultBox);
    QFormLayout *resultForm = new QFormLayout;
    resultForm->addRow(info("Result", "Volume - air volume inside the box.\nFc - responce of the apeaker in the box.\nF3 - where the bass drops by 3 dB (how low the box plays)."), resultLabel);
    resultForm->addRow(info("Box size (W x H x D)", "Golden ratio box 0.618 : 1 : 1.618.\nInside = air space, Outside = with the walls."), sizeLabel);
    resultForm->addRow(info("Cutting list", "Boards to cut, in mm.\nFront and back cover the whole box, sides go between them,\ntop and bottom fit between the sides.\nHoles for the speaker are not included."), cutLabel);

    resultLayout->addLayout(resultForm);
    resultLayout->addWidget(drawTabs, 1);
   QHBoxLayout *buttonRow = new QHBoxLayout;
   buttonRow->addStretch();
   buttonRow->addWidget(openBox);
   buttonRow->addWidget(saveBox);
   buttonRow->addWidget(pdfBox);
   resultLayout->addLayout(buttonRow);

    QHBoxLayout *columns = new QHBoxLayout;
    columns->addLayout(inputColumn, 1);
    columns->addWidget(resultBox, 2);
    boxLayout->addLayout(columns, 1);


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
    connect(saveBox, &QPushButton::clicked, this, [=](){
        QString path = QFileDialog::getSaveFileName(this, "Save design", "closed_box.json", "Design files (*.json)");
        if (path.isEmpty()) {
            return;
        }
        if (!path.endsWith(".json")) {
            path += ".json";
        }
        QJsonObject obj;
        obj["fs"] = fsEdit->value();
        obj["qts"] = qtsEdit->value();
        obj["vas"] = vasEdit->value();
        obj["qtc"] = qtcEdit->value();
        obj["wall"] = wallEdit->value();
        obj["sheetWidth"] = sheetWEdit->value();
        obj["sheetHeight"] = sheetHEdit->value();
        obj["kerf"] = kerfEdit->value();
        QFile file(path);
        if (!file.open(QIODevice::WriteOnly)) {
            QMessageBox::warning(this, "Save design", "Could not save to:\n" + path);
            return;
        }
        file.write(QJsonDocument(obj).toJson());
        statusBar()->showMessage("Design saved to " + path, 5000);
    });
    connect(openBox, &QPushButton::clicked, this, [=](){
        QString path = QFileDialog::getOpenFileName(this, "Open design", QString(), "Design files (*.json)");
        if (path.isEmpty()) {
            return;
        }
        QFile file(path);
        if (!file.open(QIODevice::ReadOnly)) {
            QMessageBox::warning(this, "Open design", "Could not open:\n" + path);
            return;
        }
        QJsonObject obj = QJsonDocument::fromJson(file.readAll()).object();
        fsEdit->setValue(obj["fs"].toDouble());
        qtsEdit->setValue(obj["qts"].toDouble());
        vasEdit->setValue(obj["vas"].toDouble());
        qtcEdit->setValue(obj["qtc"].toDouble());
        wallEdit->setValue(obj["wall"].toDouble());
        sheetWEdit->setValue(obj["sheetWidth"].toDouble());
        sheetHEdit->setValue(obj["sheetHeight"].toDouble());
        kerfEdit->setValue(obj["kerf"].toDouble());
        statusBar()->showMessage("Design opened from " + path, 5000);
    });
    calculate();
    return boxPage;

}
QWidget *MainWindow::createVentedPage()
{
    QWidget *ventedPage = new QWidget;
    QVBoxLayout *ventedLayout = new QVBoxLayout(ventedPage);
    ventedLayout->addWidget(pageHeader("Bass reflex", "Vented box volume, port length and box size"));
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
    QDoubleSpinBox *sdEdit = new QDoubleSpinBox;
    sdEdit->setRange(0, 2000);
    sdEdit->setSuffix(" cm2");
    QDoubleSpinBox *xmaxEdit = new QDoubleSpinBox;
    xmaxEdit->setRange(0, 30);
    xmaxEdit->setSuffix(" mm");
    QLabel *resultLabel = new QLabel;
    QLabel *portLabel = new QLabel;
    QLabel *sizeLabel = new QLabel;

    QGroupBox *speakerBox = new QGroupBox("Speaker");
    QFormLayout *speakerForm = new QFormLayout(speakerBox);
    speakerForm->addRow(info("Speaker", "Pick a speaker from your database to fill in Fs, Qts and Vas.\nChoose --custom-- to type the values yourself"), speakerCombo);
    speakerForm->addRow(info("Fs", "Resonance frequency of the speaker in free air.\nYou find it in the speaker datasheet."), fsEdit);
    speakerForm->addRow(info("Qts", "Total Q factor - how much the speaker resonance is damped.\nBass reflex works best with Qts between 0.2 and 0.5."), qtsEdit);
    speakerForm->addRow(info("Vas", "Equivalent volume - air volume as stiff as the speaker suspension.\nBigger Vas needs a bigger box."), vasEdit);
    speakerForm->addRow(info("Sd", "Cone area of the speaker.\nYou find it in the datasheet."), sdEdit);
    speakerForm->addRow(info("Xmax", "How far the cone can move one way.\nYou find it in the datasheet."), xmaxEdit);
    QGroupBox *designBox = new QGroupBox("Box");
    QFormLayout *designForm = new QFormLayout(designBox);
    designForm->addRow(info("Port diameter", "Inner diameter of the port tube.\nBigger diameter = less air noise, but a longer port."), portEdit);
    designForm->addRow(info("Number of ports", "More ports = more air area and less noise,\nbut every port must be longer."), portCountEdit);
    designForm->addRow(info("Wall thickness", "Thickness of the boards, usually 18 mm MDF.\nUsed only for the outside size."), wallEdit);

    QVBoxLayout *inputColumn = new QVBoxLayout;
    inputColumn->addWidget(speakerBox);
    inputColumn->addWidget(designBox);
    inputColumn->addStretch();

    GraphView *graphView = new GraphView;
    QGroupBox *resultBox = new QGroupBox("Results");
    QVBoxLayout *resultLayout = new QVBoxLayout(resultBox);
    QFormLayout *resultForm = new QFormLayout;
    resultForm->addRow(info("Result", "Volume - air volume inside the box.\nFb - frequency the port in tuned to.\nF3 - where the bass drops by 3 dB (how low the box plays)."), resultLabel);
    resultForm->addRow(info("Port", "How long each port tube must be.\nIt has to fit inside the box."), portLabel);
    resultForm->addRow(info("Box size (W x H x D)", "Golden ratio box 0.618 : 1 : 1.618.\nInside = air space, Outside = with the walls."), sizeLabel);
    resultLayout->addLayout(resultForm);
    resultLayout->addWidget(graphView, 1);

    QHBoxLayout *columns = new QHBoxLayout;
    columns->addLayout(inputColumn, 1);
    columns->addWidget(resultBox, 2);
    ventedLayout->addLayout(columns, 1);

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
    auto calculate = [fsEdit, qtsEdit, vasEdit, portEdit, portCountEdit, portLabel, resultLabel, wallEdit, sizeLabel, graphView, sdEdit, xmaxEdit]() {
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
            double sd = sdEdit->value() / 10000;
            double xmax = xmaxEdit->value() / 1000;
            double r = d / 200;
            double portArea = n * 3.1416 * r * r;
            double speed = sd * xmax * 2 * 3.1416 * fb / portArea;
            if (speed > 0) {
                portText += QString("\nAir speed: %1 m/s").arg(speed, 0, 'f', 1);
                if (speed > 17) {
                    portText += " - too fast, the port will be noisy.\nUse a bigger diameter or more ports";
                }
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
        connect(sdEdit, &QDoubleSpinBox::valueChanged, this, calculate);
        connect(xmaxEdit, &QDoubleSpinBox::valueChanged, this, calculate);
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
            sdEdit->setValue(s.sd);
            xmaxEdit->setValue(s.xmax);
            calculate();
        });
        calculate();

    return ventedPage;
}
QWidget *MainWindow::createAmpPage()
{
    QWidget *ampPage = new QWidget;
    QVBoxLayout *ampLayout = new QVBoxLayout(ampPage);
    ampLayout->addWidget(pageHeader("Amplifier", "Loudness, voltage and current at full power"));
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
    
    QComboBox *speakerCombo = new QComboBox;
    QGroupBox *speakerBox = new QGroupBox("Speaker");
    QFormLayout *speakerForm = new QFormLayout(speakerBox);
    speakerForm->addRow(info("Speaker", "Pick a speaker from your database to fill in sensitivity and impedance.\nChoose --custom-- to type values yourself."), speakerCombo);
    speakerForm->addRow(info("Sensitivity", "How loud the speaker plays with 1W at 1m.\nYou find it in the speaker datasheet, usually 85-95 dB."), sensEdit);
    speakerForm->addRow(info("Impedance", "Impedance of the speaker, usually 4 or 8 ohms."), impEdit);

    QGroupBox *setupBox = new QGroupBox("Amplifier");
    QFormLayout *setupForm = new QFormLayout(setupBox);
    setupForm->addRow(info("Amplifier power", "Power of the amplifier for one speaker, in watts (RMS)."), powerEdit);
    setupForm->addRow(info("Distance", "How far you sit from the speaker."), distEdit);

    QVBoxLayout *inputColumn = new QVBoxLayout;
    inputColumn->addWidget(speakerBox);
    inputColumn->addWidget(setupBox);
    inputColumn->addStretch();

    QGroupBox *resultBox = new QGroupBox("Results");
    QFormLayout *resultForm = new QFormLayout(resultBox);
    resultForm->addRow(info("Max loudness", "How loud one speaker plays at full power\nat your distance."), splLabel);
    resultForm->addRow(info("Voltage and current", "What the amplifier must give to the speaker at full power."), elecLabel);



    QVBoxLayout *resultColumn = new QVBoxLayout;
    resultColumn->addWidget(resultBox);
    resultColumn->addStretch();

    QHBoxLayout *columns = new QHBoxLayout;
    columns->addLayout(inputColumn, 1);
    columns->addLayout(resultColumn, 1);
    ampLayout->addLayout(columns, 1);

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
    QVBoxLayout *crossLayout = new QVBoxLayout(crossPage);
    crossLayout->addWidget(pageHeader("Crossover", "First-order passive crossover for a two-way speaker"));
    QComboBox *orderCombo = new QComboBox;
    orderCombo->addItem("First order (6 dB/oct)");
    orderCombo->addItem("Second order (12 dB/oct)");
    QDoubleSpinBox *freqEdit = new QDoubleSpinBox;
    freqEdit->setRange(100, 10000);
    freqEdit->setDecimals(0);
    freqEdit->setSingleStep(100);
    freqEdit->setSuffix(" Hz");
    freqEdit->setValue(2500);
    QComboBox *wooferCombo = new QComboBox;
    QDoubleSpinBox *wooferEdit = new QDoubleSpinBox;
    wooferEdit->setRange(1, 32);
    wooferEdit->setSuffix(" Ω");
    wooferEdit->setValue(8);
    QComboBox *tweeterCombo = new QComboBox;
    QDoubleSpinBox *tweeterEdit = new QDoubleSpinBox;
    tweeterEdit->setRange(1, 32);
    tweeterEdit->setSuffix(" Ω");
    tweeterEdit->setValue(8);
    QDoubleSpinBox *tweeterFsEdit = new QDoubleSpinBox;
    tweeterFsEdit->setRange(0, 5000);
    tweeterFsEdit->setDecimals(0);
    tweeterFsEdit->setSingleStep(50);
    tweeterFsEdit->setSuffix(" Hz");
    tweeterFsEdit->setSpecialValueText("unknown");
    QDoubleSpinBox *wooferSensEdit = new QDoubleSpinBox;
    wooferSensEdit->setRange(70, 110);
    wooferSensEdit->setDecimals(1);
    wooferSensEdit->setSuffix(" dB");
    wooferSensEdit->setValue(88);
    QDoubleSpinBox *tweeterSensEdit = new QDoubleSpinBox;
    tweeterSensEdit->setRange(70, 110);
    tweeterSensEdit->setDecimals(1);
    tweeterSensEdit->setSuffix(" dB");
    tweeterSensEdit->setValue(91);

    QGroupBox *inputBox = new QGroupBox("Inputs");
    QFormLayout *inputForm = new QFormLayout(inputBox);
    inputForm->addRow(info("Frequency", "Where the sound is split between the woofer and the tweeter.\nUsually 2000-3500 Hz for a two-way speaker."), freqEdit);
    inputForm->addRow(info("Order", "First order - one part per speaker, gentle slope (6 dB/oct).\nSecond order - two parts per speaker, steeper slope (12 dB/oct),\nthe tweeter is better protected. Uses the Linkwitz-Riley alignment."), orderCombo);
    inputForm->addRow(info("Woofer", "Pick a woofer from your database to fill in its impedance.\nChoose --custom-- to type the value youself."), wooferCombo);
    inputForm->addRow(info("Woofer impedance", "Impedance of the woofer, usually 4 or 8 ohms."), wooferEdit);
    inputForm->addRow(info("Woofer sensitivity", "How loud the woofer plays with 1W at 1m.\nYou find it in the woofer datasheet."), wooferSensEdit);
    inputForm->addRow(info("Tweeter", "Pick a tweeter from your database to fill in its impedance.\nChoose --custom-- to type the value yourself."), tweeterCombo);
    inputForm->addRow(info("Tweeter impedance", "Impedance of the tweeter, usually 4, 6 or 8 ohms"), tweeterEdit);
    inputForm->addRow(info("Tweeter Fs", "Resonance frequency of the tweeter.\nYou find it in the tweeter datasheet, usually 500-1500 Hz."), tweeterFsEdit);
    inputForm->addRow(info("Tweeter sensitivity", "How loud the tweeter plays with 1W at 1m.\nYou find it in the tweeter datasheet."), tweeterSensEdit);
    QLabel *coilLabel = new QLabel;
    QLabel *capLabel = new QLabel;
    QLabel *warnLabel = new QLabel;
    warnLabel->setWordWrap(true);
    QLabel *lpadLabel = new QLabel;
    lpadLabel->setWordWrap(true);
    QLabel *wooferCapLabel = new QLabel;
    QLabel *tweeterCoilLabel = new QLabel;
    tweeterCoilLabel->setWordWrap(true);
    CrossoverView *crossView = new CrossoverView;
    CrossoverGraph *crossGraph = new CrossoverGraph;
    QTabWidget *crossTabs = new QTabWidget;
    crossTabs->addTab(crossView, "Schematic");
    crossTabs->addTab(crossGraph, "Frequency response");
    QGroupBox *resultBox = new QGroupBox("Results");
    QVBoxLayout *resultLayout = new QVBoxLayout(resultBox);
    QFormLayout *resultForm = new QFormLayout;

    resultForm->addRow(info("Woofer coil", "Coil in series with the woofer.\nIt lets the bass throught and stops the high tones."), coilLabel);
    resultForm->addRow(info("Woofer capacitor", "Capacitor parallel to the woofer (second order only).\nTogether with the coil it stops the high tones twice as fast."), wooferCapLabel);
    resultForm->addRow(info("Tweeter capacitor", "Capacitor in series with the tweeter.\nIt lets the high tones through and stops the bass"), capLabel);
    resultForm->addRow(info("Tweeter coil", "Coil parallel to the tweeter (second order only).\nTogether with the capacitor in stops the bass twice as fast."), tweeterCoilLabel);
    resultForm->addRow(info("Tweeter check", "The crossover frequency must be at least 2 x the tweeter Fs.\nCloser to Fs the tweeter moves too much and can be damaged.\nFor a first-order crossover 3 x Fs is safer."), warnLabel);
    resultForm->addRow(info("L-pad", "Two resistors that make the tweeter quieter when it is louder than the woofer.\nR1 goes in series with the tweeter, R2 parallel to the tweeter.\nUse 10 W resistors, R1 gets the most power."), lpadLabel);
    resultLayout->addLayout(resultForm);
    resultLayout->addWidget(crossTabs);
    resultLayout->addStretch();
    QHBoxLayout *columns = new QHBoxLayout;
    columns->addWidget(inputBox, 1);
    columns->addWidget(resultBox, 1);
    crossLayout->addLayout(columns);
    crossLayout->addStretch();


    auto calculate = [=]() {
        double pi = 3.14159;
        double f = freqEdit->value();
        double rWoofer = wooferEdit->value();
        double rTweeter = tweeterEdit->value();
        int order = orderCombo->currentIndex();
        double coil = 0;
        double wooferCap = 0;
        double tweeterCoil = 0;
        double cap = 0;
        if (order == 0) {
            coil = rWoofer / (2 * pi * f) * 1000;
            cap = 1 / (2 * pi * f *rTweeter) * 1000000;
        } else {
            coil = rWoofer / (pi * f) * 1000;
            cap = 1 / (4 * pi * f * rTweeter) * 1000000;
            wooferCap = 1 / (4 * pi * f * rWoofer) * 1000000;
            tweeterCoil = rTweeter / (pi * f) * 1000;
            wooferCapLabel->setText(QString("%1 µf").arg(wooferCap, 0, 'f', 1));
            tweeterCoilLabel->setText(QString("%1 mH - connect the tweeter with reversed polarity (+ and - swapped).").arg(tweeterCoil, 0, 'f', 2));
        }
        resultForm->setRowVisible(wooferCapLabel, order == 1);
        resultForm->setRowVisible(tweeterCoilLabel, order == 1);
        coilLabel->setText(QString("%1 mH").arg(coil, 0, 'f', 2));
        capLabel->setText(QString("%1 µF").arg(cap, 0, 'f', 1));
        double fsTweeter = tweeterFsEdit->value();
        if (fsTweeter <= 0) {
            warnLabel->setText("Fill in the tweeter Fs to check it.");
        } else if (f < 2 * fsTweeter) {
            warnLabel->setText(QString("⚠ Too low! Use at least %1 Hz (2 x Fs), or the tweeter can be damaged.").arg(2 * fsTweeter, 0, 'f', 0));
        } else if (order == 0 && f < 3 * fsTweeter) {
            warnLabel->setText(QString("OK, but %1 Hz (3 x Fs) is safer for a first-order crossover.").arg(3 * fsTweeter, 0, 'f', 0));
        } else {
            warnLabel->setText("OK - the tweeter is safe");
        }
        double attenuation = tweeterSensEdit->value() - wooferSensEdit->value();
        double r1 = 0;
        double r2 = 0;
         if (attenuation <= 0) {
            lpadLabel->setText("Not needed - the tweeter in not louder than the woofer.");
         } else {
            double k = std::pow(10, -attenuation / 20);
            r1 = rTweeter * (1 - k);
            r2 = rTweeter * k / (1 - k);
             lpadLabel->setText(QString("%1 dB down\nR1 = %2 Ω in series, R2 = %3 Ω in parallel.")
            .arg(attenuation, 0, 'f', 1)
            .arg(r1, 0, 'f', 1)
            .arg(r2, 0, 'f', 1));
         }
        crossView->setValues(coil, cap, r1, r2, wooferCap, tweeterCoil);
        crossGraph->setCrossover(f, order);
    };
    connect(freqEdit, &QDoubleSpinBox::valueChanged, this, calculate);
    connect(orderCombo, &QComboBox::currentIndexChanged, this, calculate);
    connect(wooferEdit, &QDoubleSpinBox::valueChanged, this, calculate);
    connect(tweeterFsEdit, &QDoubleSpinBox::valueChanged, this, calculate);
    connect(tweeterEdit, &QDoubleSpinBox::valueChanged, this, calculate);
    connect(wooferSensEdit, &QDoubleSpinBox::valueChanged, this, calculate);
    connect(tweeterSensEdit, &QDoubleSpinBox::valueChanged, this, calculate);
    calculate();
    connect(wooferEdit, &QDoubleSpinBox::valueChanged, this, [wooferCombo](){
        wooferCombo->setCurrentIndex(0);
    });
    connect(tweeterEdit, &QDoubleSpinBox::valueChanged, this, [tweeterCombo]() {
        tweeterCombo->setCurrentIndex(0);
    });
    connect(tweeterFsEdit, &QDoubleSpinBox::valueChanged, this, [tweeterCombo](){
        tweeterCombo->setCurrentIndex(0);
    });
    connect(wooferSensEdit, &QDoubleSpinBox::valueChanged, this, [wooferCombo](){
        wooferCombo->setCurrentIndex(0);
    });
    connect(tweeterSensEdit, &QDoubleSpinBox::valueChanged, this, [tweeterCombo](){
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
        QSignalBlocker blockWooferSens(wooferSensEdit);
        wooferEdit->setValue(s.impedance);
        if (s.sensitivity > 0) {
            wooferSensEdit->setValue(s.sensitivity);
        }
        calculate();
    });
    connect(tweeterCombo, &QComboBox::currentIndexChanged, this, [=](int index){
        if (index <= 0) {
            return;
        }
        const Speaker &s = speakerData[index - 1];
        QSignalBlocker blockTweeter(tweeterEdit);
        QSignalBlocker blockTweeterFs(tweeterFsEdit);
        QSignalBlocker blockTweeterSens(tweeterSensEdit);
        tweeterEdit->setValue(s.impedance);
        tweeterFsEdit->setValue(s.fs);
        if (s.sensitivity > 0) {
            tweeterSensEdit->setValue(s.sensitivity);
        }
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
        obj["sd"] = s.sd;
        obj["xmax"] = s.xmax;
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
        s.sd = obj["sd"].toDouble();
        s.xmax = obj["xmax"].toDouble();


        speakerData.append(s);
    }
}
QWidget *MainWindow::createRoomPage()
{
    QWidget *roomPage = new QWidget;
    QVBoxLayout *roomLayout = new QVBoxLayout(roomPage);
    roomLayout->addWidget(pageHeader("Room modes", "Bass resonances of your listening room"));

    QDoubleSpinBox *lengthEdit = new QDoubleSpinBox;
    lengthEdit->setRange(1, 30);
    lengthEdit->setSingleStep(0.1);
    lengthEdit->setSuffix(" m");
    lengthEdit->setValue(5);
    QDoubleSpinBox *widthEdit = new QDoubleSpinBox;
    widthEdit->setRange(1, 30);
    widthEdit->setSingleStep(0.1);
    widthEdit->setSuffix(" m");
    widthEdit->setValue(4);
    QDoubleSpinBox *heightEdit = new QDoubleSpinBox;
    heightEdit->setRange(1, 10);
    heightEdit->setSingleStep(0.1);
    heightEdit->setSuffix(" m");
    heightEdit->setValue(2.6);

    QGroupBox *roomBox = new QGroupBox("Room");
    QFormLayout *roomForm = new QFormLayout(roomBox);
    roomForm->addRow(info("Length", "Longest side of the room, wall to wall."), lengthEdit);
    roomForm->addRow(info("Width", "Shorter side of the room, wall to wall."), widthEdit);
    roomForm->addRow(info("Height", "Floor to ceiling."), heightEdit);

    QLabel *lengthLabel = new QLabel;
    QLabel *widthLabel = new QLabel;
    QLabel *heightLabel = new QLabel;
    QGroupBox *resultBox = new QGroupBox("Results");
    RoomView *roomView = new RoomView;
    QVBoxLayout *resultLayout = new QVBoxLayout(resultBox);
    QFormLayout *resultForm = new QFormLayout;
    resultForm->addRow(info("Length modes", "At these frequencies the bass is much louder in some places\nof the room and almost gone in others."), lengthLabel);
    resultForm->addRow(info("Width modes", "Modes between the side walls."), widthLabel);
    resultForm->addRow(info("Height modes","Modes between the floor and the ceiling."), heightLabel);
    resultLayout->addLayout(resultForm);
    resultLayout->addWidget(roomView, 1);
    resultLayout->addWidget(new QLabel("Orange = two modes closer than 5 Hz, the bass booms the most there."));

    QVBoxLayout *inputColumn = new QVBoxLayout;
    inputColumn->addWidget(roomBox);
    inputColumn->addStretch();

    QHBoxLayout *columns = new QHBoxLayout;
    columns->addLayout(inputColumn, 1);
    columns->addWidget(resultBox, 2);
    roomLayout->addLayout(columns, 1);

    auto calculate = [=]() {
        lengthLabel->setText(roomModes(lengthEdit->value()));
        widthLabel->setText(roomModes(widthEdit->value()));
        heightLabel->setText(roomModes(heightEdit->value()));
        roomView->setRoom(lengthEdit->value(), widthEdit->value(), heightEdit->value());
    };
    connect(lengthEdit, &QDoubleSpinBox::valueChanged, this, calculate);
    connect(widthEdit, &QDoubleSpinBox::valueChanged, this, calculate);
    connect(heightEdit, &QDoubleSpinBox::valueChanged, this, calculate);
    calculate();
    return roomPage;
}
QWidget *MainWindow::createWiringPage()
{
    QWidget *wiringPage = new QWidget;
    QVBoxLayout *wiringLayout = new QVBoxLayout(wiringPage);
    wiringLayout->addWidget(pageHeader("Speaker wiring", "Total impednce of more speakers on one ampligier channel"));

    QDoubleSpinBox *impEdit = new QDoubleSpinBox;
    impEdit->setRange(1, 32);
    impEdit->setSuffix(" Ω");
    impEdit->setValue(8);
    QSpinBox *countEdit = new QSpinBox;
    countEdit->setRange(1, 8);
    countEdit->setValue(2);
    QComboBox *wiringCombo = new QComboBox;
    wiringCombo->addItem("Series");
    wiringCombo->addItem("Parallel");
    wiringCombo->addItem("Series-parallel");
    QDoubleSpinBox *minLoadEdit = new QDoubleSpinBox;
    minLoadEdit->setRange(1, 16);
    minLoadEdit->setSuffix(" Ω");
    minLoadEdit->setValue(4);

    QGroupBox *speakerBox = new QGroupBox("Speakers");
    QFormLayout *speakerForm = new QFormLayout(speakerBox);
    speakerForm->addRow(info("Impedance", "Impedance of one speaker, usually 4 or 8 ohms.\nAll speakers should be the same."), impEdit);
    speakerForm->addRow(info("Number of speakers", "How many speakers you connect to one amplifier chanel."), countEdit);
    speakerForm->addRow(info("Wiring", "Series - one after another, the impedance goes up.\nParallel - all side by side, the impedance goes down.\nSeries-parallel - two series groups connected in parallel."), wiringCombo);

    QGroupBox *ampBox = new QGroupBox("Amplifier");
    QFormLayout *ampForm = new QFormLayout(ampBox);
    ampForm->addRow(info("Minimum load", "The lowest impedance the amplifier can drive.\nYou find it on the back of the amplifier or in its manual."), minLoadEdit);

    QVBoxLayout *inputColumn = new QVBoxLayout;
    inputColumn->addWidget(speakerBox);
    inputColumn->addWidget(ampBox);
    inputColumn->addStretch();
    QLabel *totalLabel = new QLabel;
    QLabel *checkLabel = new QLabel;
    checkLabel->setWordWrap(true);
    QGroupBox *resultBox = new QGroupBox("results");
    QFormLayout *resultForm = new QFormLayout(resultBox);
    resultForm->addRow(info("Total impedance", "What the amplifier sees on its output."), totalLabel);
    resultForm->addRow(info("Amplifier check", "The total impedance must not be lower than the minimum load,\nor the amplifier can overheat."), checkLabel);

    QVBoxLayout *resultColumn = new QVBoxLayout;
    resultColumn->addWidget(resultBox);
    resultColumn->addStretch();

    QHBoxLayout *columns = new QHBoxLayout;
    columns->addLayout(inputColumn, 1);
    columns->addLayout(resultColumn, 1);
    wiringLayout->addLayout(columns, 1);

    auto calculate = [=]() {
        double z = impEdit->value();
        int n = countEdit->value();
        int wiring = wiringCombo->currentIndex();
        double total = 0;
        if (wiring == 0) {
            total = z * n;
        } else if (wiring == 1) {
            total = z / n;
        } else {
            if (n < 4 || n % 2 != 0) {
                totalLabel->setText("-");
                checkLabel->setText("Series-parallel needs an even number of speakers, at least 4.");
                return;
            }
            total = z * n / 4;
        }
        totalLabel->setText(QString("%1 Ω").arg(total, 0, 'f', 1));
        if (total < minLoadEdit->value()) {
            checkLabel->setText("⚠ Too low! The amplifier can overheat.");
        } else {
            checkLabel->setText("OK - the amplifier can drive it.");
        }
    };
    connect(impEdit, &QDoubleSpinBox::valueChanged, this, calculate);
    connect(countEdit, &QSpinBox::valueChanged, this, calculate);
    connect(wiringCombo, &QComboBox::currentIndexChanged, this, calculate);
    connect(minLoadEdit, &QDoubleSpinBox::valueChanged, this, calculate);
    calculate();
    return wiringPage;
}
QWidget *MainWindow::createBandpassPage()
{
    QWidget *bandpassPage = new QWidget;
    QVBoxLayout *bandpassLayout = new QVBoxLayout(bandpassPage);
    bandpassLayout->addWidget(pageHeader("Bandpass", "4th order bandpass box"));
    QComboBox *speakerCombo = new QComboBox;
    QDoubleSpinBox *fsEdit = new QDoubleSpinBox;
    fsEdit->setRange(0, 500);
    fsEdit->setSuffix(" Hz");
    QDoubleSpinBox *qtsEdit = new QDoubleSpinBox;
    qtsEdit->setRange(0, 2);
    qtsEdit->setDecimals(3);
    QDoubleSpinBox *vasEdit = new QDoubleSpinBox;
    vasEdit->setRange(0, 1000);
    vasEdit->setSuffix(" l");
    QDoubleSpinBox *gainEdit = new QDoubleSpinBox;
    gainEdit->setRange(-6, 12);
    gainEdit->setSuffix(" dB");
    QDoubleSpinBox *portEdit = new QDoubleSpinBox;
    portEdit->setRange(2, 30);
    portEdit->setSuffix(" cm");
    portEdit->setValue(10);
    QComboBox *sCombo = new QComboBox;
    sCombo->addItem("0.7 - flat");
    sCombo->addItem("0.6 - wider, small bump");
    sCombo->addItem("0.5 - widest, bigger bump");


    QGroupBox *inputBox = new QGroupBox("Inputs");
    QFormLayout *inputForm = new QFormLayout(inputBox);
    inputForm->addRow(info("Speaker", "Pick a speaker from your database.\nChoose --custom-- to type the values yourself."), speakerCombo);
    inputForm->addRow(info("Fs", "Resonance frequency of the speaker."), fsEdit);
    inputForm->addRow(info("Qts", "Total Q factor of the speaker."), qtsEdit);
    inputForm->addRow(info("Vas", "Equivalent volume of the speakers."), vasEdit);
    inputForm->addRow(info("Gain", "More gain = louder, but a narrower band"), gainEdit);
    inputForm->addRow(info("Port diameter", "Inner diameter of the port tube"), portEdit);
    inputForm->addRow(info("S", "Shape of the response.\n0.7 = flat, smaller = wider band with a small bump."), sCombo);

    QLabel *chamberLabel = new QLabel;
    QLabel *tuningLabel = new QLabel;
    QLabel *portLabel = new QLabel;
    QGroupBox *resultBox = new QGroupBox("Results");
    QFormLayout *resultForm = new QFormLayout(resultBox);
    resultForm->addRow(info("Chambers", "Rear = sealed, front = with the port."), chamberLabel);
    resultForm->addRow(info("Tuning", "Port tuning and the band the box plays."), tuningLabel);
    resultForm->addRow(info("Port", "How long the port tube must be."), portLabel);

    QHBoxLayout *columns = new QHBoxLayout;
    columns->addWidget(inputBox, 1, Qt::AlignTop);
    columns->addWidget(resultBox, 1, Qt::AlignTop);
    bandpassLayout->addLayout(columns);
    BandpassGraph *graph = new BandpassGraph;
    bandpassLayout->addWidget(graph, 1);

    auto calculate = [=]() {
        double fs = fsEdit->value();
        double qts = qtsEdit->value();
        double vas = vasEdit->value();
        double s = 0.7;
        double b = 0.7206;
        if (sCombo->currentIndex() == 1) {
            s = 0.6;
            b = 0.9560;
        } else if (sCombo->currentIndex() == 2) {
            s = 0.5;
            b = 1.2712;
        }
        double qbp = std::pow(10, gainEdit->value() / 40) / (2 * s);
        if (fs <= 0 || qts <= 0 || vas <= 0 || qbp <= qts) {
            chamberLabel->setText("Fill in Fs, Qts and Vas or add more gain");
            tuningLabel->clear();
            portLabel->clear();
            graph->setResponse(0, 0, 0);
            return;
        }
        double vr = vas / (std::pow(qbp / qts, 2) - 1);
        double vf = std::pow(2 * s * qts, 2) * vas;
        double fb = qbp * fs / qts;
        double x = b / qbp;
        double fl = fb * (std::sqrt(x * x + 4) - x) / 2;
        double fh = fl + fb * x;
        double d = portEdit->value();
        double length = 23562.5 * d * d / (fb * fb * vf) - 0.732 * d;
        chamberLabel->setText(QString("Rear %1 l, front %2 l").arg(vr, 0, 'f', 1).arg(vf, 0, 'f', 1));
        tuningLabel->setText(QString("Fb %1 Hz, plays %2 - %3 Hz").arg(fb, 0, 'f', 1).arg(fl, 0, 'f', 0).arg(fh, 0, 'f', 0));
        portLabel->setText(QString("Ø%1 cm, length %2 cm").arg(d, 0, 'f', 1).arg(length, 0, 'f', 1));
        graph->setResponse(fl, fh, gainEdit->value());
    };
    connect(fsEdit, &QDoubleSpinBox::valueChanged, this, calculate);
    connect(qtsEdit, &QDoubleSpinBox::valueChanged, this, calculate);
    connect(vasEdit, &QDoubleSpinBox::valueChanged, this, calculate);
    connect(gainEdit, &QDoubleSpinBox::valueChanged, this, calculate);
    connect(portEdit, &QDoubleSpinBox::valueChanged, this, calculate);
    connect(sCombo, &QComboBox::currentIndexChanged, this, calculate);
    auto switchToCustom = [speakerCombo]() {
        speakerCombo->setCurrentIndex(0);
    };
    connect(fsEdit, &QDoubleSpinBox::valueChanged, this, switchToCustom);
    connect(qtsEdit, &QDoubleSpinBox::valueChanged, this, switchToCustom);
    connect(vasEdit, &QDoubleSpinBox::valueChanged, this, switchToCustom);
    connect(pages, &QStackedWidget::currentChanged, this, [=](int index) {
        if (pages->widget(index) != bandpassPage) {
        return;
    }
    speakerCombo->clear();
    speakerCombo->addItem("--custom--");
    for (const Speaker &s : speakerData) {
        speakerCombo->addItem(s.name);
        }
    });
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
    return bandpassPage;
}

