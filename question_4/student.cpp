// M'theo Shongwe
// Student Number: 64329488
#include "student.h"

// default constructor initializes
// variable
Student::Student(QObject *parent)
    : QObject{parent}
{
    student_number ="";
}

//Sets the student number
void Student::setNumber(QString stdnt_no)
{
    student_number = stdnt_no;
}

//Sets the modules and marks
void Student::addModule(QString m_code, QString mark)
{
    modules_marks.insert(m_code,mark);
}

//returns student number
QString Student::getStdNumber() const
{
    return student_number;
}

//returns the map container with modules and marks
QMap<QString, QString> Student::getModules() const
{
    return modules_marks;
}

//calculates the student average using
//the marks of all the modules
int Student::average()
{
    int averageM = 0;
    for(auto [key,value]: modules_marks.asKeyValueRange()){
        QString temp = value;
        if(temp != "invalid"){
            averageM += temp.toInt();
        }
    }
    averageM /= modules_marks.size();
    return averageM;
}

//determines whether a student
//has met the requirements to
//graduate
bool Student::graduate()
{
    bool passed = false;
    int st_yr = 0;
    int nd_yr = 0;
    int rd_yr = 0;
    for(auto [key,value]: modules_marks.asKeyValueRange()){
        QString k = key;
        QString c = value;
        if(c == "invalid")
            return passed;
        if(k[3] == "1"){
            if(c.toInt() >= 50)
                st_yr++;
        }else if(k[3] == "2"){
            if(c.toInt() >= 50)
                nd_yr++;
        }else{
            if(c.toInt() >= 50)
                rd_yr++;
        }
    }
    int total_passed = st_yr + nd_yr + rd_yr;
    if(total_passed < 5){
        return passed;
    }
    if(st_yr > 2){
        return passed;
    }
    if(rd_yr < 1){
        return passed;
    }

    passed = true;

    return passed;
}
