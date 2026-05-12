#include "lmc_form_function_monitor.h"
#include "Servo_Unit/lmc_servo_unit.h"
#include "lmc_servo_testbench_defines.h"
#include "Project_App_Manage/lmc_projecttree_item.h"

LMC_Form_Function_Monitor::LMC_Form_Function_Monitor(LMC_Servo_Unit *paraServoUnit, unsigned char ucMode_Online_Offline)
    :LMC_Form_Function(paraServoUnit,(ucMode_Online_Offline == MONITOR_MODE_ONLINE?FUNCTION_MONITOR_ONLINE:FUNCTION_MONITOR_OFFLINE))
{
    monitorViewer = new LMC_Form_Monitor_Viewer();
    btnUnconfigure = new QPushButton(tr("Unconfigure"));
    btnConfigure = new QPushButton(tr("Configure"));

    btnBegin = new QPushButton(tr("Begin"));
    btnEnd = new QPushButton(tr("End"));
    btnResume = new QPushButton(tr("Resume"));
    btnPause = new QPushButton(tr("Pause"));


    btnReload = new QPushButton(tr("Re-Load"));
    btnUndoReload = new QPushButton(tr("Cancel Reload"));

    connect(btnUnconfigure,SIGNAL(clicked()),this,SLOT(onBtnUnconfigure()));
    connect(btnConfigure,SIGNAL(clicked()),this,SLOT(onBtnConfigure()));

    connect(btnBegin,SIGNAL(clicked()),this,SLOT(onBtnBegin()));
    connect(btnEnd,SIGNAL(clicked()),this,SLOT(onBtnEnd()));
    connect(btnResume,SIGNAL(clicked()),this,SLOT(onBtnResume()));
    connect(btnPause,SIGNAL(clicked()),this,SLOT(onBtnPause()));

    connect(btnReload,SIGNAL(clicked()),this,SLOT(onBtnReload()));
    connect(btnUndoReload,SIGNAL(clicked()),this,SLOT(onBtnUndoReload()));

    connect(this,SIGNAL(msgCommData_Received(unsigned char,QByteArray)),this,SLOT(onMsgCommData_Received(unsigned char,QByteArray)));

    QGridLayout *layout_GG = new QGridLayout;
    layout_GG->addWidget(btnUnconfigure,0,0,1,1);
    layout_GG->addWidget(btnConfigure,1,0,1,1);

    layout_GG->addWidget(btnBegin,0,1,1,1);
    layout_GG->addWidget(btnEnd,0,2,1,1);

    layout_GG->addWidget(btnResume,1,1,1,1);
    layout_GG->addWidget(btnPause,1,2,1,1);


    layout_GG->addWidget(btnReload,2,1,1,1);
    layout_GG->addWidget(btnUndoReload,2,2,1,1);

    monitorViewer->layout_HC->insertLayout(0,layout_GG);
    monitorViewer->layout_HC->insertSpacing(1,10);
    monitorViewer->layout_HC->insertStretch(1);
    QVBoxLayout *layout_VB = new QVBoxLayout;
    layout_VB->addWidget(monitorViewer);

    ucMonitor_Mode = ucMode_Online_Offline;
    if(ucMonitor_Mode == MONITOR_MODE_ONLINE)
    {
        monitorViewer->radioOnline->setChecked(true);
        monitorViewer->radioOffline->setChecked(false);
        btnReload->setEnabled(false);
        btnUndoReload->setEnabled(false);
    }
    else if(ucMonitor_Mode == MONITOR_MODE_OFFLINE)
    {
        monitorViewer->radioOnline->setChecked(false);
        monitorViewer->radioOffline->setChecked(true);
        monitorViewer->txtTsample->setText(QString("1"));
        btnReload->setEnabled(true);
        btnUndoReload->setEnabled(true);
    }
    monitorViewer->radioOnline->setEnabled(false);
    monitorViewer->radioOffline->setEnabled(false);

    setLayout(layout_VB);
    setMonitorState(MonitorState_Unconfigured);
    monitorViewer->setMonitorViewerState(LMC_Form_Monitor_Viewer::MonitorViewerState_Unconfigured);

    nMonitor_Data_Count_Received = 0;
    nMonitor_Data_Count_TempChartProcessed = 0;
}

