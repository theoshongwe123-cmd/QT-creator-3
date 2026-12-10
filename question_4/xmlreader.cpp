// M'theo Shongwe
// Student Number: 64329488
#include "xmlreader.h"
#include <QFile>
#include <QApplication>
#include <QDir>
#include <QDebug>

XMLReader::XMLReader(QObject *parent)
    : QObject{parent}
{}

//reads from an xml file and stores
//data into student list
void XMLReader::readFromFile()
{
    QDir dir(QApplication::applicationDirPath());
    dir.cdUp();
    dir.cdUp();
    QDomDocument doc;
    QFile file(dir.absolutePath() + "/studentList.xml");
    if(!file.open(QIODevice::ReadOnly | QIODevice::Text)){
        return;
    }
    if(!doc.setContent(&file)){
        file.close();
        return;
    }
    file.close();
    QDomElement root = doc.documentElement();

    if(root.tagName() == "StudentList"){
        QDomElement st_el = root.firstChildElement("student");
        while(!st_el.isNull()){
            Student* student = new Student(this);
            student->setNumber(st_el.firstChildElement("number").text());

            QDomElement mods_el = st_el.firstChildElement("modules");
            QDomElement mod_el = mods_el.firstChildElement("module");

            while (!mod_el.isNull()) {
                QString code = mod_el.firstChildElement("code").text();
                QString mark = mod_el.firstChildElement("mark").text();
                student->addModule(code,mark);
                mod_el = mod_el.nextSiblingElement("module");
            }

            st_list->addStudent(student);
            st_el = st_el.nextSiblingElement("student");
        }
    }

}
