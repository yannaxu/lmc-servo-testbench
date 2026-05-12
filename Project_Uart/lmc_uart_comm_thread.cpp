#include "lmc_uart_comm_thread.h"

#include <QtSerialPort/QSerialPort>
#include <QTime>

//#include "Part_Monitor/lmc_formmonitor.h"
//#include "Part_Monitor/lmc_formmonitorviewer.h"
#include "lmc_servo_testbench_defines.h"
#include "lmc_project_uart.h"


QT_USE_NAMESPACE

LMC_UART_Comm_Thread::LMC_UART_Comm_Thread(LMC_Project_Uart *paraProjectUart)
    : QThread(paraProjectUart),pProjectUart(paraProjectUart), quit(false)
{
    pSerial = new QSerialPort();
    //initFIFO(2,-1);
    // Monitor_Related
    // pucMonitorFIFO = paraProjectUart->pucMonitorFIFO;
}
LMC_UART_Comm_Thread::~LMC_UART_Comm_Thread()
{
    stop();
    delete pSerial;
}
void LMC_UART_Comm_Thread::handleError(QSerialPort::SerialPortError error){
    QString strError =pSerial->errorString();
    printConsole(QString(strError));
    if (error == QSerialPort::NoError) {
    }
    else  if (error == QSerialPort::TimeoutError) {
    }
    else{
        if (error == QSerialPort::ResourceError) {
            stop();
        }
    }
}

bool LMC_UART_Comm_Thread::isCommOpened(){
    return pSerial->isOpen();
}
int LMC_UART_Comm_Thread::clearCommBuffer(QSerialPort::Directions dir){
    if(pSerial->isOpen()){
        nCOMM_RX_STATE = COMM_RX_STATE_IDLE;
        pSerial->clear(dir);
        return LMC_COMM_ASK_SUCCESS;
    }
    else{
        printConsole("Com Port Clear Ask is Invalid.[COM PORT is Not Opened.]");
        return LMC_COMM_ASK_FAIL_INVALID;
    }
}

// Monitor_Related
/*
uchar LMC_UART_Comm_Thread::initFIFO(int paraFrameLen, int paraMonitoringChartSampling){
    if(threadState != THREAD_STATE_Monitoring && isRunning()){
        nMonitoringChartSampling = paraMonitoringChartSampling;
        nFrameLen = paraFrameLen;
        nMonitorFIFO_Pointer_Write = 0;
        nMonitorFIFO_Pointer_Read = 0;
        bMonitorFIFO_isFull = false;
        return LMC_COMM_ASK_SUCCESS;
    }
    return LMC_COMM_ASK_FAIL_INVALID;
}
*/

void LMC_UART_Comm_Thread::printConsole(QString strLog)
{
    pProjectUart->printConsole(strLog.insert(0,tr("Uart Thread :: ")));
}
/*
uchar LMC_UART_Comm_Thread::askWrite(const QByteArray &data,int nTimeOut){
    uchar ucRet = LMC_COMM_ASK_FAIL_UNKNOWN;
    if(pSerial->isOpen()){
        if(mutex.tryLock(nTimeOut)){
            writeQueue.append(data);
            ucRet = LMC_COMM_ASK_SUCCESS;
            mutex.unlock();
        }
        else  ucRet = LMC_COMM_ASK_FAIL_LINK_TRANSMIT;
    }
    else{
        ucRet = LMC_COMM_ASK_FAIL_LINK;
    }
    return ucRet;
}
*/
uchar LMC_UART_Comm_Thread::write_Async(const QByteArray &data, int nTimeOut)
{
    uchar ucRet = LMC_COMM_ASK_FAIL_UNKNOWN;
    if(pSerial->isOpen()){
        if(mutex.tryLock(nTimeOut)){
            pSerial->write(data);
            ucRet = LMC_COMM_ASK_SUCCESS;
            mutex.unlock();
        }
        else  ucRet = LMC_COMM_ASK_FAIL_LINK_TRANSMIT;
    }
    else{
        ucRet = LMC_COMM_ASK_FAIL_LINK;
    }
    return ucRet;
}

uchar LMC_UART_Comm_Thread::write_Sync(const QByteArray &data, int nTimeOut)
{
    uchar ucRet = LMC_COMM_ASK_FAIL_UNKNOWN;
    if(pSerial->isOpen()){
        if(mutex.tryLock(COMM_TX_TIMEOUT)){
            pSerial->write(data);
            if ( pSerial->waitForBytesWritten(nTimeOut)) {
                ucRet = LMC_COMM_ASK_SUCCESS;
            }
            else {
                ucRet = LMC_COMM_ASK_FAIL_LINK_TRANSMIT;
            }
            mutex.unlock();
        }
        ucRet = LMC_COMM_ASK_FAIL_LINK_TRANSMIT;
    }
    else{
        ucRet = LMC_COMM_ASK_FAIL_LINK;
    }
    return ucRet;
}

