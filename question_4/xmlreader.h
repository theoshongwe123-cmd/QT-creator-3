// M'theo Shongwe
// Student Number: 64329488
#ifndef XMLREADER_H
#define XMLREADER_H

#include <QObject>
#include <QtXml>
#include "studentlist.h"

class XMLReader : public QObject
{
    Q_OBJECT
public:
    explicit XMLReader(QObject *parent = nullptr);

    void readFromFile();

private:
    StudentList* st_list = StudentList::getInstance();
};

#endif // XMLREADER_H
