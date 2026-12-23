#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QApplication>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    // Ye buttons dabane par khud chalte hain (Qt naam se connect kar deta hai)
    void on_startButton_clicked();
    void on_redButton_clicked();
    void on_greenButton_clicked();
    void on_blueButton_clicked();
    void on_yellowButton_clicked();
    void on_hintButton_clicked();
    void tick();                    // har 1 second baad chalta hai

private:
    Ui::MainWindow *ui;

    // Game ke functions
    void startGame();
    void nextLevel();
    void showSequence();
    void flashButton(int color);
    void playerPressed(int color);
    int  getExpected();
    void levelComplete();
    void wrongMove(QString message);
    void gameOver(bool won);
    void setButtonsEnabled(bool enabled);
    void shuffleButtons();
    void resetButtons();
    void saveScore(int s);
    void updateLabels();
    void updateLeaderboard();
    void updateHistory();
    void wait(int ms);
};

#endif // MAINWINDOW_H
