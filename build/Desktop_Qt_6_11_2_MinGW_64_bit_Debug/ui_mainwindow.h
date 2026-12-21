/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.11.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtGui/QAction>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenu>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QScrollArea>
#include <QtWidgets/QStackedWidget>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QAction *actionResetCounterEinstellen;
    QWidget *centralwidget;
    QStackedWidget *stackedWidget;
    QWidget *page;
    QLabel *label;
    QPushButton *exitButton;
    QComboBox *gamesComboBox;
    QPushButton *loadButton;
    QWidget *page_2;
    QScrollArea *scrollArea;
    QWidget *scrollAreaWidgetContents;
    QLabel *resetCounterLabel;
    QLabel *counterLabel;
    QPushButton *saveButton;
    QPushButton *resetButton;
    QPushButton *backButton;
    QStatusBar *statusbar;
    QMenuBar *menubar;
    QMenu *menuNuzlocke_Tracker;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(691, 533);
        actionResetCounterEinstellen = new QAction(MainWindow);
        actionResetCounterEinstellen->setObjectName("actionResetCounterEinstellen");
        QIcon icon(QIcon::fromTheme(QIcon::ThemeIcon::EditCut));
        actionResetCounterEinstellen->setIcon(icon);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        stackedWidget = new QStackedWidget(centralwidget);
        stackedWidget->setObjectName("stackedWidget");
        stackedWidget->setGeometry(QRect(0, 0, 691, 511));
        stackedWidget->setAutoFillBackground(true);
        page = new QWidget();
        page->setObjectName("page");
        label = new QLabel(page);
        label->setObjectName("label");
        label->setGeometry(QRect(290, 20, 91, 18));
        label->setMinimumSize(QSize(0, 0));
        label->setTextFormat(Qt::TextFormat::AutoText);
        exitButton = new QPushButton(page);
        exitButton->setObjectName("exitButton");
        exitButton->setGeometry(QRect(590, 20, 80, 24));
        gamesComboBox = new QComboBox(page);
        gamesComboBox->setObjectName("gamesComboBox");
        gamesComboBox->setGeometry(QRect(280, 60, 111, 24));
        loadButton = new QPushButton(page);
        loadButton->setObjectName("loadButton");
        loadButton->setGeometry(QRect(590, 60, 80, 24));
        stackedWidget->addWidget(page);
        page_2 = new QWidget();
        page_2->setObjectName("page_2");
        scrollArea = new QScrollArea(page_2);
        scrollArea->setObjectName("scrollArea");
        scrollArea->setGeometry(QRect(0, 0, 681, 501));
        scrollArea->setWidgetResizable(true);
        scrollAreaWidgetContents = new QWidget();
        scrollAreaWidgetContents->setObjectName("scrollAreaWidgetContents");
        scrollAreaWidgetContents->setGeometry(QRect(0, 0, 679, 499));
        resetCounterLabel = new QLabel(scrollAreaWidgetContents);
        resetCounterLabel->setObjectName("resetCounterLabel");
        resetCounterLabel->setGeometry(QRect(510, 90, 77, 16));
        counterLabel = new QLabel(scrollAreaWidgetContents);
        counterLabel->setObjectName("counterLabel");
        counterLabel->setGeometry(QRect(600, 90, 63, 16));
        counterLabel->setFocusPolicy(Qt::FocusPolicy::ClickFocus);
        saveButton = new QPushButton(scrollAreaWidgetContents);
        saveButton->setObjectName("saveButton");
        saveButton->setGeometry(QRect(580, 10, 80, 24));
        resetButton = new QPushButton(scrollAreaWidgetContents);
        resetButton->setObjectName("resetButton");
        resetButton->setGeometry(QRect(580, 50, 80, 24));
        backButton = new QPushButton(scrollAreaWidgetContents);
        backButton->setObjectName("backButton");
        backButton->setGeometry(QRect(570, 160, 80, 24));
        scrollArea->setWidget(scrollAreaWidgetContents);
        stackedWidget->addWidget(page_2);
        MainWindow->setCentralWidget(centralwidget);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 691, 21));
        menuNuzlocke_Tracker = new QMenu(menubar);
        menuNuzlocke_Tracker->setObjectName("menuNuzlocke_Tracker");
        MainWindow->setMenuBar(menubar);

        menubar->addAction(menuNuzlocke_Tracker->menuAction());
        menuNuzlocke_Tracker->addAction(actionResetCounterEinstellen);

        retranslateUi(MainWindow);

        stackedWidget->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        actionResetCounterEinstellen->setText(QCoreApplication::translate("MainWindow", "Reset Counter manuell einstellen", nullptr));
        label->setText(QCoreApplication::translate("MainWindow", "Nuzlocke Tracker", nullptr));
        exitButton->setText(QCoreApplication::translate("MainWindow", "Exit", nullptr));
        loadButton->setText(QCoreApplication::translate("MainWindow", "Load", nullptr));
        resetCounterLabel->setText(QCoreApplication::translate("MainWindow", "Reset Counter:", nullptr));
        counterLabel->setText(QCoreApplication::translate("MainWindow", "0", nullptr));
        saveButton->setText(QCoreApplication::translate("MainWindow", "Save", nullptr));
        resetButton->setText(QCoreApplication::translate("MainWindow", "Reset", nullptr));
        backButton->setText(QCoreApplication::translate("MainWindow", "Back", nullptr));
        menuNuzlocke_Tracker->setTitle(QCoreApplication::translate("MainWindow", "Einstellungen", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
