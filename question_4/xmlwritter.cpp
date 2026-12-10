// M'theo Shongwe
// Student Number: 64329488
#include "xmlwritter.h"
#include <QFile>
#include <QApplication>
#include <QDir>

XMLWritter::XMLWritter(QObject *parent)
    : QObject{parent}
{}

//takes data from student list and
//writes it to xml file
void XMLWritter::writeToFile()
{
    QDir dir(QApplication::applicationDirPath());
    dir.cdUp();
    dir.cdUp();
    QFile file(dir.absolutePath() + "/studentList.xml");

    QDomDocument doc;
    QDomElement root = doc.createElement("StudentList");
    doc.appendChild(root);

    for(int i = 0; i < st_list->getSize(); i++){
        QDomElement st_node = doc.createElement("student");
        Student* student = st_list->getList().at(i);
        QDomElement num_node = doc.createElement("number");
        num_node.appendChild(doc.createTextNode(student->getStdNumber()));


        QDomElement modules_node = doc.createElement("modules");
        QMap<QString,QString> temp = student->getModules();
        for(auto [key,val]: temp.asKeyValueRange()){
            QDomElement module_node = doc.createElement("module");
            QDomElement code_node = doc.createElement("code");
            QDomElement mark_node = doc.createElement("mark");

            code_node.appendChild(doc.createTextNode(key));
            mark_node.appendChild(doc.createTextNode(val));

            module_node.appendChild(code_node);
            module_node.appendChild(mark_node);
            modules_node.appendChild(module_node);
        }



        st_node.appendChild(num_node);
        st_node.appendChild(modules_node);

        root.appendChild(st_node);
    }

    if(!file.open(QIODevice::WriteOnly | QIODevice::Text)){
        return;
    }

    QTextStream out(&file);
    out << doc.toString();

    file.flush();
    file.close();
}
