#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPushButton>
#include <QComboBox>
#include <QScrollArea>
#include <QFile>
#include <QTextStream>
#include <QDebug>
#include <QFileInfo>
#include <QSettings>
#include <QInputDialog>
#include <QMessageBox>
#include <QWidget>
#include <QCloseEvent>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonParseError>
#include <QJsonParseError>
#include <QDir>
#include <QWidget>
#include <QLayout>
#include <QLayoutItem>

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
    ~MainWindow() override;

private slots:
    void eventLoadButton();
    void eventBackButton();
    void eventExitButton();
    void eventResetButton();
    void eventSaveButton();
    void actionResetCounterEinstellen();

protected:
    void closeEvent(QCloseEvent *event) override;

private:
    Ui::MainWindow *ui;
    int savedResetCounterPlatin = 0; //reset counter default zahl
};
#endif // MAINWINDOW_H