void LMC_Form_Function_Monitor::onBtnUnconfigure()
{
    if(getMonitorState() == MonitorState_Configured){

    }
    else if(
            getMonitorState() == MonitorState_Monitoring
            || getMonitorState() == MonitorState_Monitoring_Paused
            ){
        tryEndMonitor();
    }
    unconfigureMonitor();
}

void LMC_Form_Function_Monitor::onBtnConfigure()
{
    if(getMonitorState() == MonitorState_Unconfigured){
        configureMonitor();
    }
}

void LMC_Form_Function_Monitor::onBtnBegin()
{
    if(getMonitorState() == MonitorState_Configured
        || getMonitorState() == MonitorState_Monitoring
        || getMonitorState() == MonitorState_Monitoring_Paused
        || getMonitorState() == MonitorState_MonitorEnded
            ){
        beginMonitor();
    }
}

void LMC_Form_Function_Monitor::onBtnEnd()
{
    if((ucMonitor_Mode == MONITOR_MODE_ONLINE)  && (
                getMonitorState() == MonitorState_Monitoring
                || getMonitorState() == MonitorState_Monitoring_Paused
                || getMonitorState() == MonitorState_Configured
                || getMonitorState() == MonitorState_MonitorEnded
                )
            ){
        tryEndMonitor();
    }
    else if((ucMonitor_Mode == MONITOR_MODE_OFFLINE)  && (
                getMonitorState() == MonitorState_Monitoring
                || getMonitorState() == MonitorState_Monitoring_Paused
                || getMonitorState() == MonitorState_Configured
                || getMonitorState() == MonitorState_MonitorEnded
                )
            ){
        tryEndMonitor();
    }
}

void LMC_Form_Function_Monitor::onBtnResume()
{
    resumeMonitor();
}

void LMC_Form_Function_Monitor::onBtnPause()
{
    pauseMonitor();
/*
    if(getMonitorState() == MonitorState_Monitoring)
    {
        pauseMonitor();
    }
    else if(getMonitorState() == MonitorState_Monitoring_Paused)
    {
        resumeMonitor();
    }
*/
}

void LMC_Form_Function_Monitor::onBtnReload()
{
    if(getMonitorState() == MonitorState_MonitorEnded
    || getMonitorState() == MonitorState_Monitoring)
    {
        reloadData();
    }
}

