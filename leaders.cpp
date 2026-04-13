#include "leaders.h"
#include "ui_leaders.h"
#include "stdio.h"
#include "stdlib.h"

Leaders::Leaders(QWidget *parent) :
QDialog(parent),
ui(new Ui::Leaders)
{
ui->setupUi(this);
setFixedSize(width(), height());
this->setWindowTitle("Leaders");
}

void Leaders::WriteLabels()
{
FILE *f;
char name[100], str[100], sc[10];
f = fopen("../LINES/leaders.txt", "r");
for(int i=1; i<=10; i++)
{
if(!feof(f))
fscanf(f, "%s %s", name, sc);
else
{
name[0]='-';
name[1]='\0';
sc[0]='0';
sc[1]='\0';
}
if(i<10)
{
str[0]='0'+i;
str[1]=' ';
}
else
{
str[0]='1';
str[1]='0';
}
strcpy(str+2, ". Name: ");
strcpy(str+13, name);
strcpy(str+13+strlen(name), " . Score: ");
strcpy(str+13+strlen(name)+15, sc);

switch (i) {
case 1:
ui->label_2->setText(str);
break;
case 2:
ui->label_3->setText(str);
break;
case 3:
ui->label_4->setText(str);
break;
case 4:
ui->label_5->setText(str);
break;
case 5:
ui->label_6->setText(str);
break;
case 6:
ui->label_7->setText(str);
break;
case 7:
ui->label_8->setText(str);
break;
case 8:
ui->label_9->setText(str);
break;
case 9:
ui->label_10->setText(str);
break;
case 10:
ui->label_11->setText(str);
break;
}
}
fclose(f);
}

Leaders::~Leaders()
{
delete ui;
}

void Leaders::closeEvent(QCloseEvent *event)
{
emit wMain();
event->accept();
}
