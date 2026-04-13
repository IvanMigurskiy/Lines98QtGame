#ifndef GAMEWINDOW_H
#define GAMEWINDOW_H
#include <QMainWindow>
#include <QMouseEvent>
#include <QPainter>
#include <QTimer>
#include <QMessageBox>
#include <QInputDialog>
#include "lines.h"
#include "stdlib.h"

namespace Ui {
class GameWindow;
}

class GameWindow : public QMainWindow
{
Q_OBJECT
public:
explicit GameWindow(QWidget *parent = nullptr);
~GameWindow();

QTimer *timer;
void onng();
Game g;

signals:
void wMain();

private slots:
void OnTimer();
void on_actionMenu_triggered();
void on_actionSave_triggered();
void on_actionEnd_game_triggered();

protected:
void paintEvent(QPaintEvent* paintEventArgs);
void mousePressEvent(QMouseEvent* mousePressEventArgs);
void InputName();
int CalcTop(int p);
void WriteTop(int place, int points, const char *n);
void EndGame();

private:
Ui::GameWindow *ui;
};
#endif // GAMEWINDOW_H