void LMC_Form_Function_Monitor::onBtnUndoReload()
{
    if(getMonitorState() == MonitorState_DataUploading)
    {
        dataUpload_Undo();
    }
}
unsigned char LMC_Form_Function_Monitor::onMsgCommData_Received(unsigned char paraPID, QByteArray content)
{
    int nLengthContent = content.length();
    if(ucMonitor_Mode == MONITOR_MODE_ONLINE)
    {
        if(paraPID == PACKET_ID_MONITOR_ONLINE_DATA){
            return LMC_COMM_ASK_FAIL_INVALID;
        }
        else if(paraPID == PACKET_ID_MONITOR_ONLINE_DATA_END)
        {
            if(getMonitorState() == MonitorState_Monitoring || getMonitorState() == MonitorState_Monitoring_Paused)
            {
                if(nLengthContent == 13){
                    uchar ucEndCode = 0;
                    int nAsked  = 0;
                    int nDeviceCaptured = 0;
                    int nTransported = 0;
                    memcpy(&ucEndCode,content.constData(),1);
                    memcpy(&nAsked,content.constData()+1,4);
                    memcpy(&nDeviceCaptured,content.constData()+5,4);
                    memcpy(&nTransported,content.constData()+9,4);
                    QString strResult = QString(tr("Online-Monitor Data Uploading is Teminiated. "
                                                   "\n\t ResultCode = %1 "
                                                   "\n\t Device Asked = %2"
                                                   "\n\t Device Captured = %3"
                                                   "\n\t Device Sent = %4"
                                                   "\n\t User Asked = %5"
                                                   "\n\t User Received = %6")).arg((int)ucEndCode).arg(nAsked).arg(nDeviceCaptured).arg(nTransported).arg(monitorViewer->monitorSetting.ulNsample).arg(monitorViewer->monitorSetting.ulNsample_received);
                    printConsole(QString(tr("Valid Online-Monitor Data End Message received. \n\t %1")).arg(strResult));
                    QMessageBox::information(this, tr("Monitor Data Uploading Ended!"), strResult);

                    return   LMC_COMM_ASK_SUCCESS;
                }
                else{
                    printConsole(tr("invalid data end Message received."));
                    return LMC_COMM_ASK_FAIL_INVALID;
                }
            }
            else{
                return LMC_COMM_ASK_FAIL_INVALID;
            }
        }
        else if(paraPID == PACKET_ID_MONITOR_ONLINE_END)
        {
            if(getMonitorState() == MonitorState_Monitoring
                    || getMonitorState() == MonitorState_Monitoring_Paused
                    || getMonitorState() == MonitorState_Configured
                    || getMonitorState() == MonitorState_MonitorEnded
            )
            {
                if(nLengthContent == 13){
                    uchar ucEndCode = 0;
                    int nAsked  = 0;
                    int nDeviceCaptured = 0;
                    int nReadyToSend = 0;
                    memcpy(&ucEndCode,content.constData(),1);
                    memcpy(&nAsked,content.constData()+1,4);
                    memcpy(&nDeviceCaptured,content.constData()+5,4);
                    memcpy(&nReadyToSend,content.constData()+9,4);
                    QString strResult = QString(tr("Online-Monitoring is Teminiated. "
                                                   "\n\t ResultCode = %1 "
                                                   "\n\t Device Asked = %2"
                                                   "\n\t Device Captured = %3"
                                                   "\n\t Device Ready to Send = %4"
                                                   "\n\t User Asked = %5"
                                                   "\n\t User Received = %6")).arg((int)ucEndCode).arg(nAsked).arg(nDeviceCaptured).arg(nReadyToSend).arg(monitorViewer->monitorSetting.ulNsample).arg(monitorViewer->monitorSetting.ulNsample_received);
                    printConsole(QString(tr("Valid Online-Monitor End Message received. \n\t %1")).arg(strResult));
                    QMessageBox::information(this, tr("Monitor Ended!"), strResult);

                    setMonitorState(MonitorState_MonitorEnded);
                    monitorViewer->setMonitorViewerState(LMC_Form_Monitor_Viewer::MonitorViewerState_DataReceived);
                    //monitorViewer->updateMonitorSetting(true);
                    monitorViewer->processMonitorData();

                    return   LMC_COMM_ASK_SUCCESS;
                }
            }
        }
    }
/// Offline
    if(ucMonitor_Mode == MONITOR_MODE_OFFLINE)
    {
        if(paraPID == PACKET_ID_MONITOR_OFFLINE_DATA_END)
        {
            if(getMonitorState() == MonitorState_DataUploading)
            {
                if(nLengthContent == 13){
                    uchar ucEndCode = 0;
                    int nAsked  = 0;
                    int nDeviceCaptured = 0;
                    int nTransported = 0;
                    memcpy(&ucEndCode,content.constData(),1);
                    memcpy(&nAsked,content.constData()+1,4);
                    memcpy(&nDeviceCaptured,content.constData()+5,4);
                    memcpy(&nTransported,content.constData()+9,4);
                    QString strResult = QString(tr("Offline-Monitor Data Uploading is Teminiated. "
                                                   "\n\t ResultCode = %1 "
                                                   "\n\t Device Asked = %2"
                                                   "\n\t Device Captured = %3"
                                                   "\n\t Device Sent = %4"
                                                   "\n\t User Asked = %5"
                                                   "\n\t User Received = %6")).arg((int)ucEndCode).arg(nAsked).arg(nDeviceCaptured).arg(nTransported).arg(monitorViewer->monitorSetting.ulNsample).arg(monitorViewer->monitorSetting.ulNsample_received);
                    printConsole(QString(tr("Valid Offline-Monitor Data End Message received. \n\t %1")).arg(strResult));
                    QMessageBox::information(this, tr("Offline-Monitor Data Uploading Ended!"), strResult);

                    setMonitorState(MonitorState_MonitorEnded);
                    monitorViewer->setMonitorViewerState(LMC_Form_Monitor_Viewer::MonitorViewerState_DataReceived);
                    monitorViewer->processMonitorData();

                    return   LMC_COMM_ASK_SUCCESS;
                }
                else{
                    printConsole(tr("invalid data end Message received."));
                    return LMC_COMM_ASK_FAIL_INVALID;
                }
            }
            else{
                return LMC_COMM_ASK_FAIL_INVALID;
            }
        }
        else if(paraPID == PACKET_ID_MONITOR_OFFLINE_END)
        {
            if(getMonitorState() == MonitorState_Monitoring
                    || getMonitorState() == MonitorState_Monitoring_Paused
                    || getMonitorState() == MonitorState_Configured
                    || getMonitorState() == MonitorState_MonitorEnded
            )
            {
                if(nLengthContent == 13){
                    uchar ucEndCode = 0;
                    int nAsked  = 0;
                    int nDeviceCaptured = 0;
                    int nReadyToSend = 0;
                    memcpy(&ucEndCode,content.constData(),1);
                    memcpy(&nAsked,content.constData()+1,4);
                    memcpy(&nDeviceCaptured,content.constData()+5,4);
                    memcpy(&nReadyToSend,content.constData()+9,4);
                    monitorViewer->monitorSetting.ulNsample_OffliningReceived = nReadyToSend;
                    QString strResult = QString(tr("Offline-Monitoring is Teminiated. "
                                                   "\n\t ResultCode = %1 "
                                                   "\n\t Device Asked = %2"
                                                   "\n\t Device Captured = %3"
                                                   "\n\t Device Ready to Send = %4"
                                                   "\n\t User Asked = %5"
                                                   "\n\t User Received = %6")).arg((int)ucEndCode).arg(nAsked).arg(nDeviceCaptured).arg(nReadyToSend).arg(monitorViewer->monitorSetting.ulNsample).arg(monitorViewer->monitorSetting.ulNsample_received);
                    printConsole(QString(tr("Valid Offline-Monitor End Message received. \n\t %1")).arg(strResult));
                    QMessageBox::information(this, tr("Offline-Monitor Ended!"), strResult);

                    setMonitorState(MonitorState_MonitorEnded);
                    monitorViewer->setMonitorViewerState(LMC_Form_Monitor_Viewer::MonitorViewerState_Firmware_OfflineEnded);
                    monitorViewer->processMonitorData();

                    return   LMC_COMM_ASK_SUCCESS;
                }
            }
        }
    }
    return  LMC_COMM_ASK_FAIL_INVALID;
}

