/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.12.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QPushButton *redButton;
    QLabel *scoreLabel;
    QPushButton *blueButton;
    QPushButton *greenButton;
    QPushButton *yellowButton;
    QPushButton *startButton;
    QLabel *statusLabel;
    QLabel *bestLabel;
    QComboBox *speedComboBox;
    QLabel *streakLabel;
    QLabel *timeLabel;
    QLabel *label;
    QLabel *livesLabel;
    QLabel *leaderboardLabel;
    QLabel *historyLabel;
    QLabel *turnLabel;
    QPushButton *hintButton;
    QCheckBox *reverseCheckBox;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(513, 600);
        MainWindow->setStyleSheet(QString::fromUtf8("background-color: qlineargradient(spread:pad, x1:0, y1:0, x2:1, y2:1, stop:0 #1a1a2e, stop:1 #16213e);"));
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        redButton = new QPushButton(centralwidget);
        redButton->setObjectName("redButton");
        redButton->setGeometry(QRect(45, 160, 110, 50));
        QFont font;
        font.setFamilies({QString::fromUtf8("Agency FB")});
        font.setBold(true);
        redButton->setFont(font);
        redButton->setStyleSheet(QString::fromUtf8("background-color: red; color: white; border-radius: 10px; font-size: 16px; font-weight: bold; border: none;"));
        scoreLabel = new QLabel(centralwidget);
        scoreLabel->setObjectName("scoreLabel");
        scoreLabel->setGeometry(QRect(10, 108, 115, 21));
        QFont font1;
        font1.setFamilies({QString::fromUtf8("Consolas")});
        font1.setPointSize(11);
        scoreLabel->setFont(font1);
        scoreLabel->setStyleSheet(QString::fromUtf8("color: white;"));
        blueButton = new QPushButton(centralwidget);
        blueButton->setObjectName("blueButton");
        blueButton->setGeometry(QRect(275, 160, 110, 50));
        QFont font2;
        font2.setFamilies({QString::fromUtf8("Agency FB")});
        font2.setPointSize(10);
        font2.setBold(true);
        blueButton->setFont(font2);
        blueButton->setStyleSheet(QString::fromUtf8("background-color: blue; color: black; border-radius: 10px; font-weight: bold; border: none;"));
        greenButton = new QPushButton(centralwidget);
        greenButton->setObjectName("greenButton");
        greenButton->setGeometry(QRect(50, 270, 110, 50));
        greenButton->setFont(font2);
        greenButton->setStyleSheet(QString::fromUtf8("background-color: green; color: black; border-radius: 10px; font-weight: bold; border: none;"));
        yellowButton = new QPushButton(centralwidget);
        yellowButton->setObjectName("yellowButton");
        yellowButton->setGeometry(QRect(280, 270, 110, 50));
        yellowButton->setFont(font2);
        yellowButton->setStyleSheet(QString::fromUtf8("background-color: yellow; color: black; border-radius: 10px; font-weight: bold; border: none;;"));
        startButton = new QPushButton(centralwidget);
        startButton->setObjectName("startButton");
        startButton->setGeometry(QRect(210, 510, 80, 31));
        QFont font3;
        font3.setBold(true);
        startButton->setFont(font3);
        startButton->setStyleSheet(QString::fromUtf8("background-color: #00ff00; color: black; font-weight: bold; font-size: 12px; border-radius: 10px; padding: 5px;"));
        statusLabel = new QLabel(centralwidget);
        statusLabel->setObjectName("statusLabel");
        statusLabel->setGeometry(QRect(45, 470, 220, 21));
        QFont font4;
        font4.setPointSize(7);
        font4.setBold(true);
        font4.setItalic(true);
        statusLabel->setFont(font4);
        statusLabel->setStyleSheet(QString::fromUtf8("color: white; \n"
"font-weight: bold; \n"
"border: 2px solid #00e5ff; \n"
"border-radius: 4px"));
        bestLabel = new QLabel(centralwidget);
        bestLabel->setObjectName("bestLabel");
        bestLabel->setGeometry(QRect(125, 108, 115, 21));
        bestLabel->setFont(font1);
        bestLabel->setStyleSheet(QString::fromUtf8("color: white;"));
        speedComboBox = new QComboBox(centralwidget);
        speedComboBox->addItem(QString());
        speedComboBox->addItem(QString());
        speedComboBox->addItem(QString());
        speedComboBox->setObjectName("speedComboBox");
        speedComboBox->setGeometry(QRect(370, 470, 101, 21));
        QFont font5;
        font5.setPointSize(8);
        font5.setBold(true);
        font5.setItalic(true);
        speedComboBox->setFont(font5);
        speedComboBox->setAcceptDrops(false);
        streakLabel = new QLabel(centralwidget);
        streakLabel->setObjectName("streakLabel");
        streakLabel->setGeometry(QRect(245, 108, 145, 21));
        streakLabel->setFont(font1);
        streakLabel->setStyleSheet(QString::fromUtf8("color: white;"));
        timeLabel = new QLabel(centralwidget);
        timeLabel->setObjectName("timeLabel");
        timeLabel->setGeometry(QRect(395, 108, 115, 21));
        timeLabel->setFont(font1);
        label = new QLabel(centralwidget);
        label->setObjectName("label");
        label->setGeometry(QRect(10, 10, 81, 16));
        QFont font6;
        font6.setFamilies({QString::fromUtf8("Consolas")});
        font6.setItalic(true);
        font6.setUnderline(true);
        font6.setStrikeOut(true);
        label->setFont(font6);
        label->setStyleSheet(QString::fromUtf8("color: #00e5ff;"));
        livesLabel = new QLabel(centralwidget);
        livesLabel->setObjectName("livesLabel");
        livesLabel->setGeometry(QRect(20, 60, 61, 16));
        leaderboardLabel = new QLabel(centralwidget);
        leaderboardLabel->setObjectName("leaderboardLabel");
        leaderboardLabel->setGeometry(QRect(45, 359, 190, 101));
        QFont font7;
        font7.setFamilies({QString::fromUtf8("Consolas")});
        font7.setPointSize(9);
        leaderboardLabel->setFont(font7);
        leaderboardLabel->setStyleSheet(QString::fromUtf8("color: white; border: 1px solid #00e5ff; border-radius: 4px; padding: 3px;"));
        leaderboardLabel->setAlignment(Qt::AlignmentFlag::AlignLeft|Qt::AlignmentFlag::AlignTop);
        historyLabel = new QLabel(centralwidget);
        historyLabel->setObjectName("historyLabel");
        historyLabel->setGeometry(QRect(265, 359, 200, 101));
        historyLabel->setFont(font7);
        historyLabel->setStyleSheet(QString::fromUtf8("color: white; border: 1px solid #00e5ff; border-radius: 4px; padding: 3px;"));
        historyLabel->setAlignment(Qt::AlignmentFlag::AlignLeft|Qt::AlignmentFlag::AlignTop);
        turnLabel = new QLabel(centralwidget);
        turnLabel->setObjectName("turnLabel");
        turnLabel->setGeometry(QRect(290, 470, 80, 21));
        turnLabel->setStyleSheet(QString::fromUtf8("color: white; font-weight: bold;"));
        hintButton = new QPushButton(centralwidget);
        hintButton->setObjectName("hintButton");
        hintButton->setGeometry(QRect(45, 510, 100, 31));
        hintButton->setStyleSheet(QString::fromUtf8("background-color: #ff9800; color: black; font-weight: bold; font-size: 12px; border-radius: 10px; padding: 5px;"));
        reverseCheckBox = new QCheckBox(centralwidget);
        reverseCheckBox->setObjectName("reverseCheckBox");
        reverseCheckBox->setGeometry(QRect(340, 515, 140, 21));
        reverseCheckBox->setStyleSheet(QString::fromUtf8("color: white; font-weight: bold;"));
        MainWindow->setCentralWidget(centralwidget);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "Simon Says Game", nullptr));
        redButton->setText(QCoreApplication::translate("MainWindow", "RED", nullptr));
        scoreLabel->setText(QCoreApplication::translate("MainWindow", "Score: 0 \342\255\220", nullptr));
        blueButton->setText(QCoreApplication::translate("MainWindow", "BLUE", nullptr));
        greenButton->setText(QCoreApplication::translate("MainWindow", "GREEN", nullptr));
        yellowButton->setText(QCoreApplication::translate("MainWindow", "YELLOW", nullptr));
        startButton->setText(QCoreApplication::translate("MainWindow", "Start Game", nullptr));
        statusLabel->setText(QCoreApplication::translate("MainWindow", "Watch Colors!!", nullptr));
        bestLabel->setText(QCoreApplication::translate("MainWindow", "Best:  0 \360\237\217\206", nullptr));
        speedComboBox->setItemText(0, QCoreApplication::translate("MainWindow", "Easy", nullptr));
        speedComboBox->setItemText(1, QCoreApplication::translate("MainWindow", "Medium", nullptr));
        speedComboBox->setItemText(2, QCoreApplication::translate("MainWindow", "Hard", nullptr));

        speedComboBox->setCurrentText(QCoreApplication::translate("MainWindow", "Easy", nullptr));
        speedComboBox->setPlaceholderText(QString());
        streakLabel->setText(QCoreApplication::translate("MainWindow", "Streak:  0 \360\237\224\245", nullptr));
        timeLabel->setText(QCoreApplication::translate("MainWindow", "Time:  0 \342\217\261\357\270\217", nullptr));
        label->setText(QCoreApplication::translate("MainWindow", "SIMON SAYS", nullptr));
        livesLabel->setText(QCoreApplication::translate("MainWindow", "\342\235\244\357\270\217\342\235\244\357\270\217\342\235\244\357\270\217", nullptr));
        leaderboardLabel->setText(QCoreApplication::translate("MainWindow", "TOP 5", nullptr));
        historyLabel->setText(QCoreApplication::translate("MainWindow", "HISTORY", nullptr));
        turnLabel->setText(QCoreApplication::translate("MainWindow", "Turn: -", nullptr));
        hintButton->setText(QCoreApplication::translate("MainWindow", "Hint (3)", nullptr));
        reverseCheckBox->setText(QCoreApplication::translate("MainWindow", "Reverse Mode", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
