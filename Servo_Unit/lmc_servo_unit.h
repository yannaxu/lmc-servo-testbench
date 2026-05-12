#ifndef LMC_SERVO_UNIT_H
#define LMC_SERVO_UNIT_H
#include <QObject>
#include <QList>
#include "lmc_form_function.h"
#include "lmc_servo_testbench_defines.h"
#include "ServoFunction_Monitor/lmc_form_monitor_viewer.h"

class LMC_Form_Function;
class LMC_Project_Base;
class LMC_ProjectTree_Item;
class QMenu;
class QAction;
class QMutex;

#define SERVO_STATE_GOODBYED        0x00
#define SERVO_STATE_HANDSHAKED      0x01

#define SERVO_STATE_DISABLED       0x00
#define SERVO_STATE_ENABLED        0x01

#define SERVO_STATE_OFF       0x00
#define SERVO_STATE_ON        0x01

#define SERVO_STATE_UNMUTE  00
#define SERVO_STATE_MUTE    01

#include "Comm_Packet_Related/lmc_sync_packet_exchange.h"

class LMC_Servo_Unit : public QObject
{
    Q_OBJECT
public:
    LMC_Servo_Unit(LMC_Project_Base *paraProject,uchar paraServoID);
    ~LMC_Servo_Unit();
    void closeServoUnit();
    void setName(QString paraName);
    QString strName;
    QString strVersion_Major;
    QString strVersion_Minir;

    void printConsole(QString strLog);
    uchar getServoID(){return ucServoID;}
    uchar setServoID(uchar paraServoID);
    LMC_Project_Base* pProject;
    LMC_ProjectTree_Item *treeItem;
    uchar parameterOperation(uchar paraPID,uchar ucParaType,ushort usParaNo,uchar ucParaVarType,ushort usParaVarNo, uchar* pucServoResponse,uchar* pucBufferExchange);

    uchar profileOperation(uchar paraPID, uchar ucProfileType, uchar ucValueType, void *pValue, uchar *pucResult);

    uchar monitorOperation(uchar paraPID, uchar *pucResult);
    uchar monitorOperation_Configure(const MONITOR_SETTING& monitorSetting,uchar *pucErrorCode,uchar *pucResult);
    uchar monitorOperation_Received(uchar paraPID,const QByteArray& content);

    LMC_SYNC_Packet_Exchange syncPkt_RollBack;
    uchar task_RollBack(uchar paraPktID, QByteArray& paraRetData,int nTaskTimeout = 3000);
    uchar task_SendOnly(uchar paraPktID, QByteArray& paraRetData,int nTaskTimeout = 3000);

    QMenu *menuTree;

    uchar getLinkState(){return ucLinkState;}
    uchar setLinkState(uchar paraState);

    uchar getStateEnability(){return ucState_Enability;}
    uchar setStateEnability(uchar paraState);

    LMC_Form_Function* getFormFunction_ByType(enum FUNCTION_TYPE paraType);

private:
    QList<LMC_Form_Function*> listFormFunction;

    uchar ucLinkState;
    uchar ucState_Enability;

    QAction *actOption;
    QAction *actClose;

    uchar ucServoID;

signals:
    void msgClose_Ask();
private slots:
    void onActOption();
    void onActClose();

};

#endif // LMC_SERVO_UNIT_H