uchar LMC_Form_Function_Monitor::unconfigureMonitor()
{
    uchar ucResult = LMC_COMM_ASK_SUCCESS;    
    ucResult = pServoUnit->monitorOperation(ucMonitor_Mode ==  MONITOR_MODE_ONLINE?PACKET_ID_MONITOR_ONLINE_UNCONFIGURE:PACKET_ID_MONITOR_OFFLINE_UNCONFIGURE,&ucResult);
    setMonitorState(MonitorState_Unconfigured);
    monitorViewer->setMonitorViewerState(LMC_Form_Monitor_Viewer::MonitorViewerState_Unconfigured);

    return ucResult;
}

uchar LMC_Form_Function_Monitor::configureMonitor()
{
    uchar ucResult = MONITOR_CONFIGURE_SUCCESS;
    monitorViewer->updateMonitorSetting(false);

    if(monitorViewer->monitorSetting.seriesTrace.count() <= 0){
        QMessageBox::warning(this, tr("Configure Error"), tr("Monitor Trace is not exist."));
        return LMC_COMM_ASK_FAIL_INVALID;
    }

    uchar ucErrorExchange[4];
    memset(ucErrorExchange,0,4);

    uchar ucRet = pServoUnit->monitorOperation_Configure(monitorViewer->monitorSetting,ucErrorExchange,&ucResult);
    switch(ucResult){
    case MONITOR_CONFIGURE_SUCCESS:
    {
        if(ucRet == LMC_COMM_ASK_SUCCESS){
            setMonitorState(MonitorState_Configured);
            monitorViewer->setMonitorViewerState(LMC_Form_Monitor_Viewer::MonitorViewerState_Configured);

            QMessageBox::information(this, tr("Configured successfully."), tr("Monitor Configuration is successfully performed."));
            return LMC_COMM_ASK_SUCCESS;
        }
        else return ucRet;
        break;
    }
    case MONITOR_CONFIGURE_FAIL_Tsample:
    {
        uint unDeviceTsample = 0;
        memcpy(&unDeviceTsample,ucErrorExchange,4);
        QMessageBox::critical(this, tr("Configure Error"), QString(tr("Tsample is not valid.\n  (Unsigned Integer) : (0~%1)")).arg(unDeviceTsample));
        return LMC_COMM_ASK_FAIL_INVALID;
        break;
    }
    case MONITOR_CONFIGURE_FAIL_TraceVariable:
    {
        QString strError;
        strError = QString("Variable Error [No.%1] !\n \nPlease Check %2-th Trace in Table. Firmware dosenot support such trace!").arg((int)ucErrorExchange[0]+1).arg(((int)ucErrorExchange[0])+1);
        QMessageBox::critical(this, tr("Configure Error"), QString(tr("Trace Variable is invalid \n %1")).arg(strError));
        return LMC_COMM_ASK_FAIL_INVALID;
        break;
    }
    case MONITOR_CONFIGURE_FAIL_TooManyTrace:
    {
        QString strError;
        strError = QString("Max Trace Count = %1 \n Max Trace Buffer Size = %2").arg((int)ucErrorExchange[0]).arg(((int)ucErrorExchange[1]));
        QMessageBox::critical(this, tr("Configure Error"), QString(tr("Trace Variable : overflow MaxTraceCounter or MaxTraceBuffer \n %1")).arg(strError));
        return LMC_COMM_ASK_FAIL_INVALID;
        break;
    }
    case MONITOR_CONFIGURE_FAIL_Nsample:
    {
        uint unDeviceLenMax = 0;
        memcpy(&unDeviceLenMax,ucErrorExchange,4);
        QMessageBox::warning(this, tr("Configure Error"), QString(tr("Nsample is not valid.\n (Unsigned Integer) : (0~%1).")).arg(unDeviceLenMax));
        return LMC_COMM_ASK_FAIL_INVALID;
        break;
    }
    case MONITOR_CONFIGURE_FAIL_UNKNOWN:
    {
        QMessageBox::warning(this, tr("Configure Error"), QString(tr("Unknown Error.\n Too Many Trace Variables : maxium = %1.\n Any other invalid settings...")).arg((int)MONITOR_TRACE_COUNT_MAX));
        return LMC_COMM_ASK_FAIL_INVALID;
        break;
    }
    default:
        break;
    }
    return ucRet;
}

