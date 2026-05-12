#include "lmc_project_uart.h"

#include "lmc_form_commandline_uart.h"
#include "lmc_uart_comm_thread.h"
#include "Project_App_Manage/lmc_projecttree_item.h"
#include "Comm_Packet_Related/lmc_comm_packet.h"

#include "lmc_servo_testbench_defines.h"

LMC_Project_Uart::LMC_Project_Uart(LMC_Servo_TestBench *paraServo_TestBench)
    :LMC_Project_Base(paraServo_TestBench)
{
    formUartSetting = new UartSettingsDialog(paraServo_TestBench);
    formUartSetting->setModal(true);
    connect(formUartSetting,SIGNAL(msgUartSettingChanged()),this,SLOT(onMsgUartSettingChanged()));
    formCommandLine = new LMC_Form_CommandLine_Uart(this);
    treeItem->addChild(formCommandLine->treeItem);
    //treeItem->insertChild(1,formCommandLine->treeItem);

    pLMC_UART_Comm_Thread = new LMC_UART_Comm_Thread(this);
    connect(pLMC_UART_Comm_Thread,SIGNAL(msgUartOpenClose(uchar)),this,SLOT(onMsgUartOpenClose(uchar)));

    onActCommunication();
    formCommandLine->setFormLocation(STATE_MODAL);
    setName("Uart Project");
    appendServoUnit();
}

LMC_Project_Uart::~LMC_Project_Uart()
{
    delete pLMC_UART_Comm_Thread;
    delete formUartSetting;
    delete formCommandLine;
}

void LMC_Project_Uart::process_RX_Packet(const LMC_Comm_Packet &packet)
{
    if(bProject_Use_RxTx_Mask)
    {
        if(!(packet.ucID & 0x80)) return;
    }

    LMC_Servo_Unit *servoUnit = getServoUnit((packet.ucID) & 0x7F);
    if(servoUnit == NULL){
        //printConsole(QString(tr("Strange Message is Received : Servo_ID＝　%1:PKT_ID = %2")).arg((int)(packet.ucID)).arg((int)(packet.ucPKT_ID)));
        return;
    }
    switch(packet.ucPKT_ID){
    case PACKET_ID_HANDSHAKE:
        servoUnit->syncPkt_RollBack.receivedData(packet.ucPKT_ID,packet.baData);
        break;
    case PACKET_ID_GOODBYE:
        break;
    case PACKET_ID_LINK_TEST:
        servoUnit->syncPkt_RollBack.receivedData(packet.ucPKT_ID,packet.baData);
        break;
    case PACKET_ID_ORDER_SERVO_ON:
        servoUnit->syncPkt_RollBack.receivedData(packet.ucPKT_ID,packet.baData);
        break;
    case PACKET_ID_ORDER_SERVO_OFF:
        servoUnit->syncPkt_RollBack.receivedData(packet.ucPKT_ID,packet.baData);
        break;
    case PACKET_ID_ORDER_SERVO_ENABLE:
        break;
    case PACKET_ID_ORDER_SERVO_DISABLE:
        break;
    case PACKET_ID_ORDER_SERVO_RESET:
        break;
    case PACKET_ID_ORDER_SERVO_INIT:
        break;
        //OKed
    case PACKET_ID_PARAM_READ:
        servoUnit->syncPkt_RollBack.receivedData(packet.ucPKT_ID,packet.baData);
    case PACKET_ID_PARAM_WRITE:
        servoUnit->syncPkt_RollBack.receivedData(packet.ucPKT_ID,packet.baData);
        break;
    case PACKET_ID_PARAM_RAM2ROM:
        break;
    case PACKET_ID_PARAM_ROM2RAM:
        break;
    case PACKET_ID_PARAM_DEFAULT:
        break;
    case PACKET_ID_PROFILE_CONFIGURE:
        servoUnit->syncPkt_RollBack.receivedData(packet.ucPKT_ID,packet.baData);
        break;
    case PACKET_ID_MONITOR_ONLINE_CONFIGURE:
        servoUnit->syncPkt_RollBack.receivedData(packet.ucPKT_ID,packet.baData);
        break;
    case PACKET_ID_MONITOR_ONLINE_DATA:
        servoUnit->monitorOperation_Received(packet.ucPKT_ID,packet.baData);
        break;
    case PACKET_ID_MONITOR_ONLINE_DATA_END:
        servoUnit->monitorOperation_Received(packet.ucPKT_ID,packet.baData);
        break;
    case PACKET_ID_MONITOR_ONLINE_END:
        servoUnit->monitorOperation_Received(packet.ucPKT_ID,packet.baData);
        break;
    case PACKET_ID_MONITOR_OFFLINE_CONFIGURE:
        servoUnit->syncPkt_RollBack.receivedData(packet.ucPKT_ID,packet.baData);
        break;
    case PACKET_ID_MONITOR_OFFLINE_DATA:
        servoUnit->monitorOperation_Received(packet.ucPKT_ID,packet.baData);
        break;
    case PACKET_ID_MONITOR_OFFLINE_DATA_END:
        servoUnit->monitorOperation_Received(packet.ucPKT_ID,packet.baData);
        break;
    case PACKET_ID_MONITOR_OFFLINE_END:
        servoUnit->monitorOperation_Received(packet.ucPKT_ID,packet.baData);
        break;
    case PACKET_ID_MONITOR_OFFLINE_CAPTURED_COUNT:
        servoUnit->monitorOperation_Received(packet.ucPKT_ID,packet.baData);
        break;

    default:
    break;
    }
}

