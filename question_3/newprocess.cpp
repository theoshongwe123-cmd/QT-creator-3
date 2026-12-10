// M'theo Shongwe
// Student Number: 64329488
#include "newprocess.h"
#include <QApplication>
#include <QDir>
#include <QDebug>

// default constructor initializes QProcess
// variable and connects the signals and slots
NewProcess::NewProcess(QObject *parent)
    : QObject{parent}
{
    get_student = new QProcess(this);
    connect(get_student,&QProcess::readyReadStandardOutput,this,&NewProcess::handleOutput);
    connect(get_student, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished),this,&NewProcess::done);
}

//calls the start function in
//to start a program on a new
//process
void NewProcess::start()
{
    QDir dir(QApplication::applicationDirPath());
    dir.cdUp();
    dir.cdUp();
    dir.cdUp();

    if(get_student->state() == QProcess::NotRunning)
        get_student->start("GetStudent.exe");
}

//recieves data from the new process
//and converts it to a QStringList and
//emits the list
void NewProcess::handleOutput()
{
    QByteArray data = get_student->readAllStandardOutput();
    QStringList details = QString(data).split("\r\n",Qt::SkipEmptyParts);
    emit output(details);
}

//deletes the process when
//the program is done using it
void NewProcess::done()
{
     qDebug() << get_student->state();
}
