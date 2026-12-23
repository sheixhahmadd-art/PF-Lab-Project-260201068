#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <cstdlib>
#include <ctime>
#include <QTimer>
#include <QEventLoop>

// ======================================//
// 1.      Variables and Arrays          //
//=======================================//

// Maximum Limits for Arrays
const int MAX_LEVEL   = 50;  // Max Levels in the Game.
const int MAX_HISTORY = 10;  // Max past scores to remember.
const int TOP_SIZE    = 5;   // Top 5 Leaderboard Size

// Difficulty setting:  0 = Easy, 1 = Medium, 2 = Hard

int  flashTimeList[3] = {750, 500, 250};        // flash speed in ms (Higher number = slower flash time)
int  livesList[3]     = {3, 3, 2};              // Number of Lives for each mode
int  maxLevelList[3]  = {10, 15, 20};           // Levels required to Win
int  turnLimitList[3] = {10, 7, 5};             // Seconds Allowed to click next button
bool shuffleList[3]   = {false, true, true};    // buttons shuffle (change initial positions)

int  sequence[MAX_LEVEL];                        // computer generated sequence (0=red 1=green 2=blue 3=yellow)
int  level = 0;                                 //Current Level of Player
int  inputIndex = 0;                            //correctly clicked Buttons 
int  score = 0;                                 //Player's total score
int  streak = 0;                                //Correct answers in a row
int lives = 3;                                  //Player's Lives (hearts)
int  hints = 3;                                 // Hints left
int flashSpeed = 750;                           //Current speed of flshing (Controlled by difficulty)
int maxLevel = 10;                              //Current Max Level (Controlled by Difficulty)
int turnLimit = 10;                             //Current time per limit
int  turnLeft = 0;                              //Seconds left in current turn
int  totalSeconds = 0;                          //Total time played

bool playerTurn = false;                        //Is it the player's turn to click?
bool gameRunning = false;                       //Is the game currently activr?
bool reverseMode = false;                       //Is reverse mode on?

//Leaderboard and History
int topScores[TOP_SIZE] = {0, 0, 0, 0, 0};      // Stores highest 5 scores
int history[MAX_HISTORY];                       // Stores recent games scores
int historyCount = 0;                           //Games played

//Button handling
QPushButton *buttons[4];                        // Array to store references to 4 color Buttons
int posX[4], posY[4];                           // Store starting X and Y Positions Of Buttons
int slot[4] = {0, 1, 2, 3};                     // Position of Every Button

// Button Colors (Style)
QString normalStyle[4] = {
    "background-color: #ff4d4d; color: white; border-radius: 12px; font-size: 20px; font-weight: bold; border: none;", //RED
    "background-color: #2ecc71; color: white; border-radius: 12px; font-size: 20px; font-weight: bold; border: none;", //Green
    "background-color: #3b82f6; color: white; border-radius: 12px; font-size: 20px; font-weight: bold; border: none;", //Blue
    "background-color: #facc15; color: black; border-radius: 12px; font-size: 20px; font-weight: bold; border: none;"  //Yellow
};
QString flashStyle = "background-color: white; color: black; border-radius: 24px; font-size: 20px; font-weight: bold; border: 4px solid #00e5ff;"; //White Flash

//=======================================================================//
//               NORMAL FUNCTIONS (WITHOUT QT Creator)                   //
//=======================================================================//

//      Bubble sorting: (Highest to Lowest)
void bubbleSort(int *arr, int n){
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            //if currrent is smaller than the next, swap them.
            if (arr[j] < arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        } }
}
 
//  Finds Highest Number In Array
int findHighest(int *arr, int n){
    int highest = 0;
    for (int i = 0; i < n; i++) {
        if (arr[i] > highest) {
            highest = arr[i];
        }
    }
    return highest;
}

//    Find Average of Array
double findAverage(int *arr, int n){
    if (n == 0) {                     //Prevent dividion by 0
        return 0;
    }
    int sum = 0;
    for (int i = 0; i < n; i++) {
        sum += arr[i];                //add all elements
    }
    return (double)sum / n;          // Divide by total number of elements
}

