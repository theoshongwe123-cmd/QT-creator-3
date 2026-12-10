// M'theo Shongwe
// Student Number: 64329488
#ifndef NEWPROCESS_H
#define NEWPROCESS_H

#include <QObject>
#include <QProcess>
#include <QStringList>

class NewProcess : public QObject
{
    Q_OBJECT
public:
    explicit NewProcess(QObject *parent = nullptr);

signals:
    QStringList output(QStringList student_data);

public slots:
    void start();

private slots:
    void handleOutput();
    void done();

private:
    QProcess* get_student;
};

#endif // NEWPROCESS_H
