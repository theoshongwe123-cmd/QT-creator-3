// M'theo Shongwe
// Student Number: 64329488
#ifndef XMLWRITTER_H
#define XMLWRITTER_H

#include <QObject>
#include <QtXml>
#include "studentlist.h"

class XMLWritter : public QObject
{
    Q_OBJECT
public:
    explicit XMLWritter(QObject *parent = nullptr);

    void writeToFile();

private:
    StudentList* st_list = StudentList::getInstance();
};

#endif // XMLWRITTER_H
