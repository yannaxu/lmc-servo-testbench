#ifndef LMC_PROJECT_BASE_H
#define LMC_PROJECT_BASE_H

#include <QObject>
#include <QList>

#include "LMC_Servo_TestBench.h"
#include "lmc_servo_testbench_defines.h"
#include "Servo_Unit/lmc_servo_unit.h"

class LMC_ProjectTree_Item;
class QTreeWidgetItem;
class LMC_Console;
class LMC_Form_Project_Aux;

class QMenu;
class QAction;

class LMC_Project_Base : public QObject
{
    Q_OBJECT
public:
    LMC_Project_Base(LMC_Servo_TestBench *paraServo_TestBench);
    ~LMC_Project_Base();

    //Properties of Project(Options)
    QString strProjectName;
    bool  bProject_Use_RxTx_Mask;

    virtual void setName(QString paraName);
    void printConsole(QString strLog);

    LMC_ProjectTree_Item *treeItem;
    LMC_Servo_TestBench *pServo_TestBench;
    QMenu *menuTree;
    virtual uchar task_RollBack(LMC_Servo_Unit */*paraServoUnit*/, uchar /*paraPktID*/, QByteArray &/*paraRetData*/,int /*nTaskTimeout=1000*/ );
    virtual uchar task_SendOnly(LMC_Servo_Unit */*paraServoUnit*/, uchar /*paraPktID*/, QByteArray &/*paraRetData*/, int /*nTaskTimeout=1000*/);

    bool isAvailable_ServoID(const LMC_Servo_Unit* servoUnit,uchar ucServoID);
    uchar getAvailable_ServoID();

protected:
    LMC_Servo_Unit* getServoUnit(uchar paraServoID);
    void appendServoUnit();
private:
    QList<LMC_Servo_Unit*> listServoUnit;

    uchar ucBusOwner_Mode;
    LMC_Servo_Unit* servoUnit_BusOwner;

    LMC_Form_Project_Aux *formConsole;
    LMC_Console *pConsole;

    QAction *actOption;
    QAction *actAddServoUnit;
    QAction *actCommunication;
    QAction *actClose;


signals:
    void msgClose_Ask();
protected slots:
    void onActOption();
    void onActAddServoUnit();
    virtual void onActCommunication();
    void onActClose();
    void onMsg_Close_ServoUnit();
};

#endif // LMC_PROJECT_BASE_H
