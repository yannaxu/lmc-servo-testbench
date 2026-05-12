#ifndef LMC_FORM_FUNCTION_ERRORS_H
#define LMC_FORM_FUNCTION_ERRORS_H

#include <QMainWindow>
#include <QObject>
#include <QWidget>
#include <QtWidgets>

#include "lmc_form_function.h"

class LMC_Servo_Unit;

class LMC_Form_Function_Errors : public LMC_Form_Function
{
    Q_OBJECT
public:
    LMC_Form_Function_Errors(LMC_Servo_Unit *paraServoUnit);
};

#endif // LMC_FORM_FUNCTION_ERRORS_H
