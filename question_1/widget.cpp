// M'theo Shongwe
// Student Number: 64329488
#include "widget.h"
#include "inputvalidator.h"
#include "writer.h"

//default constructor initializes vaiables
Widget::Widget(QWidget *parent)
    : QWidget(parent)
{
    InputValidator* validator = new InputValidator(this);

    main_layout = new QFormLayout(this);
    enter_btn = new QPushButton();
    enter_btn->setText("Enter");
    student_no = new QLineEdit();
    student_no->setPlaceholderText("e.g 1234");
    mod_code = new QLineEdit();
    mod_code->setPlaceholderText("e.g COS3711");
    mod_mark = new QLineEdit();
    mod_mark->setPlaceholderText("e.g 50");

    student_no->setValidator(validator->studentNumVal());
    mod_code->setValidator(validator->modCodeVal());
    mod_mark->setValidator(validator->markVal());

    setMainLayout();
    connect(enter_btn,&QPushButton::clicked,this,Widget::EnterBtn);
}

//sets up the main layout
void Widget::setMainLayout()
{
    main_layout->addRow("Student Number: ",student_no);
    main_layout->addRow("Module Code: ",mod_code);
    main_layout->addRow("Mark: ",mod_mark);
    main_layout->addWidget(enter_btn);
}

//implements enter button functionality
void Widget::EnterBtn()
{
    Writer w;
    QStringList l;
    l.append(student_no->text());
    l.append(mod_code->text());
    l.append(mod_mark->text());
    mod_code->clear();
    mod_mark->clear();
    w.writeToConsol(l);
}

