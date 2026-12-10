// M'theo Shongwe
// Student Number: 64329488
#include "studentlist.h"

//Single instance of the list initialized to null
StudentList *StudentList::instance=NULL;

//default constructor
StudentList::StudentList(QObject *parent)
    : QObject{parent}
{}

//returns new instance if its null
//or returns the existing instance
StudentList *StudentList::getInstance()
{
    if(instance == NULL){
        instance = new StudentList();
    }
    return instance;
}

//Adds a new student if they do not exist
//or updates the student details if they exist
void StudentList::addStudent(Student *new_student)
{
    for(Student* s: list){
        if(s->getStdNumber() == new_student->getStdNumber()){
            QMap<QString,QString> temp = new_student->getModules();
            auto it = temp.begin();
            s->addModule(it.key(),it.value());
            return;
        }
    }
    list.append(new_student);
}

//return a list of student objects
QList<Student *> StudentList::getList() const
{
    return list;
}

//returns the index of student if they exist
int StudentList::retrieveStudent(QString number) const
{
    int index=0;
    for(Student* s: list){
        if(s->getStdNumber() == number){
            return index;
        }
        index++;
    }
    return -1;
}

//returns the size of the student list
int StudentList::getSize() const
{
    return list.size();
}


