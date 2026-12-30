#include "mainwindow.h"
#include "ui_mainwindow.h"

//todo:
//main hub bildschirm
//lineedit und combobx etwas länger ziehen
//fenster größe immer gleich lassen
//comboboxen nicht scrollbar
//standard hintergrund bilder für main screen und jeweilige generation
//maybe andere bilder zur auwahl stellen oder custom bilder erlauben

QStringList status = {
    "...", "gefangen", "nicht gefangen", "gestorben"
};

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    this->setWindowTitle("Nuzlocke Tracker");

    QString gamesJsonPath = "games/games.json";
    QFile gamesFile(gamesJsonPath);

    //validiere json inhalt
    if (gamesFile.open(QIODevice::ReadOnly)) {
        QByteArray Bytes = gamesFile.readAll();
        gamesFile.close();

        QJsonParseError JsonError;
        QJsonDocument Document = QJsonDocument::fromJson(Bytes, &JsonError);

        if (JsonError.error != QJsonParseError::NoError) {
            qDebug() << "Error in Json Data : " << JsonError.errorString();
            return;
        }
        else {
            qDebug() << "No Error in Json Data.";
        }

        //json lesen und in combobox laden
        if (Document.isArray()) {
            QJsonArray gamesArray = Document.array();
            ui->gamesComboBox->clear();

            for(const QJsonValue &value : gamesArray) {
                if (value.isObject()) {
                    QJsonObject gamesObj = value.toObject();

                    QString id = gamesObj.value("id").toString();
                    QString name = gamesObj.value("name").toString();

                    ui->gamesComboBox->addItem(name, id);
                }
            }
        }
    }

    connect(ui->exitButton, &QPushButton::clicked, this, &MainWindow::eventExitButton);
    connect(ui->resetButton, &QPushButton::clicked, this, &MainWindow::eventResetButton);
    connect(ui->saveButton, &QPushButton::clicked, this, &MainWindow::eventSaveButton);
    connect(ui->loadButton, &QPushButton::clicked, this, &MainWindow::eventLoadButton);
    connect(ui->backButton, &QPushButton::clicked, this, &MainWindow::eventBackButton);
    connect(ui->actionResetCounterEinstellen, &QAction::triggered, this, &MainWindow::actionResetCounterEinstellen);

    //unter welchen namen die gruppiert sind = "daten", definiert den spezifischen namen des programms = "nuzlock_tracker"
    QSettings settings("daten", "nuzlock_tracker");

    settings.beginGroup("LineEdits");
    const auto alleLineEditSave = ui->scrollArea->findChildren<QLineEdit*>();
    for (QLineEdit *edit : alleLineEditSave) {
        if (!edit->objectName().isEmpty()) {
            //liest namen anhand eindeutigen namen
            edit->setText(settings.value(edit->objectName(), "").toString());
        }
    }
    settings.endGroup();

    QList<QComboBox*> alleComboBoxen = ui->scrollArea->findChildren<QComboBox*>();

    settings.beginGroup("ComboBoxen");
    const auto alleComboBoxenSave = ui->scrollArea->findChildren<QComboBox*>();
    for (QComboBox *box : alleComboBoxen) {
        if (!box->objectName().isEmpty()) {
            //combobox index laden
            int savedIndex = settings.value(box->objectName(), 0).toInt();
            box->setCurrentIndex(savedIndex);
        }
    }
    settings.endGroup();

    //gespeicherten reset counter wieder laden
    settings.beginGroup("ResetCounter");
    savedResetCounterPlatin = settings.value("ResetCounter", 0).toInt();
    ui->counterLabel->setText(QString :: number(savedResetCounterPlatin));
    settings.endGroup();
}

void MainWindow::eventExitButton()
{
    close();
}

