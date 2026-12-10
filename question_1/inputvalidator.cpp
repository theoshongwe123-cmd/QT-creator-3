// M'theo Shongwe
// Student Number: 64329488
#include "inputvalidator.h"

/*
Default constructor initializes everything
*/
InputValidator::InputValidator(QObject *parent)
    : QObject{parent}
{
    QRegularExpression student_regex("^[0-9]{4}$");
    student_val = new QRegularExpressionValidator(student_regex,this);

    QRegularExpression mod_regex("^[A-Z]{3}[1-3][0-9]{2}([0-9]|[A-Z])$");
    mod_code_val = new QRegularExpressionValidator(mod_regex,this);

    QRegularExpression mark_regex("^(100|[0-9]{2})$");
    mark_val = new QRegularExpressionValidator(mark_regex,this);
}

//returns student number validator
QRegularExpressionValidator *InputValidator::studentNumVal()
{
    if(student_val == NULL)
        return NULL;
    return student_val;
}

//returns module code validator
QRegularExpressionValidator *InputValidator::modCodeVal()
{
    if(mod_code_val == NULL)
        return NULL;
    return mod_code_val;
}

//returns mark validator
QRegularExpressionValidator *InputValidator::markVal()
{
    if(mark_val == NULL)
        return NULL;
    return mark_val;
}
