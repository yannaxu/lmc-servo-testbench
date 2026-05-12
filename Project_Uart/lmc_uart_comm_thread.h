#ifndef LMC_UART_Comm_Thread_H
#define LMC_UART_Comm_Thread_H

#include <QThread>
#include <QMutex>
#include <QtSerialPort/QSerialPort>
#include "lmc_servo_testbench_defines.h"
#include "Comm_Packet_Related/lmc_comm_packet.h"

class LMC_Project_Uart;
class LMC_Comm_Packet;
enum COMM_THREAD_STATE {
    THREAD_STATE_Other,
    THREAD_STATE_Monitoring,
    THREAD_STATE_Exchanging
};

class LMC_UART_Comm_Thread : public QThread
{
    Q_OBJECT
public:
    explicit LMC_UART_Comm_Thread(LMC_Project_Uart *paraProjectUart);
    ~LMC_UART_Comm_Thread();

    void openCommPort();
    void run() Q_DECL_OVERRIDE;
    void stop();

    bool isCommOpened();
    int clearCommBuffer(QSerialPort::Directions dir = QSerialPort::AllDirections);
    //uchar askWrite(const QByteArray &data,int nTimeOut=COMM_TX_TIMEOUT);
    uchar write_Async(const QByteArray &data,int nTimeOut=COMM_TX_TIMEOUT);
    uchar write_Sync(const QByteArray &data,int nTimeOut=COMM_TX_TIMEOUT);

    // Monitor_Related
    uchar initFIFO(int paraFrameLen, int paraMonitoringChartSampling = -1);
    //int nMonitorFIFO_Pointer_Write;
    COMM_THREAD_STATE threadState;
private:
    void printConsole(QString strLog);
signals:
    void msgUartOpenClose(uchar ucResultCode);
    void msgMonitor_FIFO_isFull();
private:
    LMC_Project_Uart *pProjectUart;
    QSerialPort *pSerial;

    COMM_RX_STATE nCOMM_RX_STATE;
    LMC_Comm_Packet pkt_RX;

    QMutex mutex;
    bool quit;
    unsigned int unDebug_Key;
    // Monitor_Related
    /*
    uchar *pucMonitorFIFO;
    int nMonitorFIFO_Pointer_Read;
    int nMonitoringChartSampling;
    bool bMonitorFIFO_isFull;
    */
    int nFrameLen;
private slots:
    void handleError(QSerialPort::SerialPortError error);
};

#endif // LMC_UART_Comm_Thread_H
