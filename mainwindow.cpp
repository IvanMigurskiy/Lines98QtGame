#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent) :
QMainWindow(parent),
ui(new Ui::MainWindow)
{
ui->setupUi(this);
setFixedSize(width(), height());
setWindowTitle("LINES 98");
wGame = new GameWindow();
wabout = new about();
wLeaders = new Leaders();

connect(wGame, &GameWindow::wMain, this, &MainWindow::show);
connect(wabout, &about::wMain, this, &MainWindow::show);
connect(wLeaders, &Leaders::wMain, this, &MainWindow::show);
}

MainWindow::~MainWindow()
{
delete wGame;
delete wLeaders;
delete wabout;
delete ui;
}

void MainWindow::on_NewGameButton_clicked()
{
wGame->onng();
wGame->show();
this->close();
}

void MainWindow::on_LoadSavesButton_clicked()
{
FILE *f;
f = fopen("../LINES/save.txt", "r");
int points, balls, colors, rows;
fscanf(f, "%d %d %d %d\n", &points, &balls, &rows, &colors);
wGame->g.m_iNumOfPoints=points;
wGame->g.m_iNumOfBalls=balls;
for(int j=0;j<rows;j++){
for(int i=0;i<rows && !feof(f);i++){
int c;
fscanf(f, "%d ", &c);
wGame->g.m_field[i][j]=c;
}
}
fclose(f);
wGame->show();
this->close();
}
