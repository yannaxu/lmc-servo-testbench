#ifndef LMC_FORM_FUNCTION_DEVCHECK_H
#define LMC_FORM_FUNCTION_DEVCHECK_H

#include <QObject>
#include <QWidget>

#include <QtWidgets>

#include "lmc_form_function.h"

class LMC_Servo_Unit;

typedef struct _DevCheck_Element
{
    ushort ucClass;
    ushort usNumber;
    long    plValue[2];
    float   pfValue[2];
    unsigned char ucDevComment[8];
    QString strComment;
}DevCheck_Element;

enum DevCheck_Class {
    DecCheck_DI = 0,
    DecCheck_D0,
    DecCheck_AI,
    DecCheck_Class_Count
};
/*
QStringList listDevCheck_Class_Comment=
{
    "DI","DO","AI",
};
*/
class LMC_Form_Function_DevCheck : public LMC_Form_Function
{
    Q_OBJECT
public:
    LMC_Form_Function_DevCheck(LMC_Servo_Unit *paraServoUnit);
private:
    QTableWidget *tableData;

    QLineEdit *txtFileName;
    QPushButton *btnLoad;

    QPushButton *btnRead;
    QPushButton *btnWrite;
    QPushButton *btnClearLog;

    QList<DevCheck_Element> listData;
    unsigned char ucFile_IsLoaded;
    QString strLastDataFileName;
private slots:
    void onBtnLoad();
    void onBtnClearLog();
    void onBtnRead();
    void onBtnWrite();
};

#endif // LMC_FORM_FUNCTION_DEVCHECK_H