// Combo multiplier: Higher the streak, higher the points.
int getMultiplier()
{
    if (streak >= 6) {
        return 3;                    // 3x if streak is 6 or more
    }
    else if (streak >= 3) {
        return 2;                   // 2x if streak is 3 or more
    }
    return 1;                       // 1x points normally
}

//==========================================================//
//                WINDOW SETUP (QT Creator)                 //
//==========================================================//

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow){
    ui->setupUi(this);                  // Set up GUI
    srand(time(0));                     // Random number generator with current time

    //  Putting Buttons into Arrays for Loop controling
    buttons[0] = ui->redButton;
    buttons[1] = ui->greenButton;
    buttons[2] = ui->blueButton;
    buttons[3] = ui->yellowButton;

    //  Save Initial Positions of all 4 buttons
    for (int i = 0; i < 4; i++) {
        posX[i] = buttons[i]->x();
        posY[i] = buttons[i]->y();
        buttons[i]->setStyleSheet(normalStyle[i]);  // Apply Normal color
    }

   //    Timer Setup: Runs the tick() function every 1000 milliseconds (1 second)
    QTimer *gameTimer = new QTimer(this);
    connect(gameTimer, &QTimer::timeout, this, &MainWindow::tick);
    gameTimer->start(1000);

    setButtonsEnabled(false);                   // Disable buttons at start
    updateLabels();                             // Update text on screen
    updateLeaderboard();                        // Show top 5 scores
    updateHistory();                            // Show Game history
    ui->statusLabel->setText("Press Start!");   // Default status message
}

MainWindow::~MainWindow(){
    delete ui;                                  // Clean up memory
}

//  Pause game for 1000ms Without Freezing Window
void MainWindow::wait(int ms){
    if (!isVisible()) {
        return;                                 // Don't wait if window is closed
    }
    QEventLoop loop;
    QTimer::singleShot(ms, &loop, &QEventLoop::quit); // Wait for 'ms' time
    loop.exec();
}

//Enable or Disable all 4 color buttons at once
void MainWindow::setButtonsEnabled(bool enabled){
    for (int i = 0; i < 4; i++) {
        buttons[i]->setEnabled(enabled);
    }
}

//    Shuffle Buttons (Change their Positions)
void MainWindow::shuffleButtons()
{
    for (int i = 0; i < 4; i++) {
        slot[i] = (slot[i] + 1) % 4;                // Move to next slot
        buttons[i]->move(posX[slot[i]], posY[slot[i]]); // Move button visually
    }
}

//   Reset buttons to their original positions
void MainWindow::resetButtons()
{
    for (int i = 0; i < 4; i++) {
        slot[i] = i;                               // Reset slot to default
        buttons[i]->move(posX[i], posY[i]);        // Move back to original positions
    }
}

//=====================================================//
//                 LABELS UPDATE                       //
//=====================================================//

// Updates all next text on the screen (score, lives, time, etc.)
void MainWindow::updateLabels(){
    // Convert numbers to text and show them
    ui->scoreLabel->setText("Score: " + QString::number(score));
    ui->streakLabel->setText("Streak: " + QString::number(streak));
    ui->timeLabel->setText("Time: " + QString::number(totalSeconds));
    ui->bestLabel->setText("Best: " + QString::number(topScores[0]));
    
    //   Create Lives (Hearts) based on remaining Lives using loop
    QString hearts = "";
    for (int i = 0; i < lives; i++) {
        hearts += "❤️ ";
    }
    ui->livesLabel->setText(hearts);
}

//  Update top 5 Scores list on screen
void MainWindow::updateLeaderboard()
{
    QString text = "TOP 5 SCORES";
    for (int i = 0; i < TOP_SIZE; i++) {
        text += "\n" + QString::number(i + 1) + ". " + QString::number(topScores[i]);
    }
    ui->leaderboardLabel->setText(text);
}

//Update Game history List on Screen
void MainWindow::updateHistory()
{
    QString text = "GAME HISTORY";
    text += "\nGames played: " + QString::number(historyCount);
    text += "\nAverage: " + QString::number(findAverage(history, historyCount), 'f', 1);
    text += "\nHighest: " + QString::number(findHighest(history, historyCount));
    if (historyCount > 0) {                              //Show last score if a game is played
        text += "\nLast: " + QString::number(history[historyCount - 1]);
    }
    ui->historyLabel->setText(text);
}