void MainWindow::eventLoadButton()
{
    QString gameName = ui->gamesComboBox->currentText();
    QString gameId = ui->gamesComboBox->currentData().toString();
    QString selectedGame = "games/" + gameId + ".json";
    qDebug() << selectedGame;

    ui->stackedWidget->setCurrentIndex(1);

    QFile selectedFile(selectedGame);

    //validiere json inhalt
    if (selectedFile.open(QIODevice::ReadOnly)) {
        QByteArray Bytes = selectedFile.readAll();
        selectedFile.close();

        QJsonParseError JsonError;
        QJsonDocument Document = QJsonDocument::fromJson(Bytes, &JsonError);

        if (JsonError.error != QJsonParseError::NoError) {
            qDebug() << "Error in Json Data : " << JsonError.errorString();
            return;
        }
        else {
            qDebug() << "No Error in Json Data.";
        }

        //json lesen und in combobox laden
        if (Document.isObject()) {
            QJsonObject selectedGameObject = Document.object();
            QJsonArray routesArray = selectedGameObject["routes"].toArray();

            int keys = routesArray.size();
            qDebug() << keys;

            int xLabel = 10;
            int yLabel = 50;
            int xLineEdit = 180;
            int yLineEdit = 50;
            int xComboBox = 370;
            int yComboBox = 50;
            for(const QJsonValue &value : routesArray) {
                if (value.isObject()) {
                    QJsonObject gamesObj = value.toObject();
                    QString id = gamesObj.value("id").toString();
                    QString name = gamesObj.value("name").toString();
                    QString number = gamesObj.value("number").toString();
                    qDebug() << "Lade Route: " << name << number;

                    //label erstellen und je nach json passend am linken rand runter schreiben
                    QLabel *label = new QLabel(ui->scrollArea);
                    label->setObjectName(gameId + id + "Label");
                    label->setProperty("dynamisch", true);
                    label->setFrameStyle(QFrame::Panel | QFrame::Sunken);
                    label->setText(name);
                    label->move(xLabel, yLabel);
                    yLabel = yLabel + 50;
                    label->show();

                    //same shit für lineedit und...
                    QLineEdit *edit = new QLineEdit(ui->scrollArea);
                    edit->setObjectName(gameId + id + "LineEdit");
                    edit->setProperty("dynamisch", true);
                    edit->move(xLineEdit, yLineEdit);
                    yLineEdit = yLineEdit + 50;
                    edit->show();

                    //combobox
                    QComboBox *box = new QComboBox(ui->scrollArea);
                    box->setObjectName(gameId + id + "ComboBox");
                    box->setProperty("dynamisch", true);
                    box->move(xComboBox, yComboBox);
                    yComboBox = yComboBox + 50;
                    box->show();
                }
            }
        }
    }

    QList<QComboBox*> alleComboBoxen = ui->scrollArea->findChildren<QComboBox*>();
    for (QComboBox *box : alleComboBoxen) {
        box->addItems(status);
    }

    //unter welchen namen die gruppiert sind = "daten", definiert den spezifischen namen des programms = "nuzlock_tracker"
    QSettings settings("daten", "nuzlock_tracker");

    settings.beginGroup("LineEdits");
    const auto alleLineEditSave = ui->scrollArea->findChildren<QLineEdit*>();
    for (QLineEdit *edit : alleLineEditSave) {
        if (!edit->objectName().isEmpty()) {
            //liest namen anhand eindeutigen namen
            edit->setText(settings.value(edit->objectName(), "").toString());
        }
    }
    settings.endGroup();

    QList<QComboBox*> alleComboBoxen2 = ui->scrollArea->findChildren<QComboBox*>();

    settings.beginGroup("ComboBoxen");
    const auto alleComboBoxenSave = ui->scrollArea->findChildren<QComboBox*>();
    for (QComboBox *box : alleComboBoxen2) {
        if (!box->objectName().isEmpty()) {
            //combobox index laden
            int savedIndex = settings.value(box->objectName(), 0).toInt();
            box->setCurrentIndex(savedIndex);
        }
    }
    settings.endGroup();

    //gespeicherten reset counter wieder laden
    settings.beginGroup("ResetCounter");
    savedResetCounterPlatin = settings.value("ResetCounter", 0).toInt();
    ui->counterLabel->setText(QString :: number(savedResetCounterPlatin));
    settings.endGroup();
}

void MainWindow::eventBackButton()
{
    const auto children = ui->scrollArea->findChildren<QWidget*>();

    for (QWidget *widget : children) {
            //ausnahmen
            if (widget->property("dynamisch").toBool()) {
                 widget->deleteLater();
            }
        }

    ui->stackedWidget->setCurrentIndex(0);
}

void MainWindow::eventResetButton()
{
    QList<QLineEdit*> alleLineEdit = ui->scrollArea->findChildren<QLineEdit*>();
    QList<QComboBox*> alleComboBoxen = ui->scrollArea->findChildren<QComboBox*>();

    for (QLineEdit *lineEdit : alleLineEdit) {
        lineEdit->clear();
    }

    for (QComboBox *box : alleComboBoxen) {
        box->clear();
    }

    for (QComboBox *box : alleComboBoxen) {
        box->addItems(status);
    }

    int wert = ui->counterLabel->text().toInt();
    savedResetCounterPlatin = wert;
    savedResetCounterPlatin++;
    ui->counterLabel->setText(QString::number(savedResetCounterPlatin));
}

void MainWindow::eventSaveButton()
{
    QSettings settings("daten", "nuzlock_tracker");

    settings.beginGroup("LineEdits");
    const auto alleLineEditSave = ui->scrollArea->findChildren<QLineEdit*>();
    for (QLineEdit *edit : alleLineEditSave) {
        if (!edit->objectName().isEmpty()) {
            //liest namen anhand eindeutigen namen
            settings.setValue(edit->objectName(), edit->text());
        }
    }
    settings.endGroup();

    settings.beginGroup("ComboBoxen");
    const auto alleComboBoxenSave = ui->scrollArea->findChildren<QComboBox*>();
    for (QComboBox *box : alleComboBoxenSave) {
        if (!box->objectName().isEmpty()) {
            //speichert position von combobox
            settings.setValue(box->objectName(), box->currentIndex());
        }
    }
    settings.endGroup();

    //reset counter speichern
    settings.beginGroup("ResetCounter");
    settings.setValue("ResetCounter", ui->counterLabel->text());
    settings.endGroup();
}

void MainWindow::actionResetCounterEinstellen()
{
    int value = QInputDialog::getInt(this, "Reset Counter einstellen", "Reset Counter stellen auf...", 0, 0, 2147483647);

    QString neuerWert = QString::number(value);
    ui->counterLabel->setText(neuerWert);
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    event->ignore();
    if (QMessageBox::Yes == QMessageBox::question(this , "Exit", "Programm schließen?\n\nNicht gespeicherte Daten werden gelöscht.", QMessageBox::Yes | QMessageBox::No)) {
        event->accept();
    }
}

MainWindow::~MainWindow()
{
    delete ui;
}