uchar LMC_Project_Uart::connectUartPort(uchar ucCode)
{
    if(ucCode == LMC_COMM_ASK_SUCCESS){
        printConsole(QString(tr("Uart Port Open Ask : %1 %2bps")).arg(uartSetting.name).arg(uartSetting.baudRate));
        if(pLMC_UART_Comm_Thread->isCommOpened()){// Connect
            printConsole(tr("    FAILED : Uart Port Open is Failed  : INVALID_ASK"));
        }
        else{
            pLMC_UART_Comm_Thread->openCommPort();
            return  LMC_COMM_ASK_SUCCESS;
        }
    }
    else if(ucCode == LMC_COMM_ASK_FAIL_LINK){ //Disconnect
        printConsole(tr("Uart Port Close Ask"));
        pLMC_UART_Comm_Thread->stop();
        return  LMC_COMM_ASK_SUCCESS;
    }
    return  LMC_COMM_ASK_FAIL_INVALID;
}

uchar LMC_Project_Uart::task_RollBack(LMC_Servo_Unit *paraServoUnit, uchar paraPktID, QByteArray &paraRetData, int nTaskTimeout)
{
    uchar ucTaskResult;
    if(isUartConnected()){
        LMC_Comm_Packet pktUart(paraServoUnit->getServoID(),paraPktID,paraRetData);
        if(paraServoUnit->syncPkt_RollBack.tryStartTask(paraPktID) == LMC_COMM_ASK_SUCCESS){
            writeByteArray(pktUart.getContent());
            ucTaskResult = paraServoUnit->syncPkt_RollBack.waitForTaskDone(nTaskTimeout);
            if(ucTaskResult == SYNC_END){
                paraRetData.clear();
                paraRetData.append(paraServoUnit->syncPkt_RollBack.baData);
                ucTaskResult = LMC_COMM_ASK_SUCCESS;
            }
            else{
                printConsole(tr("Operation Failed : Response message is not returned."));
                ucTaskResult = LMC_COMM_ASK_FAIL_LINK_RECEIVE;
            }
            paraServoUnit->syncPkt_RollBack.endTask();
        }
        else{
            printConsole(tr("Operation Failed : Uart Bus is busy now."));
            ucTaskResult = LMC_COMM_ASK_FAIL_BUSY;
        }
    }
    else{
        printConsole(tr("Operation Failed : Uart is not Opened."));
        return LMC_COMM_ASK_FAIL_LINK;
    }
    return ucTaskResult;
}

uchar LMC_Project_Uart::task_SendOnly(LMC_Servo_Unit *paraServoUnit, uchar paraPktID, QByteArray &paraRetData,int nTaskTimeout)
{
     uchar ucTaskResult;
     LMC_Comm_Packet pktUart(paraServoUnit->getServoID(),paraPktID,paraRetData);
     ucTaskResult = writeByteArray(pktUart.getContent(),nTaskTimeout);
     if(ucTaskResult == LMC_COMM_ASK_FAIL_LINK){
         printConsole(tr("Operation Failed : Uart is not Opened."));
     }
     else if(ucTaskResult == LMC_COMM_ASK_FAIL_LINK_TRANSMIT){
         printConsole(tr("Operation Failed : Can't Write Uart."));
     }
     return ucTaskResult;
}

void LMC_Project_Uart::setName(QString paraName)
{
    LMC_Project_Base::setName(paraName);
    formUartSetting->setWindowTitle(QString(tr("Uart Setting : %1")).arg(paraName));
    ((LMC_Form_Flexible*)formCommandLine)->setWindowTitle(QString(tr("Command Line : %1")).arg(paraName));
}

bool LMC_Project_Uart::isUartConnected()
{
    return pLMC_UART_Comm_Thread->isCommOpened();
}

uchar LMC_Project_Uart::clearCOMMBuffers()
{
    if(isUartConnected()){
        return pLMC_UART_Comm_Thread->clearCommBuffer();
    }
    return LMC_COMM_ASK_FAIL_INVALID;
}

uchar LMC_Project_Uart::writeByteArray(const QByteArray &data, int nTimout)
{
    return pLMC_UART_Comm_Thread->write_Async(data,nTimout);
}

void LMC_Project_Uart::onActCommunication()
{
    formUartSetting->show();
}

void LMC_Project_Uart::onMsgUartOpenClose(uchar ucResult)
{
    if(ucResult == LMC_COMM_ASK_SUCCESS){
        formUartSetting->setEnabled(false);
        formCommandLine->btnConnection->setText(QString(tr("Disconnect")));
        printConsole(tr("    SUCCESS : Uart Comm Port is Opened."));
    }
    else if( ucResult == LMC_COMM_ASK_FAIL_INVALID){//Open Failed
        formCommandLine->btnConnection->setText(QString(tr("Re-Connect")));
        printConsole(tr("    FAID : Uart Comm Port is not Opened."));
    }
    else if(ucResult == LMC_COMM_ASK_FAIL_LINK){ // Closed
        formUartSetting->setEnabled(true);
        printConsole(tr("    SUCCESS : Uart Comm Port is Closed."));
        formCommandLine->btnConnection->setText(QString(tr("Connect")));
    }
}

void LMC_Project_Uart::onMsgUartSettingChanged()
{
    uartSetting = formUartSetting->settings();
}
