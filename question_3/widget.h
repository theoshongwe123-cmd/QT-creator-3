// M'theo Shongwe
// Student Number: 64329488
#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QTableWidget>
#include "studentlist.h"
#include "newprocess.h"

class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    void setUpMainLayout();
    void setUpTable();
    void setUpSearch();
    void setUpBottom();
    void displayData();
    void newStudent();

public slots:
    void getData(const QStringList data);
    void findBtn();

private:
    QStringList info;
    QLineEdit* search_bar;

    QVBoxLayout* main_layout;
    QHBoxLayout* search_box;
    QHBoxLayout* bottom_btn;

    QLabel* display_number;
    QLabel* average_mark;
    QLabel* graduate_status;
    QLabel* student_exists;

    QPushButton* addbtn;
    QPushButton* find_btn;

    QTableWidget* display_table;
    NewProcess* get_stdnt;
    StudentList* st_list = StudentList::getInstance();
};
#endif // WIDGET_H
