#ifndef LMC_PROJECT_UART_H
#define LMC_PROJECT_UART_H

#include "Project_Base/lmc_project_base.h"
#include "UartSettingsDialog.h"

#include "Comm_Packet_Related/lmc_comm_packet.h"

class LMC_Servo_TestBench;
class LMC_UART_Comm_Thread;
class LMC_Comm_Packet;
class LMC_Form_CommandLine_Uart;

class LMC_Project_Uart : public LMC_Project_Base
{
    Q_OBJECT
public:
    LMC_Project_Uart(LMC_Servo_TestBench *paraServo_TestBench);
    ~LMC_Project_Uart();

    bool isUartConnected();
    uchar clearCOMMBuffers();
    uchar writeByteArray(const QByteArray &data,int nTimout = 1000);
    void process_RX_Packet(const LMC_Comm_Packet &packet);
    uchar connectUartPort(uchar ucCode);

    uchar task_RollBack(LMC_Servo_Unit *paraServoUnit,uchar paraPktID,QByteArray& paraRetData,int nTaskTimeout = 1000) override;
    uchar task_SendOnly(LMC_Servo_Unit *paraServoUnit,uchar paraPktID,QByteArray& paraRetData,int nTaskTimeout = 1000) override;

    UartSettingsDialog *formUartSetting;
    LMC_Form_CommandLine_Uart *formCommandLine;
    UartSettingsDialog::Settings uartSetting;
    void setName(QString paraName) override;

protected:
    virtual void onActCommunication();
private:
    LMC_UART_Comm_Thread *pLMC_UART_Comm_Thread;

private slots:
    void onMsgUartOpenClose(uchar ucResult);
    void onMsgUartSettingChanged();
};

#endif // LMC_PROJECT_UART_H
