#include "lines.h"
#include <QMessageBox>
#include <stdio.h>
#include <stdlib.h>

Game::Game()
{
m_iNumOfColors=7; // максимум цветов
m_iNumOfRows=9;
(*this).OnNewGame();
}

int Game::CalcPoints(int iNumDeletedBalls)
{
if(iNumDeletedBalls<5){
return 0;
}
else{
return 2 * iNumDeletedBalls * iNumDeletedBalls - 20 * iNumDeletedBalls + 60;
}
}

void Game::MoveBall(int xFrom, int yFrom, int xTo, int yTo)
{
// обмен шарика и пустого места
int iTmp = m_field[xTo][yTo];
SetField(xTo, yTo, m_field[xFrom][yFrom]);
SetField(xFrom, yFrom, iTmp);
}

bool Game::IsPath(int xFrom, int yFrom, int xTo, int yTo)
{
bool bPathIsFound=false;
int iField[iNumOfRows][iNumOfRows];
for(int j=0;j<iNumOfRows;j++){
for(int i=0;i<iNumOfRows;i++){
iField[i][j]=m_field[i][j];
}
}
int iMaxPathLength=iNumOfRows*iNumOfRows+1;
iField[xFrom][yFrom]=-1; // стартовая точка
iField[xTo][yTo]=iMaxPathLength; // конечная точка
int iNextSearch=-1;
bool bContSearch = true;

while(bContSearch){
bContSearch=false;
for(int j=0;j<iNumOfRows;j++){
for(int i=0;i<iNumOfRows;i++){
if(iField[i][j]==iNextSearch){
bool bIsLeft=(i==0);
bool bIsRight=(i==(iNumOfRows-1));
bool bIsTop=(j==0);
bool bIsBottom=(j==(iNumOfRows-1));

// слева
if(!bIsLeft){
if(iField[i-1][j]==iMaxPathLength){
bPathIsFound=true;
return bPathIsFound;
}
if(iField[i-1][j]==0){
iField[i-1][j]=iNextSearch-1;
bContSearch=true;
}
}
// справа
if(!bIsRight){
if(iField[i+1][j]==iMaxPathLength){
bPathIsFound=true;
return bPathIsFound;
}
if(iField[i+1][j]==0){
iField[i+1][j]=iNextSearch-1;
bContSearch=true;
}
}
// сверху
if(!bIsTop){
if(iField[i][j-1]==iMaxPathLength){
bPathIsFound=true;
return bPathIsFound;
}
if(iField[i][j-1]==0){
iField[i][j-1]=iNextSearch-1;
bContSearch=true;
}
}
// снизу
if(!bIsBottom){
if(iField[i][j+1]==iMaxPathLength){
bPathIsFound=true;
return bPathIsFound;
}
if(iField[i][j+1]==0){
iField[i][j+1]=iNextSearch-1;
bContSearch=true;
}
}
}
}
}
iNextSearch--;
}
return bPathIsFound;
}

bool Game::Is5InLine(int x, int y, bool bAddPoints)
{
// Проверка на линию из 5 или более шариков
int i;
bool bSeeFuther;
int iO=0, iW=0, iN=0, iS=0;
int iNO=0, iNW=0, iSO=0, iSW=0;
bool bRes=false;

// вправо
bSeeFuther=true; i=1;
while(x+i<iNumOfRows && bSeeFuther){
bSeeFuther=false;
if(m_field[x+i][y]==m_field[x][y]){
iO++;
bSeeFuther=true;
}
i++;
}

// влево
bSeeFuther=true; i=1;
while(x-i>=0 && bSeeFuther){
bSeeFuther=false;
if(m_field[x-i][y]==m_field[x][y]){
iW++;
bSeeFuther=true;
}
i++;
}

// вниз
bSeeFuther=true; i=1;
while(y+i<iNumOfRows && bSeeFuther){
bSeeFuther=false;
if(m_field[x][y+i]==m_field[x][y]){
iS++;
bSeeFuther=true;
}
i++;
}

// вверх
bSeeFuther=true; i=1;
while(y-i>=0 && bSeeFuther){
bSeeFuther=false;
if(m_field[x][y-i]==m_field[x][y]){
iN++;
bSeeFuther=true;
}
i++;
}

// диагональ вправо-вниз
bSeeFuther=true; i=1;
while(x+i<iNumOfRows && y+i<iNumOfRows && bSeeFuther){
bSeeFuther=false;
if(m_field[x+i][y+i]==m_field[x][y]){
iSO++;
bSeeFuther=true;
}
i++;
}

// диагональ влево-вверх
bSeeFuther=true; i=1;
while(x-i>=0 && y-i>=0 && bSeeFuther){
bSeeFuther=false;
if(m_field[x-i][y-i]==m_field[x][y]){
iNW++;
bSeeFuther=true;
}
i++;
}

// диагональ вправо-вверх
bSeeFuther=true; i=1;
while(x+i<iNumOfRows && y-i>=0 && bSeeFuther){
bSeeFuther=false;
if(m_field[x+i][y-i]==m_field[x][y]){
iNO++;
bSeeFuther=true;
}
i++;
}

// диагональ влево-вниз
bSeeFuther=true; i=1;
while(x-i>=0 && y+i<iNumOfRows && bSeeFuther){
bSeeFuther=false;
if(m_field[x-i][y+i]==m_field[x][y]){
iSW++;
bSeeFuther=true;
}
i++;
}

// Проверка на линию из 5 или более
int iWasNumOfBalls = m_iNumOfBalls;

if(iS + iN + 1 >= 5) { // по вертикали
Delete5InLine(x, y - iN, x, y + iS);
bRes=true;
}

if(iO + iW + 1 >= 5) { // по горизонтали
Delete5InLine(x - iW, y, x + iO, y);
bRes=true;
}

// диагональ слева сверху - справа снизу
if(iNW + iSO + 1 >= 5){
Delete5InLine(x - iNW, y - iNW, x + iSO, y + iSO);
bRes=true;
}

// диагональ справа сверху - слева снизу
if(iSW + iNO + 1 >= 5){
Delete5InLine(x + iNO, y - iNO, x - iSW, y + iSW);
bRes=true;
}

if(bAddPoints){
m_iNumOfPoints += CalcPoints(iWasNumOfBalls - m_iNumOfBalls);
}

return bRes; // нет линии из 5
}
