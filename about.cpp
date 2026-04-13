#include "about.h"
#include "ui_about.h"

about::about(QWidget *parent) :
QDialog(parent),
ui(new Ui::about)
{
ui->setupUi(this);
setFixedSize(width(), height());
this->setWindowTitle("About the game");
}

about::~about()
{
delete ui;
}

void about::closeEvent(QCloseEvent *event)
{
emit wMain();
event->accept();
}
