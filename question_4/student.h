// M'theo Shongwe
// Student Number: 64329488
#ifndef STUDENT_H
#define STUDENT_H

#include <QObject>
#include <QMap>

class Student : public QObject
{
    Q_OBJECT
public:
    explicit Student(QObject *parent = nullptr);

    //setters
    void setNumber(QString stdnt_no);
    void addModule(QString m_code,QString mark);

    //getters
    QString getStdNumber() const;
    QMap<QString,QString> getModules() const;

    int average();
    bool graduate();

private:
    QString student_number;
    QMap<QString,QString> modules_marks;
};

#endif // STUDENT_H