void LMC_UART_Comm_Thread::stop()
{
    mutex.lock();
    quit = true;
    mutex.unlock();
    wait();
}

void LMC_UART_Comm_Thread::openCommPort()
{
    if (!isRunning()) start();
}

void LMC_UART_Comm_Thread::run()
{
    quit = false;
    delete pSerial;
    pSerial = new QSerialPort();
    pSerial->close();
    UartSettingsDialog::Settings p = pProjectUart->uartSetting;
    pSerial->setPortName(p.name);
    pSerial->setBaudRate(p.baudRate);
    pSerial->setDataBits(p.dataBits);
    pSerial->setParity(p.parity);
    pSerial->setStopBits(p.stopBits);
    pSerial->setFlowControl(p.flowControl);
    //connect(pSerial,SIGNAL(errorOccurred(QSerialPort::SerialPortError)),this,SLOT(handleError(QSerialPort::SerialPortError)));
    if (!pSerial->open(QIODevice::ReadWrite)) {
        emit msgUartOpenClose(LMC_COMM_ASK_FAIL_INVALID);
        return;
    }
    emit msgUartOpenClose(LMC_COMM_ASK_SUCCESS);
    //writeQueue.clear();
    nCOMM_RX_STATE = COMM_RX_STATE_IDLE;
    threadState = THREAD_STATE_Exchanging;

    // Monitor_Related
    //nMonitorFIFO_Pointer_Write = 0;
    while (1) {
        mutex.lock();
        if(quit == true){
            pSerial->clear();
            pSerial->close();
            quit = false;
            mutex.unlock();
            emit msgUartOpenClose(LMC_COMM_ASK_FAIL_LINK);
            return ;
        };
        /*
        if(writeQueue.length()>0){
            pSerial->write(writeQueue);
            do{
                pSerial->flush();
            }while(pSerial->bytesToWrite() > 0);
            writeQueue.clear();
        }
        */
        mutex.unlock();
        if (pSerial->waitForReadyRead(10)) {
            QByteArray recBuff = pSerial->readAll();
            int nBufLen = recBuff.length();
            int nBufPointer = 0;
            while(nBufPointer < nBufLen){
                char temp = recBuff.at(nBufPointer);
                switch(nCOMM_RX_STATE){
                case COMM_RX_STATE_IDLE:
                    if(temp == (char)SOP1){
                        nCOMM_RX_STATE = COMM_RX_STATE_SOP1_OK;
                    }
                break;
                case COMM_RX_STATE_SOP1_OK:
                    if(temp == (char)SOP2){
                        nCOMM_RX_STATE = COMM_RX_STATE_SOP2_OK;
                    }
                    else{
                        nCOMM_RX_STATE = COMM_RX_STATE_IDLE;
                    }
                break;
                case COMM_RX_STATE_SOP2_OK:
                    nCOMM_RX_STATE = COMM_RX_STATE_ID_OK;
                    pkt_RX.clearAll();
                    pkt_RX.ucID = temp;
                    /*
                    if(temp < SERVO_ID_MAX || temp==SERVO_ID_BROADCAST)
                    {
                    }
                    else{
                        nCOMM_RX_STATE = COMM_RX_STATE_IDLE;
                    }
                    */
                break;
                case COMM_RX_STATE_ID_OK:
                    nCOMM_RX_STATE = COMM_RX_STATE_PID_OK;
                    pkt_RX.ucPKT_ID = temp;
                break;
                case COMM_RX_STATE_PID_OK:
                    if(true){
                        nCOMM_RX_STATE = COMM_RX_STATE_LENGTH_OK;
                        pkt_RX.setLength(temp);
                        if(temp ==0 ) nCOMM_RX_STATE = COMM_RX_STATE_DATA_OK;
                    }
                    else{
                        nCOMM_RX_STATE = COMM_RX_STATE_IDLE;
                    }
                break;
                case COMM_RX_STATE_LENGTH_OK:
                    if(pkt_RX.getDataLength()<pkt_RX.getLength()){
                        pkt_RX.appendData(temp);
                    }
                    if(pkt_RX.getDataLength() >= pkt_RX.getLength()){
                        nCOMM_RX_STATE = COMM_RX_STATE_DATA_OK;
                    }
                break;
                case COMM_RX_STATE_DATA_OK:
                    uchar ucTempXOR;
                    memcpy(&ucTempXOR,&temp,1);
                    if(pkt_RX.make_XOR() == ucTempXOR){
                        if(pkt_RX.getLength() != 6)
                        {
                            unDebug_Key++;
                        }
                        pProjectUart->process_RX_Packet(pkt_RX);
                    }
                    nCOMM_RX_STATE = COMM_RX_STATE_IDLE;
                break;
                default :
                    nCOMM_RX_STATE = COMM_RX_STATE_IDLE;
                    break;
                }
                nBufPointer++;
            }
        }
        msleep(10);
    }
}
