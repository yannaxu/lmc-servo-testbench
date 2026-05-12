#include "lmc_form_function_orders.h"
#include "Servo_Unit/lmc_servo_unit.h"

#include "lmc_servo_testbench_defines.h"
#include "Project_App_Manage/lmc_projecttree_item.h"

LMC_Form_Function_Orders::LMC_Form_Function_Orders(LMC_Servo_Unit *paraServoUnit)
    :LMC_Form_Function(paraServoUnit,FUNCTION_ORDERS)
{
    btnHandShake = new QPushButton(tr("HandShake"));
    connect(btnHandShake,SIGNAL(clicked()),this,SLOT(onBtnHandShake()));
    btnGoodBye = new QPushButton(tr("Good-Bye"));
    connect(btnGoodBye,SIGNAL(clicked()),this,SLOT(onBtnGoodBye()));

    btnLinkTest = new QPushButton(tr("Link Test"));
    connect(btnLinkTest,SIGNAL(clicked()),this,SLOT(onBtnLinkTest()));

    btnServoOn = new QPushButton(tr("Servo On"));
    connect(btnServoOn,SIGNAL(clicked()),this,SLOT(onBtnServoOn()));
    btnServoOff = new QPushButton(tr("Servo Off"));
    connect(btnServoOff,SIGNAL(clicked()),this,SLOT(onBtnServoOff()));

    btnServoEnable = new QPushButton(tr("Servo Enable (F5)"));
    btnServoEnable->setShortcut(QKeySequence("F5"));
    connect(btnServoEnable,SIGNAL(clicked()),this,SLOT(onBtnServoEnable()));
    btnServoDisable = new QPushButton(tr("Servo Disable (F6)"));
    btnServoDisable->setShortcut(QKeySequence("F6"));
    connect(btnServoDisable,SIGNAL(clicked()),this,SLOT(onBtnServoDisable()));

    btnServoReset = new QPushButton(tr("Servo Reset"));
    connect(btnServoReset,SIGNAL(clicked()),this,SLOT(onBtnServoReset()));
    btnServoInit = new QPushButton(tr("Servo Initialize"));
    connect(btnServoInit,SIGNAL(clicked()),this,SLOT(onBtnServoInit()));

    btnReadAlarm = new QPushButton(tr("Read Alarm"));
    connect(btnReadAlarm,SIGNAL(clicked()),this,SLOT(onBtnReadAlarm()));

    QVBoxLayout *lay_VA = new QVBoxLayout;
    QHBoxLayout *lay_HB = new QHBoxLayout;
    lay_HB->addWidget(btnHandShake);
    lay_HB->addWidget(btnGoodBye);
    lay_VA->addLayout(lay_HB);

    QHBoxLayout *lay_HF = new QHBoxLayout;
    lay_HF->addWidget(btnServoOn);
    lay_HF->addWidget(btnServoOff);
    lay_VA->addLayout(lay_HF);

    QHBoxLayout *lay_HC = new QHBoxLayout;
    lay_HC->addWidget(btnServoEnable);
    lay_HC->addWidget(btnServoDisable);
    lay_VA->addLayout(lay_HC);

    QHBoxLayout *lay_HD = new QHBoxLayout;
    lay_HD->addWidget(btnServoReset);
    lay_HD->addWidget(btnServoInit);
    lay_VA->addLayout(lay_HD);

    QHBoxLayout *lay_HE = new QHBoxLayout;
    lay_HE->addWidget(btnLinkTest);
    lay_HE->addWidget(btnReadAlarm);
    lay_VA->addLayout(lay_HE);

    setLayout(lay_VA);
}

void LMC_Form_Function_Orders::onBtnHandShake(){
    QByteArray baResult;
    baResult.append((char)LMC_COMM_ASK_SUCCESS);
    uchar ucTaskResult =pServoUnit->task_RollBack(PACKET_ID_HANDSHAKE,baResult,4000);
    if(ucTaskResult == LMC_COMM_ASK_SUCCESS){
        if(baResult.length() > 0){
            if(baResult.at(0) == LMC_COMM_ASK_SUCCESS){
                printConsole(tr("HandShake OK."));
                pServoUnit->setLinkState(SERVO_STATE_HANDSHAKED);
            }
            else{
                printConsole(QString(tr("HandShake Failed. Failed Code %1")).arg(baResult.at(0)));
            }
        }
        else {
            printConsole(QString(tr("HandShake Failed. Failed Code = NONE")));
        }
    }
}

