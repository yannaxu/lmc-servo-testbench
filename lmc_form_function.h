#ifndef LMC_FORM_FUNCTION_H
#define LMC_FORM_FUNCTION_H

class LMC_Servo_Unit;
class QString;
class LMC_ProjectTree_Item;

#include "Form_Flexible/lmc_form_flexible.h"

enum FUNCTION_TYPE{
    FUNCTION_ORDERS,
    FUNCTION_PARAMETER,
    FUNCTION_PROFILE,
    FUNCTION_MONITOR_ONLINE,
    FUNCTION_MONITOR_OFFLINE,
    FUNCTION_ERRORS,
    FUNCTION_DEVCHECK,
    FUNCTION_UNKNOWN
};

class LMC_Form_Function : public LMC_Form_Flexible
{
    Q_OBJECT
public:
    explicit LMC_Form_Function(LMC_Servo_Unit* paraServoUnit,enum FUNCTION_TYPE paraFunctionType);
    ~LMC_Form_Function();
public:
    LMC_Servo_Unit* pServoUnit;
    static QString getFunctionName(enum FUNCTION_TYPE paraFunctionType);
    enum FUNCTION_TYPE getFunctionType(){return functionType;}
protected:
    enum FUNCTION_TYPE functionType;
    void printConsole(QString strLog);protected:
signals:

public slots:
};

#endif // LMC_FORM_FUNCTION_H
