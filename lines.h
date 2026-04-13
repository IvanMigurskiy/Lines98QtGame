#ifndef LINES_H
#define LINES_H
#pragma once
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <QMessageBox>
#include <QPainter>

#define iNumOfRows 9
#define iNumOfColors 7

class Game
{
public:
int m_iNumOfRows;
int m_iNumOfColors;
int m_iNumOfPoints;
int m_iNumOfBalls;
int m_field[iNumOfRows][iNumOfRows];
int m_iBallSize;
int x0, y0;

Game();

void paint(QPainter& painter);
bool OnNewGame();
bool Throw3Balls(int iNum);
void SetField(int x, int y, int iColor);
void MoveBall(int xFrom, int yFrom, int xTo, int yTo);
void mousePressEvent(QMouseEvent* mousePressEventArgs);
bool IsPath(int xFrom, int yFrom, int xTo, int yTo);
bool Is5InLine(int x, int y, bool bAddPoints);
int CalcPoints(int iNumDeletedBalls);
void Delete5InLine(int x1, int y1, int x2, int y2);
};

#endif // LINES_H