uchar LMC_Form_Function_Monitor::beginMonitor()
{
    uchar ucResult = LMC_COMM_ASK_SUCCESS;
    setMonitorState(MonitorState_Monitoring);
    pServoUnit->monitorOperation(ucMonitor_Mode == MONITOR_MODE_ONLINE?PACKET_ID_MONITOR_ONLINE_BEGIN:PACKET_ID_MONITOR_OFFLINE_BEGIN,&ucResult);
    if(ucMonitor_Mode == MONITOR_MODE_ONLINE)
    {
        monitorViewer->setMonitorViewerState(LMC_Form_Monitor_Viewer::MonitorViewerState_DataReceiving);
    }
    else
    {
        monitorViewer->setMonitorViewerState(LMC_Form_Monitor_Viewer::MonitorViewerState_Firmware_Offlineing);
    }
    return ucResult;
}

uchar LMC_Form_Function_Monitor::tryEndMonitor()
{
    uchar ucResult = LMC_COMM_ASK_SUCCESS;
    ucResult =pServoUnit->monitorOperation(ucMonitor_Mode == MONITOR_MODE_ONLINE?PACKET_ID_MONITOR_ONLINE_END:PACKET_ID_MONITOR_OFFLINE_END,&ucResult);
//    setMonitorState(MonitorState_MonitorEnded);
//    monitorViewer->setMonitorViewerState(LMC_Form_Monitor_Viewer::MonitorViewerState_Configured);
    return ucResult;
}

