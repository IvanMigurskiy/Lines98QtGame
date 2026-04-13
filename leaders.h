#ifndef LEADERS_H
#define LEADERS_H
#include <QDialog>
#include <QCloseEvent>
#include <QLabel>
#include <QFrame>
#include "stdio.h"
#include "stdlib.h"

namespace Ui {
class Leaders;
}

class Leaders : public QDialog
{
Q_OBJECT
public:
explicit Leaders(QWidget *parent = nullptr);
~Leaders();

void WriteLabels();

signals:
void wMain();

private:
Ui::Leaders *ui;
void closeEvent(QCloseEvent *event);
};

#endif // LEADERS_H
