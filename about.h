#ifndef ABOUT_H
#define ABOUT_H
#include <QDialog>
#include <QCloseEvent>

namespace Ui {
class about;
}

class about : public QDialog
{
Q_OBJECT
public:
explicit about(QWidget *parent = nullptr);
~about();

signals:
void wMain();

private:
Ui::about *ui;
void closeEvent(QCloseEvent *event);
};

#endif // ABOUT_H