// Save Score In History and LeaderBoard 
void MainWindow::saveScore(int s){
    // History: If the array is full, shift old scores back by one space
    if (historyCount == MAX_HISTORY) {
        for (int i = 0; i < MAX_HISTORY - 1; i++) {
            history[i] = history[i + 1];
        }
        historyCount--;
    }
    // Add new Score to History and Increase Count

    history[historyCount] = s;
    historyCount++;

    // Leaderboard:   If the new score is higher than the 5th place score, replace it
    if (s > topScores[TOP_SIZE - 1]) {
        topScores[TOP_SIZE - 1] = s;
        bubbleSort(topScores, TOP_SIZE);  // Sort leaderboard to fix order
    }
}

//========================================================//
//                       GAME LOGIC                       //
//========================================================//

// Function runs when start button is clicked
void MainWindow::startGame(){
    int d = ui->speedComboBox->currentIndex();      // Get selected difficulty
    flashSpeed  = flashTimeList[d];                 // Set speed based on difficulty
    lives       = livesList[d];                     // Set lives based on difficulty
    maxLevel    = maxLevelList[d];                  // Set max levels based on difficulty
    turnLimit   = turnLimitList[d];                 // Set turn Limit
    reverseMode = ui->reverseCheckBox->isChecked(); // Check if reverse mode is ticked

//  Reset all starts for a new game.
    level = 0;
    score = 0;
    streak = 0;
    hints = 3;
    totalSeconds = 0;
    gameRunning = true;

    resetButtons();                                  // Put buttons back to starting positions
    updateLabels();                                  // Reset the UI text

    // Disable start button and settings during gameplay
    ui->startButton->setEnabled(false);
    ui->speedComboBox->setEnabled(false);
    ui->reverseCheckBox->setEnabled(false);

    nextLevel();                                      // Start Level 
}

//   Generate New random Sequence for Next Level
void MainWindow::nextLevel(){
    level++;                                          // Increase level number
    for (int i=0; i<level; i++){
        sequence[i] = rand()%4;                       // Generate random colors (0, 1, 2, 3)
    }
    shuffleButtons();                                 // Change button positions
    showSequence();                                   // Show new sequence to player
}

//   Show the color Sequence to the Player
void MainWindow::showSequence(){

    playerTurn = false;                               // Block player from clicking
    inputIndex = 0;                                   // Reset player's progress
    setButtonsEnabled(false);                         // Disable buttons temporarily
    ui->statusLabel->setText("Watch Colors!!");       // Show message
    updateLabels();   

    wait(600);                                         // Short pause before starting
    // Loop through the sequence array
    for (int i = 0; i < level; i++) {
        flashButton(sequence[i]);                      // Flash each button
        wait(flashSpeed / 2);                          // wait between flashes
    }
 
    // Check if reverse mode is on
    if (reverseMode) {
        ui->statusLabel->setText("Your Turn (REVERSE!)");
    }
    else {
        ui->statusLabel->setText("Your Turn");
    }
    turnLeft = turnLimit;                               // Reset timer for player's turn
    playerTurn = true;                                  // Give turn to player
    setButtonsEnabled(true);                            // Enable buttons for clicking
    updateLabels();
}

//Flash buttons and Play Sound
void MainWindow::flashButton(int color)
{
    QApplication::beep();                               // Play a sound
    buttons[color]->setStyleSheet(flashStyle);          // Turn button twice
    wait(flashSpeed / 2);                               // Wait for a moment
    buttons[color]->setStyleSheet(normalStyle[color]);  // Turn back to original color
}

// Check which color the player should press next color
int MainWindow::getExpected(){
    if (reverseMode) {
        return sequence[level - 1 - inputIndex];        // If Reverse, go backwards
    }
    return sequence[inputIndex];                        // otherwise, go forwards
}

