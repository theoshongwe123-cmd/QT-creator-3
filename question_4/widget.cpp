// M'theo Shongwe
// Student Number: 64329488
#include "widget.h"
#include "xmlreader.h"
#include "xmlwritter.h"
#include <QHeaderView>

// default constructor initializes the variables
// and connects the signals and slots and set ups
// main layout
Widget::Widget(QWidget *parent)
    : QWidget(parent)
{
    main_layout = new QVBoxLayout(this);
    search_box = new QHBoxLayout();
    bottom_btn = new QHBoxLayout();

    display_number = new QLabel("Student number");
    graduate_status = new QLabel("Graduated: ");
    average_mark = new QLabel("Average: ");
    student_exists = new QLabel("Student does not exist");
    student_exists->hide();

    addbtn = new QPushButton("Add Student");
    find_btn = new QPushButton("Find");

    search_bar = new QLineEdit();

    display_table = new QTableWidget();
    get_stdnt = new NewProcess(this);

    XMLReader* reader = new XMLReader(this);
    reader->readFromFile();

    connect(addbtn,&QPushButton::clicked,get_stdnt,&NewProcess::start);
    connect(get_stdnt,&NewProcess::output,this,&Widget::getData);
    connect(find_btn,&QPushButton::clicked,this,&Widget::findBtn);

    setUpMainLayout();
}

//sets up the main layout
void Widget::setUpMainLayout()
{

    setUpSearch();
    setUpTable();
    setUpBottom();
    main_layout->addLayout(search_box);
    main_layout->addWidget(display_table);
    main_layout->addLayout(bottom_btn);
    displayData();
}

//sets up the table to display
//students details
void Widget::setUpTable()
{
    QStringList headings;
    headings.append("Module Code");
    headings.append("Mark");
    display_table->setColumnCount(2);
    display_table->setHorizontalHeaderLabels(headings);
    display_table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
}

//sets up search zone using
//horizontal layout
void Widget::setUpSearch()
{
    display_number->setFixedWidth(100);
    find_btn->setFixedWidth(100);
    search_bar->setFixedWidth(200);
    search_box->addWidget(display_number);
    search_box->addWidget(search_bar);
    search_box->addWidget(find_btn);
}

//sets up bottom area using
//horizontal layout
void Widget::setUpBottom()
{
    addbtn->setFixedWidth(100);
    bottom_btn->addWidget(addbtn);
    bottom_btn->addWidget(graduate_status);
    bottom_btn->addWidget(student_exists);
    bottom_btn->addWidget(average_mark);
}

//Display the data of the student
//that is first in the list
void Widget::displayData()
{
    if(st_list->getSize() < 0)
        return;

    if(display_table->rowCount() > 0){
        display_table->clearContents();
        display_table->setRowCount(0);
    }

    Student* temp = st_list->getList().at(0);

    int curr_row = 0;

    display_number->setText(temp->getStdNumber());
    display_number->setStyleSheet("background-color: red; border: 2px solid black");

    for(auto [key,value]: temp->getModules().asKeyValueRange()){
        display_table->insertRow(curr_row);
        QTableWidgetItem* mod_code = new QTableWidgetItem(key);
        QTableWidgetItem* mark = new QTableWidgetItem(value);
        display_table->setItem(curr_row,0,mod_code);
        display_table->setItem(curr_row,1,mark);
        curr_row++;
    }

    if(temp->graduate()){
        graduate_status->setText("Graduate: Yes");
    }else{
        graduate_status->setText("Graduate: No");
    }

    average_mark->setText("Average: " + QString::number(temp->average()));
}

//creates a new student object
//using details in string list
//and adds it to the student list
//instance
void Widget::newStudent()
{
    if(info.empty())
        return;
    if(info.size()<3)
        return;

    for(int i = 0; i < info.size();i++){
        if(info[i] == "invalid")
            return;
    }

    Student* new_student = new Student(this);
    new_student->setNumber(info[0]);
    new_student->addModule(info[1],info[2]);
    info.clear();
    st_list->addStudent(new_student);
    displayData();
    XMLWritter writer;
    writer.writeToFile();
}

//slot recieves a string list
//splits the strings stored in the list
//and stores those new strings in a new list
void Widget::getData(const QStringList data)
{
    QString line;
    QStringList temp;
    if(data.size()==1){
        line = data[0];
        temp = line.split(" ");
        info.append(temp[2]);
    }else if(data.size()==2){
        line = data[0];
        temp = line.split(" ");
        info.append(temp[2]);

        line = data[1];
        temp = line.split(" ");
        info.append(temp[2]);
    }else{
        line = data[0];
        temp = line.split(" ");
        info.append(temp[2]);

        line = data[1];
        temp = line.split(" ");
        info.append(temp[2]);

        line = data[2];
        temp = line.split(" ");
        info.append(temp[2]);
    }

    newStudent();
}

//displays the data of the
//student number in the
//search box
void Widget::findBtn()
{
    QString text = search_bar->text();
    search_bar->clear();
    int i = st_list->retrieveStudent(text);

    if(display_table->rowCount() > 0){
        display_table->clearContents();
        display_table->setRowCount(0);
    }

    if(i == -1){
        student_exists->show();
        graduate_status->hide();
        average_mark->hide();
        display_number->setText(text);
        return;
    }
    student_exists->hide();
    graduate_status->show();
    average_mark->show();

    Student* temp = st_list->getList().at(i);

    int curr_row = 0;

    display_number->setText(temp->getStdNumber());
    display_number->setStyleSheet("background-color: red; border: 2px solid black");

    for(auto [key,value]: temp->getModules().asKeyValueRange()){
        display_table->insertRow(curr_row);
        QTableWidgetItem* mod_code = new QTableWidgetItem(key);
        QTableWidgetItem* mark = new QTableWidgetItem(value);
        display_table->setItem(curr_row,0,mod_code);
        display_table->setItem(curr_row,1,mark);
        curr_row++;
    }

    if(temp->graduate()){
        graduate_status->setText("Graduate: Yes");
    }else{
        graduate_status->setText("Graduate: No");
    }

    average_mark->setText("Average: " + QString::number(temp->average()));
}

