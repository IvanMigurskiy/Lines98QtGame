#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include <QMainWindow>
#include <QFont>
#include <QTimer>
#include <QTime>
#include <fstream>
#include <iostream>
#include "stdio.h"
#include "gamewindow.h"
#include "about.h"
#include "leaders.h"

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
Q_OBJECT
public:
explicit MainWindow(QWidget *parent = 0);
~MainWindow();

private slots:
void on_NewGameButton_clicked();
void on_LoadSavesButton_clicked();
void on_pushButton_4_clicked();
void on_QuitButton_clicked();
void on_Leaders_clicked();

private:
Ui::MainWindow *ui;
GameWindow *wGame;
about *wabout;
Leaders *wLeaders;
};
#endif // MAINWINDOW_H
