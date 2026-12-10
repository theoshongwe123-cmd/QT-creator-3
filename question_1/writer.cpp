// M'theo Shongwe
// Student Number: 64329488
#include "writer.h"
#include "inputvalidator.h"
#include <iostream>
#include <QTextStream>

Writer::Writer(QObject *parent)
    : QObject{parent}
{}

/*
Recieves a list student details
and prints them the consol
*/
void Writer::writeToConsol(QStringList student_Details)
{
    if(student_Details.size() < 3)
        return;
    InputValidator validator;
    QTextStream out(stdout);

    if(validator.studentNumVal()->regularExpression().match(student_Details[0]).hasMatch()){
        out << "Student Number: " << student_Details[0] << Qt::endl;
    }else{
        out << "Error input invalid" << Qt::endl;
    }

    if(validator.modCodeVal()->regularExpression().match(student_Details[1]).hasMatch()){
        out << "Module Code: " << student_Details[1] << Qt::endl;
    }else{
        out << "Error input invalid" << Qt::endl;
    }

    if(validator.markVal()->regularExpression().match(student_Details[2]).hasMatch()){
        out << "Student Mark: " << student_Details[2] << Qt::endl;
    }else{
        out << "Error input invalid" << Qt::endl;
    }
    out << "" << Qt::endl;
}
