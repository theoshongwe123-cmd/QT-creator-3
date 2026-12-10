// M'theo Shongwe
// Student Number: 64329488
#ifndef STUDENTLIST_H
#define STUDENTLIST_H

#include <QObject>
#include "student.h"
#include <QList>

class StudentList : public QObject
{
    Q_OBJECT
public:
    static StudentList* getInstance();
    void addStudent(Student* new_student);
    QList<Student*> getList() const;
    int retrieveStudent(QString number) const;
    int getSize() const;
private:
    explicit StudentList(QObject *parent = nullptr);
    static StudentList* instance;
    QList<Student*> list;
};

#endif // STUDENTLIST_H
