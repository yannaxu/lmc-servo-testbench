#ifndef LMC_FORM_FUNCTION_MONITOR_H
#define LMC_FORM_FUNCTION_MONITOR_H

#include <QObject>
#include <QtWidgets>
#include <QMutex>

#include "lmc_form_monitor_viewer.h"
#include "lmc_form_function.h"

#include "Servo_Unit/lmc_servo_unit.h"

#define BUFFER_MONITOR_SIZE  0x100000

class LMC_Form_Function_Monitor : public LMC_Form_Function
{
    Q_OBJECT
public:
    enum MonitorState {
        MonitorState_Unconfigured,
        MonitorState_Configured,
        MonitorState_Monitoring,
        MonitorState_Monitoring_Paused,
        MonitorState_MonitorEnded,
        MonitorState_DataUploading,
        MonitorState_Error
    };
public:
    explicit LMC_Form_Function_Monitor(LMC_Servo_Unit* paraServoUnit,unsigned char ucMode_Online_Offline);
    MonitorState getMonitorState();
    LMC_Form_Monitor_Viewer *monitorViewer;
    uchar monitorOperation_Received(unsigned char  paraPID,const QByteArray& content);

private:
    void setMonitorState(MonitorState paraMonitorState);
    uchar configureMonitor();
    uchar unconfigureMonitor();
    uchar beginMonitor();
    uchar tryEndMonitor();
    uchar reloadData();
    uchar dataUpload_Undo();
    uchar pauseMonitor();
    uchar resumeMonitor();

    QMutex mutex_MonitorState;
    MonitorState nMonitorState;

    QPushButton *btnUnconfigure;
    QPushButton *btnConfigure;

    QPushButton *btnBegin;
    QPushButton *btnEnd;
    QPushButton *btnResume;
    QPushButton *btnPause;

    QPushButton *btnReload;
    QPushButton *btnUndoReload;

    unsigned char ucMonitor_Mode;
    char pcBufferMonitorData[BUFFER_MONITOR_SIZE];
    int nMonitor_Data_Count_Received;
    int nMonitor_Data_Count_TempChartProcessed;

    int nSizeMonitoringPacket;
    int nTempChartSampling;
    int nTempChartSampling_Counter;
private slots:
    void onBtnUnconfigure();
    void onBtnConfigure();

    void onBtnBegin();
    void onBtnEnd();
    void onBtnResume();
    void onBtnPause();

    void onBtnReload();
    void onBtnUndoReload();

    unsigned char onMsgCommData_Received(unsigned char paraPID, QByteArray content);
signals:
    void msgCommData_Received(unsigned char ucPID,QByteArray baContent);
};

#endif // LMC_FORM_FUNCTION_MONITOR_H
