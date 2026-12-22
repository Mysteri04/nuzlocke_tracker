#include "mainwindow.h"
#include "ui_mainwindow.h"

//todo:
//json anlegen für games und dann jeweils für das game json mit routen
//main hub bildschirm
//fenster größe immer gleich lassen
//comboboxen nicht scrollbar
//combobox für versions auswahl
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
    QString selectedGame = ui->gamesComboBox->currentText();
    qDebug() << selectedGame;

    ui->stackedWidget->setCurrentIndex(1);

    QList<QComboBox*> alleComboBoxen = ui->scrollArea->findChildren<QComboBox*>();

    for (QComboBox *box : alleComboBoxen) {
        box->addItems(status);
    }
}

void MainWindow::eventBackButton()
{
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