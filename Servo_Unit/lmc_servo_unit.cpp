#include "lmc_servo_unit.h"
#include "Project_Base/lmc_project_base.h"
#include "Project_App_Manage/lmc_projecttree_item.h"
#include "ServoFunction_Orders/lmc_form_function_orders.h"
#include "ServoFunction_Param/lmc_form_function_param.h"
#include "ServoFunction_Profile/lmc_form_function_profile.h"
#include "ServoFunction_Monitor/lmc_form_function_monitor.h"
#include "ServoFunction_Errors/lmc_form_function_errors.h"
#include "ServoFunction_DevCheck/lmc_form_function_devcheck.h"


#include "lmc_form_servo_unit_option.h"
#include "lmc_servo_testbench_defines.h"
#include <QMenu>
#include <QAction>
#include <QMessageBox>

LMC_Servo_Unit::LMC_Servo_Unit(LMC_Project_Base *paraProject, uchar paraServoID)
{
    ucServoID = paraServoID;
    pProject = paraProject;
    treeItem = new LMC_ProjectTree_Item(ITEM_ServoUnit,(void*)this);
    treeItem->setFlags(treeItem->flags()|Qt::ItemIsUserCheckable);
    treeItem->setCheckState(0,Qt::Unchecked);
    pProject->treeItem->addChild(treeItem);

    listFormFunction.append(new LMC_Form_Function_Orders(this));
    listFormFunction.append(new LMC_Form_Function_Param(this));
    listFormFunction.append(new LMC_Form_Function_Profile(this));
    listFormFunction.append(new LMC_Form_Function_Monitor(this,MONITOR_MODE_ONLINE));
    listFormFunction.append(new LMC_Form_Function_Monitor(this,MONITOR_MODE_OFFLINE));
    listFormFunction.append(new LMC_Form_Function_Errors(this));
    listFormFunction.append(new LMC_Form_Function_DevCheck(this));

    menuTree = new QMenu();

    actOption = new QAction("Option");
    actClose = new QAction("Close");

    connect(actOption,SIGNAL(triggered()),this,SLOT(onActOption()));
    connect(actClose,SIGNAL(triggered()),this,SLOT(onActClose()));
    menuTree->addAction(actOption);
    menuTree->addSeparator();
    menuTree->addAction(actClose);

    setLinkState(SERVO_STATE_GOODBYED);

    strVersion_Major = QString("1");
    strVersion_Minir = QString("0.1");

    setName("ServoUnit");
    treeItem->treeWidget()->expandItem(treeItem);
}

LMC_Servo_Unit::~LMC_Servo_Unit()
{
    while(!listFormFunction.isEmpty()){
         delete listFormFunction.takeFirst();
    }
    pProject->treeItem->removeChild(treeItem);
    delete treeItem;
    delete menuTree;
    delete actOption;
    delete actClose;
}

void LMC_Servo_Unit::printConsole(QString strLog)
{
    pProject->printConsole(QString(tr("Servo Unit[%1]>> %2")).arg(strName).arg(strLog));
}

uchar LMC_Servo_Unit::setServoID(uchar paraServoID)
{
    if(pProject->isAvailable_ServoID(this,paraServoID)){
        printConsole(QString(tr("Servo ID Changed : %1 -> %2")).arg((int)ucServoID).arg((int)paraServoID));
        ucServoID = paraServoID;
        return 1;
    }
    else{
        printConsole(QString(tr("Servo ID can't be Changed : %1 is used!")).arg((int)paraServoID));
        return 0;
    }
}