uchar LMC_Form_Function_Monitor::reloadData()
{
    uchar ucResult = LMC_COMM_ASK_SUCCESS;
    if(ucMonitor_Mode == MONITOR_MODE_OFFLINE && getMonitorState() == MonitorState_MonitorEnded)
    {
        setMonitorState(MonitorState_DataUploading);
        ucResult = pServoUnit->monitorOperation(PACKET_ID_MONITOR_OFFLINE_DATA_LOAD,&ucResult);
    }
    else
    {
        ucResult = LMC_COMM_ASK_FAIL_INVALID;
    }
    return ucResult;
}

uchar LMC_Form_Function_Monitor::dataUpload_Undo()
{
    uchar ucResult = LMC_COMM_ASK_SUCCESS;
    if(ucMonitor_Mode == MONITOR_MODE_OFFLINE && getMonitorState() == MonitorState_DataUploading)
    {
        ucResult = pServoUnit->monitorOperation(PACKET_ID_MONITOR_OFFLINE_DATA_END,&ucResult);
        //setMonitorState(MonitorState_MonitorEnded);
        //monitorViewer->setMonitorViewerState(LMC_Form_Monitor_Viewer::MonitorViewerState_Configured);
    }
    else
    {
        ucResult = LMC_COMM_ASK_FAIL_INVALID;
    }
    return ucResult;
}

uchar LMC_Form_Function_Monitor::pauseMonitor()
{
    uchar ucResult = LMC_COMM_ASK_SUCCESS;
    if(getMonitorState() == MonitorState_Monitoring_Paused
        || getMonitorState() == MonitorState_Monitoring)
    {
        setMonitorState(MonitorState_Monitoring_Paused);
        ucResult = pServoUnit->monitorOperation(ucMonitor_Mode == MONITOR_MODE_ONLINE?PACKET_ID_MONITOR_ONLINE_PAUSE:PACKET_ID_MONITOR_OFFLINE_PAUSE,&ucResult);
        if(ucResult == LMC_COMM_ASK_SUCCESS)
        {
            setMonitorState(MonitorState_Monitoring_Paused);
        }
    }
    return ucResult;
}

uchar LMC_Form_Function_Monitor::resumeMonitor()
{
    uchar ucResult = LMC_COMM_ASK_SUCCESS;
    if(getMonitorState() == MonitorState_Monitoring_Paused
        || getMonitorState() == MonitorState_Monitoring)
    {
        ucResult = pServoUnit->monitorOperation(ucMonitor_Mode == MONITOR_MODE_ONLINE?PACKET_ID_MONITOR_ONLINE_RESUME:PACKET_ID_MONITOR_OFFLINE_RESUME,&ucResult);
        if(ucResult == LMC_COMM_ASK_SUCCESS)
        {
            setMonitorState(MonitorState_Monitoring);
        }
    }
    return ucResult;
}

