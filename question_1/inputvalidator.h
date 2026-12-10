// M'theo Shongwe
// Student Number: 64329488
#ifndef INPUTVALIDATOR_H
#define INPUTVALIDATOR_H

#include <QObject>
#include <QRegularExpressionValidator>

class InputValidator : public QObject
{
    Q_OBJECT
public:
    explicit InputValidator(QObject *parent = nullptr);
    QRegularExpressionValidator* studentNumVal();
    QRegularExpressionValidator* modCodeVal();
    QRegularExpressionValidator* markVal();

private:
    QRegularExpressionValidator* student_val;
    QRegularExpressionValidator* mod_code_val;
    QRegularExpressionValidator* mark_val;
};

#endif // INPUTVALIDATOR_H