// Runs When Player clicks any button.
void MainWindow::playerPressed(int color){

    //Ignore clicks if it is not Player's Turn
    if (!playerTurn) {
        return;
    }
    playerTurn = false;
    setButtonsEnabled(false);                          // Disable Buttons Tamporarily

    // If Clicked button is Wrong
    if (color != getExpected()) {
        wrongMove("Wrong! ❌");                        // Call the wrong move function
        return;
    }

    //If the clicked button is correct
    flashButton(color);
    inputIndex++;                                      //  Move to Next Step

    //If whole Sequence Is Completed
    if (inputIndex == level) {
        levelComplete();                               // Move to next level
    }
    else {       //If Sequence is not Completed, Give Another chance to click

        turnLeft = turnLimit;    
        playerTurn = true;
        setButtonsEnabled(true);
        updateLabels();
    }
}

//   Runs when player completes a Level successfully
void MainWindow::levelComplete()
{
    streak++;                                         // Increase Streak
    int points = 10 * getMultiplier();                // Caculate points
    score += points;                                  // Add points to total scorerrr
    updateLabels();

    //Check if player has reached the mex level to win
    if (level == maxLevel) {
        gameOver(true);                               // Call gameOver with "Win" status
        return;
    }
// Show success message and time before the next level
    ui->statusLabel->setText("Correct! +" + QString::number(points) + " (x" + QString::number(getMultiplier()) + ")");
    wait(800);
    nextLevel();
}

//  Runs when player makes a wrong move or time is up
void MainWindow::wrongMove(QString message)
{
    lives--;                                          // Reduce one life
    streak = 0;                                       // Reset streak to zero
    updateLabels();

    // If lives are left, show message and replay sequence
    if (lives == 0) {
        flashButton(getExpected());                   // Show the coorrect answer before ending
        gameOver(false);                              // Call gameOver with "Lose" status
        return;
    }

    // If lives are left, show message and replay sequence 
    ui->statusLabel->setText(message + " Try again");
    wait(1200);
    showSequence();                                   // Restart the sequence
}

//  Runs when the game ends (Win or lose)
void MainWindow::gameOver(bool won)
{
    gameRunning = false;                              // Stop the Timer
    playerTurn = false;
    setButtonsEnabled(false);                         // Disable buttons

    bool newBest = (score > topScores[0]);            // Check if player broke the record
    saveScore(score);                                 // Save score to history and leaderboard
    updateLabels();
    updateLeaderboard();
    updateHistory();

    if (won) {
        ui->statusLabel->setText("You Win! 🎉 Score: " + QString::number(score));
    }
    else {
        QString message = "Game Over! Score: " + QString::number(score);
        if (newBest) {
            message += " NEW BEST!";
        }
        ui->statusLabel->setText(message);
    }

    // Enable buttons to play again
    ui->startButton->setText("Play Again");
    ui->startButton->setEnabled(true);
    ui->speedComboBox->setEnabled(true);
    ui->reverseCheckBox->setEnabled(true);
}

//  Runs every 1 second : Updates time and checks turn timer (QTimer)
void MainWindow::tick()
{
    if (!gameRunning) {
        return;                                      // Do nothing if game is not active
    }
    totalSeconds++;                                  // Increase total game time

    // If it is player's turn, Countdown the turn timer
    if (playerTurn) {
        turnLeft--;
        if (turnLeft <= 0) {
            playerTurn = false;
            setButtonsEnabled(false);
            wrongMove("Time up! ⏰");                // Treat time as a wrong move
            return;
        }
    }
    updateLabels();                                  // Update UI
}

//======================================================//
//                     BUTTON SLOTS                     //
//======================================================//

void MainWindow::on_startButton_clicked()  { startGame(); }      // Click start
void MainWindow::on_redButton_clicked()    { playerPressed(0); } // Click Red
void MainWindow::on_greenButton_clicked()  { playerPressed(1); } // Click Green
void MainWindow::on_blueButton_clicked()   { playerPressed(2); } // Click Blue
void MainWindow::on_yellowButton_clicked() { playerPressed(3); } // Click Yellow

// Hint: It flashes correct next color (3 times in whole game)
void MainWindow::on_hintButton_clicked()
{
    // Ignore if it's not player's turn or no hints left
    if (!playerTurn || hints == 0) {
        return;
    }
    hints--;                                                 // Use one hint
    playerTurn = false;
    setButtonsEnabled(false);

    flashButton(getExpected());                             // Flash the currect button

    turnLeft = turnLimit;                                   // Reset turn timer
    playerTurn = true;
    setButtonsEnabled(true);
    updateLabels();
}
