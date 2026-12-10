// M'theo Shongwe
// Student Number: 64329488
#ifndef WRITER_H
#define WRITER_H

#include <QObject>
#include <QStringList>

class Writer : public QObject
{
    Q_OBJECT
public:
    explicit Writer(QObject *parent = nullptr);
    void writeToConsol(QStringList student_Details);
};

#endif // WRITER_H
