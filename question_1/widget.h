// M'theo Shongwe
// Student Number: 64329488
#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include <QFormLayout>
#include <QPushButton>
#include <QLineEdit>

class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);

public slots:
    void setMainLayout();
    void EnterBtn();

private:
    QFormLayout* main_layout;
    QPushButton* enter_btn;
    QLineEdit* student_no;
    QLineEdit* mod_code;
    QLineEdit* mod_mark;
};
#endif // WIDGET_H