uchar LMC_Servo_Unit::parameterOperation(uchar paraPID,uchar ucParaType,ushort usParaNo,uchar ucParaVarType,ushort usParaVarNo, uchar* pucServoResponse,uchar* pucBufferExchange)
{
    QByteArray baResult;
    baResult.append((char*)(&ucParaType),1);
    baResult.append((char*)(&usParaNo),2);
    baResult.append((char*)(&ucParaVarType),1);
    baResult.append((char*)(&usParaVarNo),2);
    baResult.append((char*)(pucServoResponse),1);
    baResult.append((char*)(pucBufferExchange),8);
    int nBaReturnLen = baResult.length();
    QByteArray baResultCheck;
    baResultCheck.append(baResult.mid(0,6));

    uchar ucTaskResult = task_RollBack(paraPID,baResult);
    if(ucTaskResult == LMC_COMM_ASK_SUCCESS){
        if(baResult.length() != nBaReturnLen){
            printConsole(QString(tr("Parameter Exchange Failed. Return Data Field must be %1 Byte but %2Byte")).arg(nBaReturnLen).arg(baResult.length()));
            return LMC_COMM_ASK_FAIL_INVALID;
        }
        else if(baResult.mid(0,6) != baResultCheck){
            printConsole(QString(tr("Parameter Exchange Failed. Return Data Packet Front Data is invalid.[Unexpected Para No, Para Type etc..]")));
            return LMC_COMM_ASK_FAIL_INVALID;
        }
        else {
            memcpy(pucServoResponse,baResult.constData()+6,1);
            memcpy(pucBufferExchange,baResult.constData()+7,8);
            return LMC_COMM_ASK_SUCCESS;
        }
    }
    else{
        return LMC_COMM_ASK_FAIL_INVALID;
    }
}

uchar LMC_Servo_Unit::profileOperation(uchar paraPID, uchar ucProfileType, uchar ucValueType, void *pValue, uchar *pucResult)
{
    QByteArray baResult;

    baResult.append((char*)(&ucProfileType),sizeof(ucProfileType));
    baResult.append((char*)(&ucValueType),sizeof(ucValueType));
    QByteArray baResultCheck = baResult;

    baResult.append((char*)pValue,sizeOfVarType(ucValueType));
    baResult.append((char*)pucResult,sizeof(*pucResult));
    int nBaReturnLen = baResult.length();
    uchar ucTaskResult;
    if(paraPID == PACKET_ID_PROFILE_CONFIGURE){
        ucTaskResult = task_RollBack(paraPID,baResult);
        if(ucTaskResult == LMC_COMM_ASK_SUCCESS){
            if(baResult.length() != nBaReturnLen){
                printConsole(QString(tr("Parameter Exchange Failed. Return Data Field must be %1 Byte but %2Byte")).arg(nBaReturnLen).arg(baResult.length()));
                return LMC_COMM_ASK_FAIL_INVALID;
            }
            else if(baResult.mid(0,baResultCheck.length()) != baResultCheck){
                printConsole(QString(tr("Parameter Exchange Failed. Return Data Packet Front Data is invalid.[Unexpected Para No, Para Type etc..]")));
                return LMC_COMM_ASK_FAIL_INVALID;
            }
            else {
                memcpy(pValue,baResult.constData()+baResultCheck.length(),sizeOfVarType(ucValueType));
                memcpy(pucResult,baResult.constData()+baResultCheck.length()+sizeOfVarType(ucValueType),1);
                return LMC_COMM_ASK_SUCCESS;
            }
        }
        else{
            return LMC_COMM_ASK_FAIL_INVALID;
        }
    }
    else{
        ucTaskResult = task_SendOnly(paraPID,baResult);
        return ucTaskResult;
    }
    return LMC_COMM_ASK_FAIL_INVALID;
}

uchar LMC_Servo_Unit::monitorOperation(uchar paraPID, uchar *pucResult)
{
    QByteArray baResult;
    baResult.append((char*)pucResult,sizeof(*pucResult));
    uchar ucTaskResult;
    ucTaskResult = task_SendOnly(paraPID,baResult);
    return ucTaskResult;
}

