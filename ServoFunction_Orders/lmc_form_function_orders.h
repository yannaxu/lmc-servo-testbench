#ifndef LMC_FORM_FUNCTION_ORDERS_H
#define LMC_FORM_FUNCTION_ORDERS_H

#include "lmc_form_function.h"
class LMC_Servo_Unit;
#include <QtWidgets>

class LMC_Form_Function_Orders : public LMC_Form_Function
{
    Q_OBJECT
public:
    LMC_Form_Function_Orders(LMC_Servo_Unit* paraServoUnit);
    QPushButton *btnHandShake;
    QPushButton *btnGoodBye;
    QPushButton *btnLinkTest;

    QPushButton *btnServoOn;
    QPushButton *btnServoOff;

    QPushButton *btnServoEnable;
    QPushButton *btnServoDisable;

    QPushButton *btnServoReset;
    QPushButton *btnServoInit;

    QPushButton *btnReadAlarm;

private slots:
    void onBtnHandShake();
    void onBtnGoodBye();
    void onBtnLinkTest();

    void onBtnServoOn();
    void onBtnServoOff();

    void onBtnServoEnable();
    void onBtnServoDisable();

    void onBtnServoReset();
    void onBtnServoInit();

    void onBtnReadAlarm();
};

#endif // LMC_FORM_FUNCTION_ORDERS_H
