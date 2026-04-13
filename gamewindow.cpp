#include "gamewindow.h"
#include "ui_gamewindow.h"

GameWindow::GameWindow(QWidget *parent) :
QMainWindow(parent),
ui(new Ui::GameWindow)
{
ui->setupUi(this);
setFixedSize(iNumOfRows*24, iNumOfRows*24+50);
timer = new QTimer();
connect(timer, SIGNAL(timeout()), this, SLOT(OnTimer()));
onng();
}

void GameWindow::onng()
{
g.OnNewGame();
}

void GameWindow::mousePressEvent(QMouseEvent* mousePressEventArgs)
{
if (mousePressEventArgs->button() != Qt::LeftButton)
{
return;
}
int x = mousePressEventArgs->position().y() - 24;
int y = mousePressEventArgs->position().x();

if (x % 24 == 0 || y % 24 == 0)
{
return;
}

y /= 24;
x /= 24;
static bool bMove; //щёлкаем ли во второй раз

if (g.m_field[x][y] != 0) { // щёлкаем на шарике
bMove = true;
g.x0 = x; // запоминаем выбранный шарик
g.y0 = y;
timer->start(500);
} else { // не на шарике
if (bMove) { // если шарик выбран
if (g.IsPath(g.x0, g.y0, x, y)) {
timer->stop();
g.MoveBall(g.x0, g.y0, x, y);
g.m_iBallSize = 1;
bMove = false;

// Проверка линий из 5 и более
g.Is5InLine(x, y, true);

// Добавление новых шаров, если линий не было
if (g.m_iNumOfRows * g.m_iNumOfRows - g.m_iNumOfBalls >= 3) {
g.Throw3Balls(3);
} else {
g.Throw3Balls(g.m_iNumOfRows * g.m_iNumOfRows - g.m_iNumOfBalls);
}

// Проверка заполненности поля
if (g.m_iNumOfRows * g.m_iNumOfRows == g.m_iNumOfBalls) {
QMessageBox msgBox;
msgBox.setWindowTitle("Game over.");
msgBox.setText(QString("Game over. You have scored %1 points ").arg(g.m_iNumOfPoints));
msgBox.exec();
EndGame();
}
} else {
QMessageBox::warning(this, "Warning", "WAY NOT EXIST");
}
}
repaint();
}

void GameWindow::EndGame()
{
int place;
if ((place = CalcTop(g.m_iNumOfPoints)) > 0) {
bool ok;
QString text = QInputDialog::getText(this, tr("Input"), tr("Enter your name:"), QLineEdit::Normal, "", &ok);
if (ok && !text.isEmpty()) {
std::string str = text.toStdString();
remove_if(str.begin(), str.end(), isspace);
const char* name = str.c_str();
WriteTop(place, g.m_iNumOfPoints, name);
}
}
this->close();
emit wMain();
}

int GameWindow::CalcTop(int p)
{
FILE *f;
f= fopen("../LINES/leaders.txt", "r");
int i, points;
char name[30];
for(i=1;i<=10 && !feof(f); i++)
{
fscanf(f, "%s %d\n", name, &points);
if(p > points) {
fclose(f);
return i;
}
}
fclose(f);
return 0;
}

void GameWindow::WriteTop(int place, int points, const char *n)
{
FILE *f;
f = fopen("../LINES/leaders.txt", "r");
char a[10][30], sc[10][10];
for(int i=0;i<10;i++)
{
a[i][0] = '-';
a[i][1] = '\0';
sc[i][0] = '0';
sc[i][1] = '\0';
}
int i=1;
while(i<=10 && !feof(f))
{
fscanf(f,"%s", a[i-1]);
fscanf(f, "%s\n", sc[i-1]);
i++;
}
fclose(f);
f = fopen("../LINES/leaders.txt", "w");
i=1;
int k=10;
while(i<=k)
{
if(i==place)
{
fprintf(f, "%s %d\n", n, points);
k=9;
} else {
fprintf(f, "%s %s\n", a[i-1], sc[i-1]);
}
i++;
}
fclose(f);
}

void GameWindow::OnTimer()
{
if (g.m_iBallSize == 0) {
g.m_iBallSize = 1;
} else {
g.m_iBallSize = 0;
}
repaint();
}

void GameWindow::paintEvent(QPaintEvent* paintEventArgs)
{
Q_UNUSED(paintEventArgs);
QPainter painter;
painter.begin(this);
g.paint(painter);
painter.end();
char a1[10];
itoa(g.m_iNumOfPoints, a1, 10);
statusBar()->showMessage(QString("Score: ") + QString(a1));
}

GameWindow::~GameWindow()
{
delete timer;
delete ui;
}

void GameWindow::on_actionMenu_triggered()
{
this->close();
emit wMain();
}

void GameWindow::on_actionSave_triggered()
{
FILE *fs;
fs = fopen("../LINES/save.txt", "w");
fprintf(fs, "%d %d %d %d\n", g.m_iNumOfPoints, g.m_iNumOfBalls, g.m_iNumOfRows, g.m_iNumOfColors);
for(int j=0;j<g.m_iNumOfRows;j++) {
for(int i=0;i<g.m_iNumOfRows;i++){
fprintf(fs, "%d ", g.m_field[i][j]);
}
fprintf(fs, "\n");
}
fclose(fs);
}

void GameWindow::on_actionEnd_game_triggered()
{
EndGame();
}