uchar LMC_Servo_Unit::monitorOperation_Configure(const MONITOR_SETTING& monitorSetting, uchar *pucErrorCode, uchar *pucResult)
{
    QByteArray baResult;
    baResult.append((const char*)(&(monitorSetting.ucMonitorMode)),sizeof(monitorSetting.ucMonitorMode));
    baResult.append((const char*)(&(monitorSetting.ulNsample)),sizeof(monitorSetting.ulNsample));
    baResult.append((const char*)(&(monitorSetting.usTsample)),sizeof(monitorSetting.usTsample));

    uchar ucTraceCount = monitorSetting.seriesTrace.count();
    baResult.append((const char*)(&(ucTraceCount)),sizeof(ucTraceCount));
    for(int nTraceIndex = 0;nTraceIndex < ucTraceCount ;nTraceIndex++){
        baResult.append((const char*)(&(monitorSetting.seriesTrace[nTraceIndex].ucTraceID)),sizeof(monitorSetting.seriesTrace[nTraceIndex].ucTraceID));
        baResult.append((const char*)(&(monitorSetting.seriesTrace[nTraceIndex].ucTraceVarType)),sizeof(monitorSetting.seriesTrace[nTraceIndex].ucTraceVarType));
    }

    QByteArray baResultCheck = baResult;

    baResult.append((const char*)pucErrorCode,4);
    baResult.append((const char*)pucResult,sizeof(*pucResult));

    int nBaReturnLen = baResult.length();
    uchar ucTaskResult;
    ucTaskResult = task_RollBack(monitorSetting.ucMonitorMode == MONITOR_MODE_ONLINE?PACKET_ID_MONITOR_ONLINE_CONFIGURE:PACKET_ID_MONITOR_OFFLINE_CONFIGURE,baResult);
    if(ucTaskResult == LMC_COMM_ASK_SUCCESS){
        if(baResult.length() != nBaReturnLen){
            printConsole(QString(tr("Parameter Exchange Failed. Return Data Field must be %1 Byte but %2Byte")).arg(nBaReturnLen).arg(baResult.length()));
            return LMC_COMM_ASK_FAIL_INVALID;
        }
        else if(baResult.mid(0,baResultCheck.length()) != baResultCheck){
            printConsole(QString(tr("Parameter Exchange Failed. Return Data Packet Front Data is invalid.[Unexpected Para No, Para Type etc..]")));
            return LMC_COMM_ASK_FAIL_INVALID;
        }
        else {
            memcpy(pucErrorCode,baResult.constData()+baResultCheck.length(),4);
            memcpy(pucResult,baResult.constData()+baResultCheck.length()/*+sizeof(*pucErrorCode)*/+4,sizeof(*pucResult));
            return LMC_COMM_ASK_SUCCESS;
        }
    }
    else{
        return LMC_COMM_ASK_FAIL_INVALID;
    }
}

uchar LMC_Servo_Unit::monitorOperation_Received(uchar paraPID, const QByteArray &content)
{
    LMC_Form_Function *monitor = NULL;
    if(paraPID == PACKET_ID_MONITOR_ONLINE_CONFIGURE
            ||paraPID == PACKET_ID_MONITOR_ONLINE_UNCONFIGURE
            ||paraPID == PACKET_ID_MONITOR_ONLINE_BEGIN
            ||paraPID == PACKET_ID_MONITOR_ONLINE_END
            ||paraPID == PACKET_ID_MONITOR_ONLINE_PAUSE
            ||paraPID == PACKET_ID_MONITOR_ONLINE_RESUME
            ||paraPID == PACKET_ID_MONITOR_ONLINE_DATA
            ||paraPID == PACKET_ID_MONITOR_ONLINE_DATA_END)
    {
        monitor = getFormFunction_ByType(FUNCTION_MONITOR_ONLINE);
    }
    else   if(paraPID == PACKET_ID_MONITOR_OFFLINE_CONFIGURE
                ||paraPID == PACKET_ID_MONITOR_OFFLINE_UNCONFIGURE
                ||paraPID == PACKET_ID_MONITOR_OFFLINE_BEGIN
                ||paraPID == PACKET_ID_MONITOR_OFFLINE_END
                ||paraPID == PACKET_ID_MONITOR_OFFLINE_PAUSE
                ||paraPID == PACKET_ID_MONITOR_OFFLINE_RESUME
                ||paraPID == PACKET_ID_MONITOR_OFFLINE_DATA
                ||paraPID == PACKET_ID_MONITOR_OFFLINE_DATA_END
                ||paraPID == PACKET_ID_MONITOR_OFFLINE_CAPTURED_COUNT)
    {
        monitor = getFormFunction_ByType(FUNCTION_MONITOR_OFFLINE);
    }
    if(monitor == NULL) return LMC_COMM_ASK_FAIL_INVALID;
    return ((LMC_Form_Function_Monitor*)monitor)->monitorOperation_Received(paraPID,content);
}

uchar LMC_Servo_Unit::task_RollBack(uchar paraPktID, QByteArray &paraRetData, int nTaskTimeout)
{
    uchar ucTaskResult = LMC_COMM_ASK_FAIL_INVALID;
    if(paraPktID == PACKET_ID_HANDSHAKE){
        if(getLinkState() == SERVO_STATE_GOODBYED){
            ucTaskResult =  pProject->task_RollBack(this,paraPktID,paraRetData,nTaskTimeout);
            return ucTaskResult;
        }
        else{
            printConsole(tr("Invalid Operation : Servo is already handshaked."));
            return LMC_COMM_ASK_FAIL_INVALID;
        }
    }
    else{
        if(getLinkState() == SERVO_STATE_HANDSHAKED){
            ucTaskResult =  pProject->task_RollBack(this,paraPktID,paraRetData,nTaskTimeout);
            return ucTaskResult;
        }
        else{
            printConsole(tr("Invalid Operation : Servo is not handshaked."));
            return LMC_COMM_ASK_FAIL_INVALID;
        }
    }
    return ucTaskResult;
}

