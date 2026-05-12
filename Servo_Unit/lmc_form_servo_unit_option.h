#ifndef LMC_FORM_SERVO_UNIT_OPTION_H
#define LMC_FORM_SERVO_UNIT_OPTION_H

#include <QtWidgets>
class LMC_Servo_Unit;


class LMC_Form_Servo_Unit_Option : public QDialog
{
    Q_OBJECT
public:
    LMC_Form_Servo_Unit_Option(LMC_Servo_Unit *paraServo_Unit);
    LMC_Servo_Unit *pServo_Unit;
    QLineEdit *editName;
    QLineEdit *editServoID;
    QLineEdit *editType_Major;
    QLineEdit *editType_Minor;
private:
    QPushButton *btnOK;
    QPushButton *btnCancel;
private slots:
    void onBtnOK();
    void onBtnCancel();
};

#endif // LMC_FORM_SERVO_UNIT_OPTION_H