void LMC_Form_Function_Monitor::setMonitorState(MonitorState paraMonitorState)
{
    mutex_MonitorState.lock();

    switch(paraMonitorState){
    case MonitorState_Unconfigured:
        btnConfigure->setEnabled(true);

        btnBegin->setEnabled(false);
        btnEnd->setEnabled(false);

        btnResume->setEnabled(false);
        btnPause->setEnabled(false);

        btnReload->setEnabled(false);
        btnUndoReload->setEnabled(false);

    break;
    case MonitorState_Configured:
        btnConfigure->setEnabled(false);

        btnBegin->setEnabled(true);
        btnEnd->setEnabled(true);

        btnResume->setEnabled(false);
        btnPause->setEnabled(false);

        if(ucMonitor_Mode == MONITOR_MODE_OFFLINE)
        {
            btnReload->setEnabled(true);
            btnUndoReload->setEnabled(true);
        }

        break;
    case MonitorState_Monitoring:
        btnConfigure->setEnabled(false);

        btnBegin->setEnabled(false);
        btnEnd->setEnabled(true);

        btnResume->setEnabled(true);
        btnPause->setEnabled(true);

        btnReload->setEnabled(false);
        btnUndoReload->setEnabled(false);

        break;

    case MonitorState_Monitoring_Paused:
        btnConfigure->setEnabled(false);

        btnBegin->setEnabled(false);
        btnEnd->setEnabled(true);

        btnResume->setEnabled(true);
        btnPause->setEnabled(true);

        btnReload->setEnabled(false);
        btnUndoReload->setEnabled(false);
        break;
    case MonitorState_MonitorEnded:
        btnConfigure->setEnabled(false);

        btnBegin->setEnabled(true);
        btnEnd->setEnabled(true);

        btnResume->setEnabled(false);
        btnPause->setEnabled(false);

        if(ucMonitor_Mode == MONITOR_MODE_OFFLINE)
        {
            btnReload->setEnabled(true);
            btnUndoReload->setEnabled(true);
        }
        break;
    case MonitorState_DataUploading:
        monitorViewer->setMonitorViewerState(LMC_Form_Monitor_Viewer::MonitorViewerState_DataReceiving);
        btnConfigure->setEnabled(false);

        btnBegin->setEnabled(false);
        btnEnd->setEnabled(false);

        btnResume->setEnabled(false);
        btnPause->setEnabled(false);

        if(ucMonitor_Mode == MONITOR_MODE_OFFLINE)
        {
            btnReload->setEnabled(true);
            btnUndoReload->setEnabled(true);
        }
    break;

    default:
    break;
    }
    nMonitorState = paraMonitorState;
    mutex_MonitorState.unlock();
}

LMC_Form_Function_Monitor::MonitorState LMC_Form_Function_Monitor::getMonitorState()
{
    MonitorState nResult;
    mutex_MonitorState.lock();
    nResult = nMonitorState;
    mutex_MonitorState.unlock();
    return nResult;
}

uchar LMC_Form_Function_Monitor::monitorOperation_Received(unsigned char  paraPID, const QByteArray &content)
{
    if(ucMonitor_Mode == MONITOR_MODE_ONLINE)
    {
        if(paraPID == PACKET_ID_MONITOR_ONLINE_DATA){
            if(getMonitorState() == MonitorState_Monitoring || getMonitorState() == MonitorState_Monitoring_Paused)
            {
                monitorViewer->MonitorFIFO_Push(content);
                return LMC_COMM_ASK_SUCCESS;
            }
            else{
                return LMC_COMM_ASK_FAIL_INVALID;
            }
        }
        else if(paraPID == PACKET_ID_MONITOR_ONLINE_DATA_END
                || paraPID == PACKET_ID_MONITOR_ONLINE_END)
        {
            QByteArray baCloned = content;
            emit msgCommData_Received(paraPID,baCloned);
        }
    }
    else if(ucMonitor_Mode == MONITOR_MODE_OFFLINE)
    {
        if(paraPID == PACKET_ID_MONITOR_OFFLINE_CAPTURED_COUNT){
            if(getMonitorState() == MonitorState_Monitoring || getMonitorState() == MonitorState_Monitoring_Paused)
            {
                monitorViewer->MonitorFIFO_Push(content);
                return LMC_COMM_ASK_SUCCESS;
            }
            else{
                return LMC_COMM_ASK_FAIL_INVALID;
            }
        }
        else if(paraPID == PACKET_ID_MONITOR_OFFLINE_DATA){
            if(getMonitorState() == MonitorState_DataUploading)
            {
                monitorViewer->MonitorFIFO_Push(content);
                return LMC_COMM_ASK_SUCCESS;
            }
            else{
                return LMC_COMM_ASK_FAIL_INVALID;
            }
        }
        else if(paraPID == PACKET_ID_MONITOR_OFFLINE_DATA_END
                || paraPID == PACKET_ID_MONITOR_OFFLINE_END)
        {
            QByteArray baCloned = content;
            emit msgCommData_Received(paraPID,baCloned);
        }
    }
    return LMC_COMM_ASK_SUCCESS;
}