uchar LMC_Servo_Unit::task_SendOnly(uchar paraPktID, QByteArray &paraRetData, int nTaskTimeout)
{
    uchar ucTaskResult = LMC_COMM_ASK_FAIL_INVALID;
    if(getLinkState() == SERVO_STATE_HANDSHAKED){
        ucTaskResult =  pProject->task_SendOnly(this,paraPktID,paraRetData,nTaskTimeout);
        return ucTaskResult;
    }
    else{
        printConsole(tr("Invalid Operation : Servo is not handshaked."));
        return LMC_COMM_ASK_FAIL_INVALID;
    }
    return ucTaskResult;
}

uchar LMC_Servo_Unit::setLinkState(uchar paraState)
{
    if(paraState == SERVO_STATE_HANDSHAKED){
        LMC_Form_Function* formFunction = getFormFunction_ByType(FUNCTION_ORDERS);
        if(formFunction != NULL){
            static_cast<LMC_Form_Function_Orders *>(formFunction)->btnHandShake->setEnabled(false);
        }
    }
    else if(paraState == SERVO_STATE_GOODBYED){
        LMC_Form_Function* formFunction = getFormFunction_ByType(FUNCTION_ORDERS);
        if(formFunction != NULL){
            static_cast<LMC_Form_Function_Orders *>(formFunction)->btnHandShake->setEnabled(true);
        }
    }
    else{

    }
    ucLinkState = paraState;
    if(ucLinkState == SERVO_STATE_GOODBYED){
        actOption->setEnabled(true);
    }
    else{
        actOption->setEnabled(false);
    }
    return ucLinkState;
}

uchar LMC_Servo_Unit::setStateEnability(uchar paraState)
{
    switch (paraState) {
    case SERVO_STATE_ENABLED:
        //printConsole("Servo is Enabled.");
        break;
    case SERVO_STATE_DISABLED:
        //printConsole("Servo is Diabled.");
    default:
        break;
    }
    ucState_Enability = paraState;
    return ucState_Enability;
}

LMC_Form_Function *LMC_Servo_Unit::getFormFunction_ByType(FUNCTION_TYPE paraType)
{
    foreach (LMC_Form_Function* formFunction, listFormFunction) {
        if(formFunction->getFunctionType() == paraType){
            return formFunction;
        }
    }
    return NULL;
}

void LMC_Servo_Unit::closeServoUnit()
{
    emit msgClose_Ask();
}

void LMC_Servo_Unit::setName(QString paraName)
{
    strName = paraName;
    treeItem->setText(0,strName);

    foreach (LMC_Form_Function* formFunction, listFormFunction) {
        ((LMC_Form_Flexible*)formFunction)->setWindowTitle(QString("%1-%2").arg(LMC_Form_Function::getFunctionName(formFunction->getFunctionType())).arg(strName));
    }
}

void LMC_Servo_Unit::onActOption(){
    LMC_Form_Servo_Unit_Option *formOption = new LMC_Form_Servo_Unit_Option(this);
    if(getLinkState() == SERVO_STATE_GOODBYED){
        formOption->setEnabled(true);
    }
    else{
        formOption->setEnabled(false);
    }
    if(formOption->exec() == 1){
        bool bResult = false;
        int nServoID = formOption->editServoID->text().toInt(&bResult);
        if(!bResult || nServoID<SERVO_ID_MIN || nServoID > SERVO_ID_MAX){
            QMessageBox::critical(NULL,QString("Invalid Servo ID"),QString(tr("Must be [%1~%2]").arg(SERVO_ID_MIN).arg(SERVO_ID_MIN)));
            return;
        }
        else{
            setName(formOption->editName->text());
            strVersion_Major = formOption->editType_Major->text();
            strVersion_Minir = formOption->editType_Minor->text();
            setServoID(nServoID);
        }
    }
    delete formOption;
}
void LMC_Servo_Unit::onActClose(){
    emit msgClose_Ask();
}