void LMC_Form_Function_Orders::onBtnGoodBye(){
    QByteArray baResult;
    uchar ucTaskResult =pServoUnit->task_SendOnly(PACKET_ID_GOODBYE,baResult);
    if(ucTaskResult == LMC_COMM_ASK_SUCCESS){
        printConsole(tr("GoodBye Operation Successed."));
        pServoUnit->setLinkState(SERVO_STATE_GOODBYED);
    }
}

void LMC_Form_Function_Orders::onBtnLinkTest(){
    QByteArray baResult;
    baResult.append("0123456789");
    uchar ucTaskResult =pServoUnit->task_RollBack(PACKET_ID_LINK_TEST,baResult,2000);
    if(ucTaskResult == LMC_COMM_ASK_SUCCESS){
        if(baResult == QString("0123456789")){
            printConsole(tr("Link Test Done : SUCCESS."));
        }
        else {
            printConsole(QString(tr("Link Test Done : FAIL : Unexpected message is returned.")));
        }
    }
}

void LMC_Form_Function_Orders::onBtnServoOn()
{
    QByteArray baResult;
    baResult.append((char)LMC_COMM_ASK_SUCCESS);
    uchar ucTaskResult =pServoUnit->task_RollBack(PACKET_ID_ORDER_SERVO_ON,baResult);
    if(ucTaskResult == LMC_COMM_ASK_SUCCESS){
        if(baResult.length() > 0){
            if(baResult.at(0) == LMC_COMM_ASK_SUCCESS){
                printConsole(tr("ServoOn OK."));
            }
            else{
                printConsole(QString(tr("ServoOn Failed. Failed Code %1")).arg(baResult.at(0)));
            }
        }
        else {
            printConsole(QString(tr("ServoOff Failed. Failed Code = NONE")));
        }
    }
}

void LMC_Form_Function_Orders::onBtnServoOff()
{
    QByteArray baResult;
    baResult.append((char)LMC_COMM_ASK_SUCCESS);
    uchar ucTaskResult =pServoUnit->task_RollBack(PACKET_ID_ORDER_SERVO_OFF,baResult);
    if(ucTaskResult == LMC_COMM_ASK_SUCCESS){
        if(baResult.length() > 0){
            if(baResult.at(0) == LMC_COMM_ASK_SUCCESS){
                printConsole(tr("ServoOff OK."));
            }
            else{
                printConsole(QString(tr("ServoOff Failed. Failed Code %1")).arg(baResult.at(0)));
            }
        }
        else {
            printConsole(QString(tr("HandShake Failed. Failed Code = NONE")));
        }
    }
}

void LMC_Form_Function_Orders::onBtnServoEnable()
{
    QByteArray baResult;
    uchar ucTaskResult =pServoUnit->task_SendOnly(PACKET_ID_ORDER_SERVO_ENABLE,baResult);
    if(ucTaskResult == LMC_COMM_ASK_SUCCESS){
        printConsole(tr("ServoEnable Operation Successed."));
    }
}

void LMC_Form_Function_Orders::onBtnServoDisable()
{
    QByteArray baResult;
    uchar ucTaskResult =pServoUnit->task_SendOnly(PACKET_ID_ORDER_SERVO_DISABLE,baResult);
    if(ucTaskResult == LMC_COMM_ASK_SUCCESS){
        printConsole(tr("ServoDisable Operation Successed."));
    }
}

void LMC_Form_Function_Orders::onBtnServoReset()
{
    QByteArray baResult;
    uchar ucTaskResult =pServoUnit->task_SendOnly(PACKET_ID_ORDER_SERVO_RESET,baResult);
    if(ucTaskResult == LMC_COMM_ASK_SUCCESS){
        printConsole(tr("ServoDisable Operation Successed."));
    }
}

void LMC_Form_Function_Orders::onBtnServoInit()
{
    QByteArray baResult;
    uchar ucTaskResult =pServoUnit->task_SendOnly(PACKET_ID_ORDER_SERVO_INIT,baResult);
    if(ucTaskResult == LMC_COMM_ASK_SUCCESS){
        printConsole(tr("ServoDisable Operation Successed."));
    }
}
void LMC_Form_Function_Orders::onBtnReadAlarm(){

}
