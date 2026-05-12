#include "lmc_form_monitor_viewer.h"
#include "lmc_servo_testbench_defines.h"
#include "combo_colorselect.h"
#include "lmc_widget_trace_option.h"

LMC_Form_Monitor_Viewer::LMC_Form_Monitor_Viewer(QWidget *parent) : QWidget(parent)
{
    pcMonitorData = NULL;
    tableMonitor = new LMC_Table_Monitor();
    timerMonitoring = new QTimer();
    connect(timerMonitoring,SIGNAL(timeout()),this,SLOT(onTimerMonitoring_Timeout()));

    connect(tableMonitor,SIGNAL(msgAskDeleteTrace(uchar)),this,SLOT(onMsgAskDeleteTrace(uchar)));
    connect(tableMonitor,SIGNAL(msgAskInsertTrace(uchar)),this,SLOT(onMsgAskInsertTrace(uchar)));
    connect(tableMonitor,SIGNAL(msgTraceOptionChanged_AmpOffset(uchar/*,double,double*/)),this,SLOT(onMsgTraceOptionChanged_AmpOffset(uchar/*,double,double*/)));
    connect(tableMonitor,SIGNAL(msgTraceOptionChanged_Variable_VarType(uchar)),this,SLOT(onMsgTraceOptionChanged_Variable_VarType(uchar)));
    connect(tableMonitor,SIGNAL(msgTraceOptionChanged_Variable_Color(uchar)),this,SLOT(onMsgTraceOptionChanged_Variable_Color(uchar)));
    connect(tableMonitor,SIGNAL(msgTraceViewChanged(uchar,bool)),this,SLOT(onMsgTraceViewChanged(uchar,bool)));

    connect(this,SIGNAL(msgTempChart_AppendOne(QByteArray)),this,SLOT(onMsgTempChart_AppendOne(QByteArray)));

    chartMonitor = new QChart();
    QValueAxis *axisX = new QValueAxis(this);
    chartMonitor->setAxisX(axisX);
    chartMonitor->setAxisY(new QValueAxis(this));
    connect(axisX,SIGNAL(rangeChanged(qreal,qreal)),this,SLOT(onMsgXRangeChanged(qreal,qreal)));

    groupMonitorOption = new QGroupBox(tr("Monitor Options"),this);
    radioOnline = new QRadioButton(tr("Online"),groupMonitorOption);
    radioOffline = new QRadioButton(tr("Offline"),groupMonitorOption);
    radioOnline->setChecked(true);

    txtTsample = new QLineEdit();
    txtTsample->setValidator(new QRegExpValidator(QRegExp("([0-9])*"),this));

    txtNsample = new QLineEdit();
    txtNsample->setPlaceholderText(tr("0 = infinite"));
    txtNsample->setValidator(new QRegExpValidator(QRegExp("([0-9])*"),this));

    txtNsample_OfflineReceived = new QLineEdit();
    txtNsample_OfflineReceived->setReadOnly(true);
    txtNsample_OfflineReceived->setText(0);

    txtTin = new QLineEdit();
    txtTin->setPlaceholderText(QString(tr("%1ms")).arg(SERVO_Tin_ms_DEFAULT));

    txtNsample_received = new QLineEdit();
    txtNsample_received->setReadOnly(true);

    btnOpenData = new QPushButton(tr("&Open Data"));
    btnOpenData->setShortcut(QKeySequence("Ctrl+O"));
    connect(btnOpenData,SIGNAL(clicked()),this,SLOT(onBtnOpenData()));

    btnSaveData = new QPushButton(tr("&Save Data"));
    btnSaveData->setShortcut(QKeySequence("Ctrl+S"));
    connect(btnSaveData,SIGNAL(clicked()),this,SLOT(onBtnSaveData()));

    btnSaveChart = new QPushButton(tr("&Copy Chart"));
    btnSaveChart->setShortcut(QKeySequence("Ctrl+C"));
    connect(btnSaveChart,SIGNAL(clicked()),this,SLOT(onBtnSaveChart()));

    checkDetailTable = new QCheckBox(tr("Details"));
    connect(checkDetailTable,SIGNAL(stateChanged(int)),this,SLOT(onCheckDetailTable(int)));
    checkAxisXisTime = new QCheckBox(tr("X is Time(ms)"));
    connect(checkAxisXisTime,SIGNAL(stateChanged(int)),this,SLOT(onCheckAxisXisTime(int)));

    checkHEXView = new QCheckBox(tr("Hex View"));
    connect(checkHEXView,SIGNAL(stateChanged(int)),this,SLOT(onCheckHEXView(int)));

    checkDSP_Show = new QCheckBox(tr("Realtime DSP"));
    connect(checkDSP_Show,SIGNAL(stateChanged(int)),this,SLOT(onCheckDSP_Show(int)));

    chartView_TV = new LMC_Widget_ChartView_TV(new LMC_ChartView(chartMonitor));


    makeLayout();
    setMonitorViewerState(MonitorViewerState_Tool_Unloaded);
    updateMonitorSetting(true);
    redrawChart_Table();

    checkDSP_Show->setChecked(Qt::Unchecked);
    onCheckDSP_Show(checkDSP_Show->checkState());
    checkDetailTable->setChecked(Qt::Checked);
    checkHEXView->setChecked(Qt::Unchecked);

    setAcceptDrops(true);
}

LMC_Form_Monitor_Viewer::LMC_Form_Monitor_Viewer(QString fileName):LMC_Form_Monitor_Viewer()
{
    Load_DataFile(fileName);
}

void LMC_Form_Monitor_Viewer::makeLayout()
{    
    QWidget *widgetLeft = new QWidget();
    QHBoxLayout *layout_HA = new QHBoxLayout();
        QVBoxLayout *layout_VB = new QVBoxLayout();
            layout_VB->addWidget(chartView_TV);
            layout_HC = new QHBoxLayout();
                QVBoxLayout *layout_VF = new QVBoxLayout();
                    layout_VF->addWidget(checkAxisXisTime);
                    layout_VF->addWidget(checkDetailTable);
                    layout_VF->addWidget(checkHEXView);
                    layout_VF->addWidget(checkDSP_Show);
                QVBoxLayout *layout_VE = new QVBoxLayout();
                    layout_VE->addWidget(btnOpenData);
                    layout_VE->addWidget(btnSaveData);
                    layout_VE->addWidget(btnSaveChart);
                QGridLayout *layout_GG = new QGridLayout();
                    QHBoxLayout *layout_HH = new QHBoxLayout();
                        layout_HH->addWidget(radioOnline);
                        layout_HH->addWidget(radioOffline);
                layout_GG->addWidget(new QLabel(tr("Monitor Mode")),0,0);
                layout_GG->addLayout(layout_HH,0,1,1,3);
                layout_GG->addWidget(new QLabel(tr("N(Ts=Tin*N)")),1,0);
                layout_GG->addWidget(txtTsample,1,1);
                layout_GG->addWidget(new QLabel(tr("Sample Count")),2,0);
                layout_GG->addWidget(txtNsample,2,1);
                layout_GG->addWidget(new QLabel(tr("Tin(ms)")),3,0);
                layout_GG->addWidget(txtTin,3,1);

                layout_GG->addWidget(new QLabel(tr("Received")),1,2);
                layout_GG->addWidget(txtNsample_received,1,3);

                layout_GG->addWidget(new QLabel(tr("Offlined")),2,2);
                layout_GG->addWidget(txtNsample_OfflineReceived,2,3);

                groupMonitorOption->setLayout(layout_GG);
                layout_HC->addWidget(groupMonitorOption);
                layout_HC->addSpacing(10);
                layout_HC->addStretch(0);
                layout_HC->addLayout(layout_VF);
                layout_HC->addLayout(layout_VE);

            layout_VB->addLayout(layout_HC);

            widgetLeft->setLayout(layout_VB);
            QSplitter *splitter = new QSplitter(this);
            splitter->addWidget(widgetLeft);
            splitter->setCollapsible(0,false);
            splitter->addWidget(tableMonitor);
        layout_HA->addWidget(splitter);
    setLayout(layout_HA);
    setWindowTitle(tr("Monitor Data Viewer"));
}
void LMC_Form_Monitor_Viewer::clearMonitorViewer()
{
    while(0<monitorSetting.seriesTrace.count()){
        removeTrace(0);
    }
    tableMonitor->removeDataArea();
    MONITOR_SETTING newMonitorSetting;
    monitorSetting = newMonitorSetting;
    updateMonitorSetting(true);
    calculateChartAxisT_variables();
    chartMonitor->setTitle("");
    setMonitorViewerState(MonitorViewerState_Tool_Unloaded);
}

void LMC_Form_Monitor_Viewer::onBtnOpenData()
{
    if(monitorViewerState == MonitorViewerState_Tool_Loaded)
    {//close operation
        clearMonitorViewer();
    }
    else if(monitorViewerState == MonitorViewerState_Tool_Unloaded)
    {//Open operation
        QString fileName = QFileDialog::getOpenFileName(NULL, tr("Open Monitor Data"), (strLastDataFileName == "" ?QDir::currentPath():strLastDataFileName),tr("Excel Monitored Data(*.MONI *.CSV)"));
        if (fileName.isEmpty())  return;
        Load_DataFile(fileName);
    }
}

void LMC_Form_Monitor_Viewer::onBtnSaveData()
{
    if(monitorViewerState != MonitorViewerState_Tool_Loaded
            && monitorViewerState != MonitorViewerState_Configured
            && monitorViewerState != MonitorViewerState_DataReceived
            ) return ;

    QString str_Dir_Name_Expected = QString("Monitor_")+QDate::currentDate().toString("yy_MM_dd_")+ QTime::currentTime().toString("hh_mm_ss");
    if(!strFileSaved_Before.isEmpty() && QFileInfo(strFileSaved_Before).absoluteDir().exists())
    {
        str_Dir_Name_Expected = QFileInfo(strFileSaved_Before).absolutePath() +QString("\\") + str_Dir_Name_Expected;
    }
    else
    {
        str_Dir_Name_Expected = QDir::currentPath() +QString("\\") + str_Dir_Name_Expected;
    }

    QString fileName = QFileDialog::getSaveFileName(NULL, tr("Save Monitor Data"),str_Dir_Name_Expected,tr("LMC Monitored Data(*.MONI);;Excel files (*.CSV)"));

    if (fileName.isEmpty())  return;

    if(Save_DataFile(fileName))
    {
        strFileSaved_Before = fileName;
    }
}

void LMC_Form_Monitor_Viewer::onBtnSaveChart()
{
    QRect viewport = chartView_TV->chartView->viewport()->rect();
    QImage imgChart(chartView_TV->chartView->viewport()->size(),QImage::Format_RGB16);
    imgChart.fill(QColor(200,200,230,0));
    QPainter painterChart(&imgChart);
    chartView_TV->chartView->render(&painterChart);
    chartView_TV->chartView->render(&painterChart,viewport);

    QMimeData *data = new QMimeData;
    data->setImageData(imgChart);
    QClipboard *clipboard = QGuiApplication::clipboard();
    clipboard->setMimeData(data);

    QFile fileSave;

    QString str_Dir_Name_Expected = QString("Monitor_")+QDate::currentDate().toString("yy_MM_dd_")+ QTime::currentTime().toString("hh_mm_ss");
    if(!strFileSaved_Before.isEmpty() && QFileInfo(strFileSaved_Before).absoluteDir().exists())
    {
        str_Dir_Name_Expected = QFileInfo(strFileSaved_Before).absolutePath() +QString("\\") + str_Dir_Name_Expected;
    }
    else
    {
        str_Dir_Name_Expected = QDir::currentPath() + QString("\\") + str_Dir_Name_Expected;
    }

    QString fileName = QFileDialog::getSaveFileName(this, tr("Save Chart Image File"),str_Dir_Name_Expected,tr("Image File (*.png)"));
    if (fileName.isEmpty())  return;
    fileSave.setFileName(fileName);
    if (!fileSave.open(QFile::WriteOnly)) {
        QMessageBox::critical(this, tr("File Open Error"),tr("Can not Create File!"));
        return;
    }
    strFileSaved_Before = fileName;

    if(!imgChart.save(&fileSave, "PNG")){
        QMessageBox::critical(this, tr("File Save Error"),tr("Can not Save File!\n Codec Error."));
        return;
    }

}

void LMC_Form_Monitor_Viewer::onTimerMonitoring_Timeout()
{
    if(monitorViewerState == MonitorViewerState_DataReceiving)
    {
        txtNsample_received->setText(QString(tr("%1")).arg(monitorSetting.ulNsample_received));
    }
    else if(monitorViewerState == MonitorViewerState_Firmware_Offlineing)
    {
        txtNsample_OfflineReceived->setText(QString(tr("%1")).arg(monitorSetting.ulNsample_OffliningReceived));
    }
}

void LMC_Form_Monitor_Viewer::updateMonitorSetting(bool bDirection)
{
    bool bResult;
    if(bDirection){
       if(monitorSetting.ucMonitorMode == MONITOR_MODE_ONLINE) radioOnline->setChecked(true);
       else radioOffline->setChecked(true);
       txtTsample->setText(QString("%1").arg(monitorSetting.usTsample));
       txtTin->setText(QString("%1").arg(monitorSetting.fTin));
       txtNsample->setText(QString("%1").arg(monitorSetting.ulNsample));
       txtNsample_received->setText(QString("%1").arg(monitorSetting.ulNsample_received));
       txtNsample_OfflineReceived->setText(QString("%1").arg(monitorSetting.ulNsample_OffliningReceived));

       while(list_ChartSeries.count()>0)
       {
           chartMonitor->removeSeries(list_ChartSeries.at(0));
           delete list_ChartSeries.takeAt(0);
       }

       tableMonitor->removeDataArea();
       tableMonitor->setColumnCount(0);

       for(int nCol = 0;nCol<monitorSetting.seriesTrace.count();nCol++){
           insertTrace(nCol);
           tableMonitor->setTraceOption(nCol,monitorSetting.seriesTrace.at(nCol));
       }
    }
    else{
       if(radioOnline->isChecked()) monitorSetting.ucMonitorMode = MONITOR_MODE_ONLINE;
       else{
           radioOffline->setChecked(true);
           monitorSetting.ucMonitorMode = MONITOR_MODE_OFFLINE;
       }
       monitorSetting.usTsample = txtTsample->text().toUShort(&bResult);
       if(!bResult || monitorSetting.usTsample<1){
           monitorSetting.usTsample = 100;
           txtTsample->setText(QString("%1").arg(monitorSetting.usTsample));
       }

       monitorSetting.fTin =  txtTin->text().toFloat(&bResult);
       if(!bResult || monitorSetting.fTin <= 0) {
           monitorSetting.fTin = SERVO_Tin_ms_DEFAULT;
           txtTin->setText(QString("%1").arg(monitorSetting.fTin));
       }

       monitorSetting.ulNsample = txtNsample->text().toUInt(&bResult);
       if(!bResult ){
         monitorSetting.ulNsample = 100000;
         txtNsample->setText(QString("%1").arg(monitorSetting.ulNsample));
       }

       monitorSetting.ulNsample_received = txtNsample_received->text().toUInt(&bResult);
       if(!bResult ){
         monitorSetting.ulNsample_received = 0;
         txtNsample->setText(QString("%1").arg(monitorSetting.ulNsample_received));
       }

       monitorSetting.ulNsample_OffliningReceived = txtNsample_OfflineReceived->text().toUInt(&bResult);
       if(!bResult ){
         monitorSetting.ulNsample_OffliningReceived = 0;
         txtNsample_OfflineReceived->setText(QString("%1").arg(monitorSetting.ulNsample_OffliningReceived));
       }

       monitorSetting.seriesTrace.clear();
       for(int nCol = 0;nCol<tableMonitor->columnCount();nCol++){
           monitorSetting.seriesTrace.append(tableMonitor->getTraceOption(nCol));
       }
    }
}

uchar LMC_Form_Monitor_Viewer::processMonitorData()
{

    float fXAxisWeight = 1;
    if(checkAxisXisTime->isChecked()) fXAxisWeight = monitorSetting.fTin;
    redrawChart_Table();
    update_DSP_Global();
    onCheckDSP_Show(checkDSP_Show->checkState());

    chartMonitor->axisX()->setRange(0,fXAxisWeight*monitorSetting.ulNsample_received*1.2);
    return LMC_COMM_ASK_SUCCESS;
}

void LMC_Form_Monitor_Viewer::insertTrace(uchar ucTraceNo)
{
    if(tableMonitor->columnCount() >= 0xFF){
        QMessageBox::critical(this,tr("Create New Trace Error!"),tr("Can not create new Trace Option because table is full."));
        return;
    }
    QLineSeries *pNewLineSeries = new QLineSeries();
    pNewLineSeries->setName("New Trace");
    foreach(QAbstractSeries *series,list_ChartSeries){
        chartMonitor->removeSeries(series);
    }
    list_ChartSeries.insert(ucTraceNo,pNewLineSeries);
    foreach(QAbstractSeries *series,list_ChartSeries){
        chartMonitor->addSeries(series);
        chartMonitor->setAxisX(chartMonitor->axisX(), series);
        chartMonitor->setAxisY(chartMonitor->axisY(), series);
    }
    tableMonitor->insertTrace(ucTraceNo);
}

void LMC_Form_Monitor_Viewer::removeTrace(uchar ucTraceNo)
{
    chartMonitor->removeSeries(list_ChartSeries.at(ucTraceNo));
    delete list_ChartSeries.takeAt(ucTraceNo);
    tableMonitor->removeTrace(ucTraceNo);
    updateMonitorSetting(false);
}

void LMC_Form_Monitor_Viewer::onMsgAskInsertTrace(uchar ucTraceNo)
{
    if(monitorViewerState != MonitorViewerState_Unconfigured) return;
    insertTrace(ucTraceNo);
}

void LMC_Form_Monitor_Viewer::onMsgAskDeleteTrace(uchar ucTraceNo)
{
    if(monitorViewerState != MonitorViewerState_Unconfigured ) return;
    removeTrace(ucTraceNo);
}

void LMC_Form_Monitor_Viewer::onMsgTraceOptionChanged_Variable_VarType(uchar ucTraceIndex)
{
    if(monitorViewerState != MonitorViewerState_Unconfigured && monitorViewerState != MonitorViewerState_Tool_Loaded && monitorViewerState != MonitorViewerState_Tool_Unloaded) return;
    QString strTraceName;
    TRACE_OPTION optionTemp =  tableMonitor->getTraceOption(ucTraceIndex);
    if(optionTemp.strComment.trimmed().isEmpty())
    {
        strTraceName.append(LMC_MonitorVar2String(tableMonitor->getTraceOption(ucTraceIndex).ucTraceID));
        strTraceName.append("   ");
        strTraceName.append(LMC_VarType2String(tableMonitor->getTraceOption(ucTraceIndex).ucTraceVarType));
    }
    else{
        strTraceName.append(optionTemp.strComment);
    }

    list_ChartSeries.at(ucTraceIndex)->setName(strTraceName);
}

void LMC_Form_Monitor_Viewer::onMsgTraceOptionChanged_AmpOffset(uchar ucTraceIndex/*,double dAmplitude, double dOffset*/)
{
    if(monitorViewerState == MonitorViewerState_Configured || monitorViewerState == MonitorViewerState_Tool_Loaded
            || monitorViewerState == MonitorViewerState_DataReceived ){
        redrawOneTrace(ucTraceIndex);
    }
}

void LMC_Form_Monitor_Viewer::onMsgTraceViewChanged(uchar ucTraceIndex,bool bViewState)
{
    list_ChartSeries.at(ucTraceIndex)->setVisible(bViewState);
}

void LMC_Form_Monitor_Viewer::onMsgTraceOptionChanged_Variable_Color(uchar ucTraceIndex)
{
    list_ChartSeries.at(ucTraceIndex)->setColor(Combo_ColorSelect::getTraceColorAt(tableMonitor->getTraceOption(ucTraceIndex).ucTraceColor));
}

void LMC_Form_Monitor_Viewer::onCheckAxisXisTime(int nCheckState)
{
   qreal max = (static_cast<QValueAxis *>(chartMonitor->axisX()))->max();
   qreal min = (static_cast<QValueAxis *>(chartMonitor->axisX()))->min();
   if(nCheckState == Qt::Checked){
        max *= (monitorSetting.fTin*monitorSetting.usTsample);
        min *= (monitorSetting.fTin*monitorSetting.usTsample);
    }
    else{
       max /= (monitorSetting.fTin*monitorSetting.usTsample);
       min /= (monitorSetting.fTin*monitorSetting.usTsample);
    }
   (static_cast<QValueAxis *>(chartMonitor->axisX()))->setRange(min,max);
}

void LMC_Form_Monitor_Viewer::onCheckHEXView(int nCheckState)
{
    updateTableData();
}

void LMC_Form_Monitor_Viewer::onCheckDSP_Show(int nCheckState)
{
    if(nCheckState == Qt::Checked)
    {
        for(int nCol = 0;nCol<tableMonitor->columnCount();nCol++)
        {
            ((LMC_Widget_Trace_Option*)(tableMonitor->cellWidget(0,nCol)))->setDSP_View(true);
        }
        tableMonitor->setRowHeight(0,630);
    }
    else
    {
        for(int nCol = 0;nCol<tableMonitor->columnCount();nCol++){
            ((LMC_Widget_Trace_Option*)(tableMonitor->cellWidget(0,nCol)))->setDSP_View(false);
        }
        tableMonitor->setRowHeight(0,200);
    }
}

void LMC_Form_Monitor_Viewer::onCheckDetailTable(int )
{
    updateTableData();
}

void LMC_Form_Monitor_Viewer::redrawOneTrace(uchar ucTraceIndex)
{
    double dAmplitude = tableMonitor->getTraceOption(ucTraceIndex).dAmplitude;
    double dOffset = tableMonitor->getTraceOption(ucTraceIndex).dOffset;

    list_ChartSeries.at(ucTraceIndex)->clear();
    QVector<QPointF> points;
    int nPointNo;
    int nDataPointer;
    float fXAxisWeight = 1;
    if(checkAxisXisTime->isChecked()) fXAxisWeight =  monitorSetting.fTin*monitorSetting.usTsample;
    uchar ucVariableType = monitorSetting.seriesTrace.at(ucTraceIndex).ucTraceVarType;
    int nInGroupPointer = getSizeOfTraces(monitorSetting,ucTraceIndex);
    for(nPointNo = 0;nPointNo<nChartPointCount;nPointNo++){
        nDataPointer = (nChartPointStartNo+nPointNo*nChartPointResolution)*monitorSetting.usSizeOfSingleDataFrame+nInGroupPointer;
        points.append(QPointF((nChartPointStartNo+nPointNo*nChartPointResolution)*fXAxisWeight,dOffset+dAmplitude*LMC_VarPtr2_Float(pcMonitorData+nDataPointer,ucVariableType)));
    }
    list_ChartSeries.at(ucTraceIndex)->replace(points);
}

void LMC_Form_Monitor_Viewer::updateTableData()
{
    tableMonitor->removeDataArea();
    if(checkDetailTable->isChecked())
    {
        int nPointNo;
        tableMonitor->setRowCount(nChartPointCount+1);
        for(nPointNo = 0;nPointNo<nChartPointCount;nPointNo++)
        {
            tableMonitor->setVerticalHeaderItem(1+nPointNo,new QTableWidgetItem(QString(tr("%1")).arg(nChartPointStartNo+nPointNo*nChartPointResolution)));
            int nDataPointer = (nChartPointStartNo+nPointNo*nChartPointResolution)*monitorSetting.usSizeOfSingleDataFrame;
            for(uchar ucTraceIndex = 0; ucTraceIndex<monitorSetting.seriesTrace.count();ucTraceIndex++)
            {
                QString strValue;
                if(checkHEXView->isChecked())
                {
                    strValue = LMC_Var2StringHEX(pcMonitorData+nDataPointer,monitorSetting.seriesTrace.at(ucTraceIndex).ucTraceVarType);
                }
                else
                {
                    strValue = LMC_Var2String(pcMonitorData+nDataPointer,monitorSetting.seriesTrace.at(ucTraceIndex).ucTraceVarType);
                }
                tableMonitor->setItem(1+nPointNo,ucTraceIndex,new QTableWidgetItem(strValue));
                nDataPointer += sizeOfVarType(monitorSetting.seriesTrace.at(ucTraceIndex).ucTraceVarType);
            }
        }
    }
}

void LMC_Form_Monitor_Viewer::update_DSP_Local()
{
    int nPointNo;
    int nPoints_in_Local = nChartPointResolution*nChartPointCount;
    int nDataOffset = 0;
    for(uchar ucTraceIndex = 0; ucTraceIndex<monitorSetting.seriesTrace.count();ucTraceIndex++)
    {

        float fSum = 0.0f;
        float fSqrSum = 0.0f;
        float fMin = 0.0f;
        float fMax = 0.0f;
        float fDist = 0.0f;
        int nMax_At = -1;
        int nMin_At = -1;

        for(nPointNo = 0;nPointNo<nPoints_in_Local;nPointNo++)
        {
            int nDataPointer = (nChartPointStartNo+nPointNo)*monitorSetting.usSizeOfSingleDataFrame;
            float fValue = LMC_Var2Float(pcMonitorData+nDataPointer+nDataOffset,monitorSetting.seriesTrace.at(ucTraceIndex).ucTraceVarType);

            fSum += fValue;
            fSqrSum += (fValue*fValue);

            if(nPointNo == 0)
            {
                nMax_At = nChartPointStartNo;
                fMax = fValue;

                nMin_At = nChartPointStartNo;
                fMin = fValue;
            }
            else
            {
                if(fMax < fValue){fMax = fValue; nMax_At = nChartPointStartNo+nPointNo;}
                if(fMin > fValue){fMin = fValue; nMin_At = nChartPointStartNo+nPointNo;}
            }

            if(nPointNo+1 == nPoints_in_Local)
            {
                fSum /= nPoints_in_Local;
                fSqrSum /= nPoints_in_Local;
                fSqrSum = qSqrt(fSqrSum);
                fDist = 0.0f;
                for(nPointNo = 0;nPointNo<nPoints_in_Local;nPointNo++)
                {
                    int nDataPointer = (nChartPointStartNo+nPointNo)*monitorSetting.usSizeOfSingleDataFrame;
                    float fValue = LMC_Var2Float(pcMonitorData+nDataPointer+nDataOffset,monitorSetting.seriesTrace.at(ucTraceIndex).ucTraceVarType);

                    fDist +=  ((fValue-fSum)*(fValue-fSum));
                }
                fDist = qSqrt(fDist/nPoints_in_Local);
            }
        }

        ((LMC_Widget_Trace_Option*)(tableMonitor->cellWidget(0,ucTraceIndex)))->txt_DSP_AVR_LOCAL->setText(QString("%1").arg(fSum));
        ((LMC_Widget_Trace_Option*)(tableMonitor->cellWidget(0,ucTraceIndex)))->txt_DSP_SqrAVR_LOCAL->setText(QString("%1").arg(fSqrSum));
        ((LMC_Widget_Trace_Option*)(tableMonitor->cellWidget(0,ucTraceIndex)))->txt_DSP_MIN_LOCAL->setText(QString("%1 [%2]").arg(fMin).arg(nMin_At));
        ((LMC_Widget_Trace_Option*)(tableMonitor->cellWidget(0,ucTraceIndex)))->txt_DSP_MAX_LOCAL->setText(QString("%1 [%2]").arg(fMax).arg(nMax_At));
        ((LMC_Widget_Trace_Option*)(tableMonitor->cellWidget(0,ucTraceIndex)))->txt_DSP_DIST_LOCAL->setText(QString("%1").arg(fDist));

        nDataOffset += sizeOfVarType(monitorSetting.seriesTrace.at(ucTraceIndex).ucTraceVarType);

    }
}

void LMC_Form_Monitor_Viewer::update_DSP_Global()
{
    int nPointNo;
    int nPoints_in_Local = monitorSetting.ulNsample_received;
    int nDataOffset = 0;
    for(uchar ucTraceIndex = 0; ucTraceIndex<monitorSetting.seriesTrace.count();ucTraceIndex++)
    {

        float fSum = 0.0f;
        float fSqrSum = 0.0f;
        float fMin = 0.0f;
        float fMax = 0.0f;
        float fDist = 0.0f;
        int nMax_At = -1;
        int nMin_At = -1;

        for(nPointNo = 0;nPointNo<nPoints_in_Local;nPointNo++)
        {
            int nDataPointer = (nPointNo)*monitorSetting.usSizeOfSingleDataFrame;
            float fValue = LMC_Var2Float(pcMonitorData+nDataPointer+nDataOffset,monitorSetting.seriesTrace.at(ucTraceIndex).ucTraceVarType);

            fSum += fValue;
            fSqrSum += (fValue*fValue);

            if(nPointNo == 0)
            {
                nMax_At = nChartPointStartNo;
                fMax = fValue;

                nMin_At = nChartPointStartNo;
                fMin = fValue;
            }
            else
            {
                if(fMax < fValue){fMax = fValue; nMax_At = nChartPointStartNo+nPointNo;}
                if(fMin > fValue){fMin = fValue; nMin_At = nChartPointStartNo+nPointNo;}
            }

            if(nPointNo+1 == nPoints_in_Local)
            {
                fSum /= nPoints_in_Local;
                fSqrSum /= nPoints_in_Local;
                fSqrSum = qSqrt(fSqrSum);
                fDist = 0.0f;
                for(nPointNo = 0;nPointNo<nPoints_in_Local;nPointNo++)
                {
                    int nDataPointer = (nPointNo)*monitorSetting.usSizeOfSingleDataFrame;
                    float fValue = LMC_Var2Float(pcMonitorData+nDataPointer+nDataOffset,monitorSetting.seriesTrace.at(ucTraceIndex).ucTraceVarType);

                    fDist +=  ((fValue-fSum)*(fValue-fSum));
                }
                fDist = qSqrt(fDist/nPoints_in_Local);
            }
        }

        ((LMC_Widget_Trace_Option*)(tableMonitor->cellWidget(0,ucTraceIndex)))->txt_DSP_AVR_ALL->setText(QString("%1").arg(fSum));
        ((LMC_Widget_Trace_Option*)(tableMonitor->cellWidget(0,ucTraceIndex)))->txt_DSP_SqrAVR_ALL->setText(QString("%1").arg(fSqrSum));
        ((LMC_Widget_Trace_Option*)(tableMonitor->cellWidget(0,ucTraceIndex)))->txt_DSP_MIN_ALL->setText(QString("%1 [%2]").arg(fMin).arg(nMin_At));
        ((LMC_Widget_Trace_Option*)(tableMonitor->cellWidget(0,ucTraceIndex)))->txt_DSP_MAX_ALL->setText(QString("%1 [%2]").arg(fMax).arg(nMax_At));
        ((LMC_Widget_Trace_Option*)(tableMonitor->cellWidget(0,ucTraceIndex)))->txt_DSP_DIST_ALL->setText(QString("%1").arg(fDist));

        nDataOffset += sizeOfVarType(monitorSetting.seriesTrace.at(ucTraceIndex).ucTraceVarType);
    }
}

void LMC_Form_Monitor_Viewer::calculateChartAxisT_variables()
{
    qreal max = (static_cast<QValueAxis *>(chartMonitor->axisX()))->max();
    qreal min = (static_cast<QValueAxis *>(chartMonitor->axisX()))->min();
    if(checkAxisXisTime->isChecked())
    {
        min /= (monitorSetting.fTin*monitorSetting.usTsample);
        max /= (monitorSetting.fTin*monitorSetting.usTsample);
    }
    qreal delta_range = (max - min);
    delta_range /= LMC_MONITOR_XYSeries_Points_Max;
    nChartPointResolution = delta_range;
    if(nChartPointResolution<=0) nChartPointResolution=1;
    if(nChartPointResolution<delta_range) nChartPointResolution++;
    if(max <= 0){
        nChartPointStartNo = 0;
        nChartPointCount = 0;
        return;
    }
    if(min < 0)    {
        nChartPointStartNo = 0;
    }
    else{
        nChartPointStartNo = min;
        if(nChartPointStartNo > min) nChartPointStartNo--;
        if(nChartPointStartNo < 0) nChartPointStartNo = 0;
    }
    int nEndNo = max;
    while(nEndNo < max)
    {
        nEndNo++;
    }
    if(nEndNo < nChartPointStartNo)  nEndNo = nChartPointStartNo;

    if(nChartPointStartNo >= (int)monitorSetting.ulNsample_received){
        nChartPointCount = 0;
        return ;
    }
    if(nEndNo > (int)monitorSetting.ulNsample_received) nEndNo = monitorSetting.ulNsample_received;
    if(nEndNo < nChartPointStartNo){
        nChartPointCount = 0;
        return;
    }
    nChartPointCount = (nEndNo - nChartPointStartNo)/nChartPointResolution;
    if(nChartPointStartNo+nChartPointCount*nChartPointResolution+nChartPointResolution <= (int)monitorSetting.ulNsample_received) nChartPointCount++;
    return;
}

void LMC_Form_Monitor_Viewer::setMonitorViewerState(MonitorViewerState paraMonitorVieweState)
{
    timerMonitoring->stop();
    switch(paraMonitorVieweState){
    case MonitorViewerState_Tool_Unloaded:

        btnOpenData->setText(tr("&Open Data"));
        btnOpenData->setShortcut(QKeySequence("Ctrl+O"));

        groupMonitorOption->setEnabled(false);
        tableMonitor->setUnlocked(false);
        btnOpenData->setEnabled(true);
        btnSaveData->setEnabled(false);
        btnSaveChart->setEnabled(true);
        break;
    case MonitorViewerState_Tool_Loaded:

        btnOpenData->setText(tr("Cl&ose Data"));
        btnOpenData->setShortcut(QKeySequence("Ctrl+O"));

        groupMonitorOption->setEnabled(false);
        tableMonitor->setUnlocked(false);
        btnOpenData->setEnabled(true);
        btnSaveData->setEnabled(true);
        btnSaveChart->setEnabled(true);
        break;
    case MonitorViewerState_Unconfigured:
        groupMonitorOption->setEnabled(true);
        tableMonitor->setUnlocked(true);
        btnOpenData->setEnabled(false);
        btnSaveData->setEnabled(false);
        btnSaveChart->setEnabled(false);

        monitorSetting.ulNsample_received  = 0;
        txtNsample_received->setText(QString(tr("%1")).arg(monitorSetting.ulNsample_received));

        calculateChartAxisT_variables();
        if(pcMonitorData != NULL) {
            delete [] pcMonitorData;
            pcMonitorData = NULL;
        }
        break;
    case MonitorViewerState_Configured:
        groupMonitorOption->setEnabled(false);
        tableMonitor->setUnlocked(false);
        btnOpenData->setEnabled(false);
        btnSaveData->setEnabled(false);
        btnSaveChart->setEnabled(false);

        monitorSetting.ulNsample_received  = 0;
        txtNsample_received->setText(QString(tr("%1")).arg(monitorSetting.ulNsample_received));

        monitorSetting.usSizeOfSingleDataFrame = getSizeOfTraces(monitorSetting);
        prepare_TempChart();
        pcMonitorData = new char[monitorSetting.usSizeOfSingleDataFrame*monitorSetting.ulNsample];

        break;
    case MonitorViewerState_DataReceiving:
        ulFIFO_Pointer_Write = 0;
        ulFIFO_Pointer_Read = 0;
        timerMonitoring->start(100);
        foreach(QLineSeries *series,list_ChartSeries)series->clear();
        tableMonitor->removeDataArea();
        groupMonitorOption->setEnabled(false);
        tableMonitor->setUnlocked(false);
        btnOpenData->setEnabled(false);
        btnSaveData->setEnabled(false);
        btnSaveChart->setEnabled(false);
        checkAxisXisTime->setChecked(Qt::Unchecked);
        monitorSetting.ulNsample_received  = 0;
        (static_cast<QValueAxis *>(chartMonitor->axisX())->setRange(0,LMC_MONITOR_TempXYSeries_Points_MAX+((int)(LMC_MONITOR_TempXYSeries_Points_MAX/10)*2)));
        break;
    case MonitorViewerState_DataReceived:
        groupMonitorOption->setEnabled(false);
        tableMonitor->setUnlocked(false);
        btnOpenData->setEnabled(false);
        btnSaveData->setEnabled(true);
        btnSaveChart->setEnabled(true);
        txtNsample_received->setText(QString(tr("%1")).arg(monitorSetting.ulNsample_received));
        break;
    case MonitorViewerState_Firmware_Offlineing:
        groupMonitorOption->setEnabled(false);
        tableMonitor->setUnlocked(false);
        btnOpenData->setEnabled(false);
        btnSaveData->setEnabled(false);
        btnSaveChart->setEnabled(false);

        monitorSetting.ulNsample_received  = 0;
        txtNsample_received->setText(QString(tr("%1")).arg(monitorSetting.ulNsample_received));

        monitorSetting.ulNsample_OffliningReceived = 0;
        txtNsample_OfflineReceived->setText(QString(tr("%1")).arg(monitorSetting.ulNsample_OffliningReceived));

        timerMonitoring->start(100);
    case MonitorViewerState_Firmware_OfflineEnded:
        groupMonitorOption->setEnabled(false);
        tableMonitor->setUnlocked(false);
        btnOpenData->setEnabled(false);
        btnSaveData->setEnabled(false);
        btnSaveChart->setEnabled(false);
        txtNsample_OfflineReceived->setText(QString(tr("%1")).arg(monitorSetting.ulNsample_OffliningReceived));
        break;
    default:
        groupMonitorOption->setEnabled(false);
        tableMonitor->setUnlocked(false);
        btnOpenData->setEnabled(false);
        btnSaveData->setEnabled(false);
        btnSaveChart->setEnabled(false);
        break;
    }
    monitorViewerState = paraMonitorVieweState;
}

int LMC_Form_Monitor_Viewer::MonitorFIFO_Push(const QByteArray &content)
{
    if(monitorSetting.ucMonitorMode == MONITOR_MODE_OFFLINE &&
            (monitorViewerState == MonitorViewerState_Firmware_Offlineing))
    {
        if(content.length() == 13)
        {
            uchar ucEndCode = 0;
            int nAsked  = 0;
            int nDeviceCaptured = 0;
            int nSRAM_Captured = 0;
            memcpy(&ucEndCode,content.constData(),1);
            memcpy(&nAsked,content.constData()+1,4);
            memcpy(&nDeviceCaptured,content.constData()+5,4);
            memcpy(&nSRAM_Captured,content.constData()+9,4);
            monitorSetting.ulNsample_OffliningReceived = nDeviceCaptured;
        }
    }
    else if(monitorViewerState == MonitorViewerState_DataReceiving)
    {
        if(content.length() == monitorSetting.usSizeOfSingleDataFrame)
        {
            memcpy(pcMonitorData+ulFIFO_Pointer_Write*monitorSetting.usSizeOfSingleDataFrame,content.constData(),monitorSetting.usSizeOfSingleDataFrame);
            monitorSetting.ulNsample_received++;
            ulFIFO_Pointer_Write++;
            if(nTempChartSampling_Counter == 0){
                QByteArray baCloned = content;
                emit msgTempChart_AppendOne(baCloned);
            }
            nTempChartSampling_Counter++; if(nTempChartSampling_Counter >= nTempChartSampling) nTempChartSampling_Counter = 0;

            return 1;
        }
    }
    return 0;
}

int LMC_Form_Monitor_Viewer::MonitorFIFO_Pop(void *ptrData)
{
    if(ulFIFO_Pointer_Read >= ulFIFO_Pointer_Write) return 0;
    memcpy(ptrData,pcMonitorData+ulFIFO_Pointer_Read*monitorSetting.usSizeOfSingleDataFrame,monitorSetting.usSizeOfSingleDataFrame);
    ulFIFO_Pointer_Read++;
    return 1;
}

int LMC_Form_Monitor_Viewer::MonitorFIFO_Get_At(void *ptrData,unsigned long ulAt)
{
    if(ulAt >= ulFIFO_Pointer_Write) return 0;
    memcpy(ptrData,pcMonitorData+ulAt*monitorSetting.usSizeOfSingleDataFrame,monitorSetting.usSizeOfSingleDataFrame);
    return 1;
}

void LMC_Form_Monitor_Viewer::dragEnterEvent(QDragEnterEvent *event)
{
    if(
            monitorViewerState == MonitorViewerState_Tool_Loaded
            || monitorViewerState == MonitorViewerState_Tool_Unloaded)
    {//Open operation
        if (event->mimeData()->hasUrls())  event->acceptProposedAction();
    }
}

void LMC_Form_Monitor_Viewer::dropEvent(QDropEvent *event)
{
    if(
            monitorViewerState == MonitorViewerState_Tool_Loaded
            || monitorViewerState == MonitorViewerState_Tool_Unloaded)
    {//Open operation
        if (event->mimeData()->hasUrls()) {
            foreach (QUrl url, event->mimeData()->urls())
            {
                //event->acceptProposedAction();
                QString fileName = url.toLocalFile();
                //QString fileName = url.toString();

                if (fileName.isEmpty())  return;

                if(monitorViewerState == MonitorViewerState_Tool_Loaded)
                {//close operation
                    clearMonitorViewer();
                }

                if(monitorViewerState == MonitorViewerState_Tool_Unloaded)
                {//Open operation
                    if(Load_DataFile(fileName))
                    {
                        break;
                    }
                }
            }
        }
    }
}

int LMC_Form_Monitor_Viewer::getSizeOfTraces(const MONITOR_SETTING &paraMonitorSetting, int nVarIndex)
{
    if(nVarIndex < 0) nVarIndex = paraMonitorSetting.seriesTrace.count();
    int nRet = 0;
    for(int nNo = 0;nNo < nVarIndex;nNo++){
        nRet += sizeOfVarType(paraMonitorSetting.seriesTrace.at(nNo).ucTraceVarType);
    }
    return nRet;
}

void LMC_Form_Monitor_Viewer::redrawChart_Table(){
    calculateChartAxisT_variables();
    updateTableData();
    update_DSP_Local();
    for(uchar ucTraceIndex = 0 ;ucTraceIndex< monitorSetting.seriesTrace.count(); ucTraceIndex++){
        redrawOneTrace(ucTraceIndex);
    }
}

int LMC_Form_Monitor_Viewer::prepare_TempChart()
{
    nTempChartSampling = (LMC_MONITOR_TempXYSeries_floatingTime_s*1000/monitorSetting.fTin/monitorSetting.usTsample)/LMC_MONITOR_TempXYSeries_Points_MAX;
    nTempChartSampling_Counter = 0;
    return LMC_COMM_ASK_SUCCESS;
}

int LMC_Form_Monitor_Viewer::Load_DataFile(QString fileName)
{
    QFile fileLoad;
    fileLoad.setFileName(fileName);

    if(
            QFileInfo(fileLoad).suffix().toUpper() == QString("CSV")
        || QFileInfo(fileLoad).suffix().toUpper() == QString("MONI")
      )
    {
        if (!fileLoad.open(QFile::ReadOnly)){
            QMessageBox::critical(NULL, tr("File Open Error"),tr("Cannot Open File!"));
            return 0;
        }

        QTextStream fileStream(&fileLoad);
        monitorSetting.seriesTrace.clear();

        bool bResult = false;
        QString line;
        if(!fileStream.atEnd())
        {
            line = fileStream.readLine();
            if(line.split(',').at(1) == "LMC_MONITOR_FILE_CSV_FORMAT_2022")
            {
                if(!fileStream.atEnd())
                {
                    line = fileStream.readLine();
                    monitorSetting.ucMonitorMode = static_cast<QString>(line.split(',').at(1)).toInt();

                    if(!fileStream.atEnd())
                    {
                        line = fileStream.readLine();
                        monitorSetting.usTsample = static_cast<QString>(line.split(',').at(1)).toUShort();

                        if(!fileStream.atEnd())
                        {
                            line = fileStream.readLine();
                            monitorSetting.fTin = static_cast<QString>(line.split(',').at(1)).toFloat();

                            if(!fileStream.atEnd())
                            {
                                line = fileStream.readLine();
                                monitorSetting.ulNsample = static_cast<QString>(line.split(',').at(1)).toULong();

                                if(!fileStream.atEnd())
                                {
                                    line = fileStream.readLine();
                                    monitorSetting.ulNsample_received = static_cast<QString>(line.split(',').at(1)).toULong();

                                    if(!fileStream.atEnd())
                                    {
                                        line = fileStream.readLine();
                                        monitorSetting.ulNsample_OffliningReceived = static_cast<QString>(line.split(',').at(1)).toULong();

                                        if(!fileStream.atEnd())
                                        {
                                            line = fileStream.readLine();
                                            QStringList strSplited;
                                            int nTrace_Poiner = 0;
                                            int nTraceCount = static_cast<QString>(line.split(',').at(1)).toInt();
                                            TRACE_OPTION pListTraceOption[nTraceCount];
                                            if(!fileStream.atEnd())
                                            {
                                                line = fileStream.readLine();
                                                if(!fileStream.atEnd())
                                                {
                                                    line = fileStream.readLine();
                                                    if(!fileStream.atEnd())
                                                    {
                                                        line = fileStream.readLine();
                                                        strSplited = line.split(',');
                                                        for(nTrace_Poiner = 0;nTrace_Poiner<nTraceCount;nTrace_Poiner++)
                                                        {
                                                            pListTraceOption[nTrace_Poiner].bView =  static_cast<QString>(strSplited.at(1+nTrace_Poiner)).toInt();
                                                        }

                                                        if(!fileStream.atEnd())
                                                        {
                                                            line = fileStream.readLine();
                                                            strSplited = line.split(',');
                                                            for(nTrace_Poiner = 0;nTrace_Poiner<nTraceCount;nTrace_Poiner++)
                                                            {
                                                                pListTraceOption[nTrace_Poiner].dAmplitude =  static_cast<QString>(strSplited.at(1+nTrace_Poiner)).toDouble();
                                                            }

                                                            if(!fileStream.atEnd())
                                                            {
                                                                line = fileStream.readLine();
                                                                strSplited = line.split(',');
                                                                for(nTrace_Poiner = 0;nTrace_Poiner<nTraceCount;nTrace_Poiner++)
                                                                {
                                                                    pListTraceOption[nTrace_Poiner].dOffset =  static_cast<QString>(strSplited.at(1+nTrace_Poiner)).toDouble();
                                                                }

                                                                if(!fileStream.atEnd())
                                                                {
                                                                    line = fileStream.readLine();
                                                                    strSplited = line.split(',');
                                                                    for(nTrace_Poiner = 0;nTrace_Poiner<nTraceCount;nTrace_Poiner++)
                                                                    {
                                                                        pListTraceOption[nTrace_Poiner].ucTraceID =  static_cast<QString>(strSplited.at(1+nTrace_Poiner)).toInt();
                                                                    }
                                                                }

                                                                if(!fileStream.atEnd())
                                                                {
                                                                    line = fileStream.readLine();
                                                                    if(!fileStream.atEnd())
                                                                    {
                                                                        line = fileStream.readLine();
                                                                        strSplited = line.split(',');
                                                                        for(nTrace_Poiner = 0;nTrace_Poiner<nTraceCount;nTrace_Poiner++)
                                                                        {
                                                                            pListTraceOption[nTrace_Poiner].ucTraceColor =  static_cast<QString>(strSplited.at(1+nTrace_Poiner)).toInt();
                                                                        }

                                                                        if(!fileStream.atEnd())
                                                                        {
                                                                            line = fileStream.readLine();
                                                                            strSplited = line.split(',');
                                                                            for(nTrace_Poiner = 0;nTrace_Poiner<nTraceCount;nTrace_Poiner++)
                                                                            {
                                                                                pListTraceOption[nTrace_Poiner].ucTraceVarType =  static_cast<QString>(strSplited.at(1+nTrace_Poiner)).toInt();
                                                                            }

                                                                            if(!fileStream.atEnd())
                                                                            {
                                                                                line = fileStream.readLine();
                                                                                if(!fileStream.atEnd())
                                                                                {
                                                                                    line = fileStream.readLine();
                                                                                    strSplited = line.split(',');
                                                                                    for(nTrace_Poiner = 0;nTrace_Poiner<nTraceCount;nTrace_Poiner++)
                                                                                    {
                                                                                        pListTraceOption[nTrace_Poiner].strComment =  static_cast<QString>(strSplited.at(1+nTrace_Poiner));
                                                                                        monitorSetting.seriesTrace.append(pListTraceOption[nTrace_Poiner]);
                                                                                    }
                                                                                    monitorSetting.usSizeOfSingleDataFrame = getSizeOfTraces(monitorSetting);

                                                                                    if(pcMonitorData != NULL) {
                                                                                        delete [] pcMonitorData;
                                                                                        pcMonitorData = NULL;
                                                                                    }
                                                                                    int nReadLen = monitorSetting.ulNsample_received*monitorSetting.usSizeOfSingleDataFrame;
                                                                                    pcMonitorData = new char[nReadLen];



                                                                                    unsigned long ulNsample_Received_Pointer = 0;
                                                                                    for(ulNsample_Received_Pointer = 0;ulNsample_Received_Pointer<monitorSetting.ulNsample_received;ulNsample_Received_Pointer++)
                                                                                    {
                                                                                        if(!fileStream.atEnd())
                                                                                        {
                                                                                            line = fileStream.readLine();
                                                                                            strSplited = line.split(',');
                                                                                            int nMiniOffset = 0;

                                                                                            for(nTrace_Poiner = 0;nTrace_Poiner<nTraceCount;nTrace_Poiner++)
                                                                                            {
                                                                                                char *pcDataAt = pcMonitorData+ulNsample_Received_Pointer*monitorSetting.usSizeOfSingleDataFrame + nMiniOffset;
                                                                                                nMiniOffset += sizeOfVarType(pListTraceOption[nTrace_Poiner].ucTraceVarType);
                                                                                                if(pListTraceOption[nTrace_Poiner].ucTraceVarType == VAR_TYPE_SChar)
                                                                                                {
                                                                                                    signed int snValue = static_cast<QString>(strSplited.at(nTrace_Poiner+1)).toInt();
                                                                                                    signed char scTmp = snValue;
                                                                                                    memcpy(pcDataAt,&scTmp,sizeOfVarType(pListTraceOption[nTrace_Poiner].ucTraceVarType));

                                                                                                }
                                                                                                else if(pListTraceOption[nTrace_Poiner].ucTraceVarType == VAR_TYPE_UChar)
                                                                                                {
                                                                                                    unsigned int unValue = static_cast<QString>(strSplited.at(nTrace_Poiner+1)).toUInt();
                                                                                                    unsigned char ucTmp = unValue;
                                                                                                    memcpy(pcDataAt,&ucTmp,sizeOfVarType(pListTraceOption[nTrace_Poiner].ucTraceVarType));

                                                                                                }
                                                                                                else if(pListTraceOption[nTrace_Poiner].ucTraceVarType == VAR_TYPE_SHORT)
                                                                                                {
                                                                                                    signed short sTmp = static_cast<QString>(strSplited.at(nTrace_Poiner+1)).toShort();
                                                                                                    memcpy(pcDataAt,&sTmp,sizeOfVarType(pListTraceOption[nTrace_Poiner].ucTraceVarType));

                                                                                                }
                                                                                                else if(pListTraceOption[nTrace_Poiner].ucTraceVarType == VAR_TYPE_USHORT)
                                                                                                {
                                                                                                    unsigned short usTmp = static_cast<QString>(strSplited.at(nTrace_Poiner+1)).toUShort();
                                                                                                    memcpy(pcDataAt,&usTmp,sizeOfVarType(pListTraceOption[nTrace_Poiner].ucTraceVarType));

                                                                                                }
                                                                                                else if(pListTraceOption[nTrace_Poiner].ucTraceVarType == VAR_TYPE_LONG)
                                                                                                {
                                                                                                    signed long lTmp = static_cast<QString>(strSplited.at(nTrace_Poiner+1)).toLong();
                                                                                                    memcpy(pcDataAt,&lTmp,sizeOfVarType(pListTraceOption[nTrace_Poiner].ucTraceVarType));

                                                                                                }
                                                                                                else if(pListTraceOption[nTrace_Poiner].ucTraceVarType == VAR_TYPE_ULONG)
                                                                                                {
                                                                                                    unsigned long ulTmp = static_cast<QString>(strSplited.at(nTrace_Poiner+1)).toULong();
                                                                                                    memcpy(pcDataAt,&ulTmp,sizeOfVarType(pListTraceOption[nTrace_Poiner].ucTraceVarType));

                                                                                                }
                                                                                                else if(pListTraceOption[nTrace_Poiner].ucTraceVarType == VAR_TYPE_FLOAT)
                                                                                                {
                                                                                                    float fTmp = static_cast<QString>(strSplited.at(nTrace_Poiner+1)).toFloat();
                                                                                                    memcpy(pcDataAt,&fTmp,sizeOfVarType(pListTraceOption[nTrace_Poiner].ucTraceVarType));

                                                                                                }
                                                                                                else if(pListTraceOption[nTrace_Poiner].ucTraceVarType == VAR_TYPE_DOUBLE)
                                                                                                {
                                                                                                    double dTmp = static_cast<QString>(strSplited.at(nTrace_Poiner+1)).toDouble();
                                                                                                    memcpy(pcDataAt,&dTmp,sizeOfVarType(pListTraceOption[nTrace_Poiner].ucTraceVarType));

                                                                                                }
                                                                                            }
                                                                                        }
                                                                                    }

                                                                                    chartMonitor->setTitle(fileName);
                                                                                    strLastDataFileName = fileName;
                                                                                    updateMonitorSetting(true);
                                                                                    setMonitorViewerState(MonitorViewerState_Tool_Loaded);
                                                                                    processMonitorData();

                                                                                    bResult = true;

                                                                                }
                                                                            }
                                                                        }

                                                                    }
                                                                }
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            if(bResult == false)
            {
                QMessageBox::critical(this, tr("File Open Error"),tr("Invalid Monitor File or is already broken!"));
            }
        }
        fileLoad.close();
        return 1;
    }
    return 0;
}

int LMC_Form_Monitor_Viewer::Save_DataFile(QString fileName)
{
    updateMonitorSetting(false);

    QFile fileSave;
    fileSave.setFileName(fileName);

    if(
        QFileInfo(fileSave).suffix().toUpper() == QString("CSV")
        || QFileInfo(fileSave).suffix().toUpper() == QString("MONI")
      )
    {
        if (!fileSave.open(QFile::WriteOnly | QFile::Truncate)) {
            QMessageBox::critical(this, tr("File Open Error"),tr("Cannot Create File!"));
            return 0;
        }

        QTextStream fileStream(&fileSave);

        fileStream<<"File Type" << "," << "LMC_MONITOR_FILE_CSV_FORMAT_2022" << "\n";
        fileStream<<"Monitor_Mode"
                 << ","
                 << (int)monitorSetting.ucMonitorMode
                 << ","
                 << (monitorSetting.ucMonitorMode == MONITOR_MODE_ONLINE? "ONLINE":"OFFLINE")
                 << "\n";

        fileStream<<"Tsample [Ts / Tin]"
                 << ","
                 << monitorSetting.usTsample
                 << "\n";

        fileStream<<"Tin(ms)"
                 << ","
                 << monitorSetting.fTin
                 << "\n";

        fileStream<<"N Sample"
                 << ","
                 << monitorSetting.ulNsample
                 << "\n";
        fileStream<<"N Sample Received"
                 << ","
                 << monitorSetting.ulNsample_received
                 << "\n";
        fileStream<<"N Sample OffliningReceived"
                 << ","
                 << monitorSetting.ulNsample_OffliningReceived
                 << "\n";

        int nTraceCount = monitorSetting.seriesTrace.count();
        fileStream<<"N Traces"
                 << ","
                 << nTraceCount
                 << "\n";

        fileStream<<"\n";

        TRACE_OPTION pListTraceOption[nTraceCount];
        int nTrace_Poiner = 0;
        for(nTrace_Poiner = 0;nTrace_Poiner < nTraceCount;nTrace_Poiner++)
        {
            pListTraceOption[nTrace_Poiner] = monitorSetting.seriesTrace.at(nTrace_Poiner);
        }

        fileStream<<"Trace No";
        for(nTrace_Poiner = 0;nTrace_Poiner < nTraceCount;nTrace_Poiner++)
            fileStream<<","<<nTrace_Poiner+1;
        fileStream<<"\n";

        fileStream<<"View";
        for(nTrace_Poiner = 0;nTrace_Poiner < nTraceCount;nTrace_Poiner++)
            fileStream<<","<<(pListTraceOption[nTrace_Poiner].bView?1:0);
        fileStream<<"\n";

        fileStream<<"Amplitude";
        for(nTrace_Poiner = 0;nTrace_Poiner < nTraceCount;nTrace_Poiner++)
            fileStream<<","<<pListTraceOption[nTrace_Poiner].dAmplitude;
        fileStream<<"\n";

        fileStream<<"Offset";
        for(nTrace_Poiner = 0;nTrace_Poiner < nTraceCount;nTrace_Poiner++)
            fileStream<<","<<pListTraceOption[nTrace_Poiner].dOffset;
        fileStream<<"\n";

        fileStream<<"Trace ID";
        for(nTrace_Poiner = 0;nTrace_Poiner < nTraceCount;nTrace_Poiner++)
            fileStream<<","<<(int)pListTraceOption[nTrace_Poiner].ucTraceID;
        fileStream<<"\n";

        fileStream<<"Trace Name";
        for(nTrace_Poiner = 0;nTrace_Poiner < nTraceCount;nTrace_Poiner++)
            fileStream<<","<<LMC_MonitorVar2String(pListTraceOption[nTrace_Poiner].ucTraceID);
        fileStream<<"\n";

        fileStream<<"Color";
        for(nTrace_Poiner = 0;nTrace_Poiner < nTraceCount;nTrace_Poiner++)
            fileStream<<","<<(int)pListTraceOption[nTrace_Poiner].ucTraceColor;
        fileStream<<"\n";

        fileStream<<"VarType ID";
        for(nTrace_Poiner = 0;nTrace_Poiner < nTraceCount;nTrace_Poiner++)
            fileStream<<","<<(int)pListTraceOption[nTrace_Poiner].ucTraceVarType;
        fileStream<<"\n";

        fileStream<<"VarType String";
        for(nTrace_Poiner = 0;nTrace_Poiner < nTraceCount;nTrace_Poiner++)
            fileStream<<","<<LMC_VarType2String(pListTraceOption[nTrace_Poiner].ucTraceVarType);
        fileStream<<"\n";

        fileStream<<"Comment";
        for(nTrace_Poiner = 0;nTrace_Poiner < nTraceCount;nTrace_Poiner++)
            fileStream<<","<<pListTraceOption[nTrace_Poiner].strComment.replace(',',';');
        fileStream<<"\n";

        unsigned long ulNsample_Received_Pointer = 0;
        for(ulNsample_Received_Pointer = 0;ulNsample_Received_Pointer<monitorSetting.ulNsample_received;ulNsample_Received_Pointer++)
        {
            fileStream<<ulNsample_Received_Pointer;
            int nMiniOffset = 0;
            for(nTrace_Poiner = 0;nTrace_Poiner < nTraceCount;nTrace_Poiner++)
            {
                char *pcDataAt = pcMonitorData+ulNsample_Received_Pointer*monitorSetting.usSizeOfSingleDataFrame + nMiniOffset;
                nMiniOffset += sizeOfVarType(pListTraceOption[nTrace_Poiner].ucTraceVarType);
                if(pListTraceOption[nTrace_Poiner].ucTraceVarType == VAR_TYPE_SChar)
                {
                    signed char scTmp = 0;
                    memcpy(&scTmp,pcDataAt,sizeOfVarType(pListTraceOption[nTrace_Poiner].ucTraceVarType));
                    signed int snValue = scTmp;
                    fileStream<<","<<snValue;
                }
                else if(pListTraceOption[nTrace_Poiner].ucTraceVarType == VAR_TYPE_UChar)
                {
                    unsigned char ucTmp = 0;
                    memcpy(&ucTmp,pcDataAt,sizeOfVarType(pListTraceOption[nTrace_Poiner].ucTraceVarType));
                    unsigned int unValue = ucTmp;
                    fileStream<<","<<unValue;
                }
                else if(pListTraceOption[nTrace_Poiner].ucTraceVarType == VAR_TYPE_SHORT)
                {
                    signed short sTmp = 0;
                    memcpy(&sTmp,pcDataAt,sizeOfVarType(pListTraceOption[nTrace_Poiner].ucTraceVarType));
                    fileStream<<","<<sTmp;
                }
                else if(pListTraceOption[nTrace_Poiner].ucTraceVarType == VAR_TYPE_USHORT)
                {
                    unsigned short usTmp = 0;
                    memcpy(&usTmp,pcDataAt,sizeOfVarType(pListTraceOption[nTrace_Poiner].ucTraceVarType));
                    fileStream<<","<<usTmp;
                }
                else if(pListTraceOption[nTrace_Poiner].ucTraceVarType == VAR_TYPE_LONG)
                {
                    signed long lTmp = 0;
                    memcpy(&lTmp,pcDataAt,sizeOfVarType(pListTraceOption[nTrace_Poiner].ucTraceVarType));
                    fileStream<<","<<lTmp;
                }
                else if(pListTraceOption[nTrace_Poiner].ucTraceVarType == VAR_TYPE_ULONG)
                {
                    unsigned long ulTmp = 0;
                    memcpy(&ulTmp,pcDataAt,sizeOfVarType(pListTraceOption[nTrace_Poiner].ucTraceVarType));
                    fileStream<<","<<ulTmp;
                }
                else if(pListTraceOption[nTrace_Poiner].ucTraceVarType == VAR_TYPE_FLOAT)
                {
                    float fTmp = 0;
                    memcpy(&fTmp,pcDataAt,sizeOfVarType(pListTraceOption[nTrace_Poiner].ucTraceVarType));
                    fileStream<<","<<fTmp;
                }
                else if(pListTraceOption[nTrace_Poiner].ucTraceVarType == VAR_TYPE_DOUBLE)
                {
                    double dTmp = 0;
                    memcpy(&dTmp,pcDataAt,sizeOfVarType(pListTraceOption[nTrace_Poiner].ucTraceVarType));
                    fileStream<<","<<dTmp;
                }
                else
                {
                    fileStream<<","<<"Invalid";
                }
            }
            fileStream<<"\n";
        }
        fileSave.close();
        return 1;
    }
    return 0;
}

void LMC_Form_Monitor_Viewer::onMsgXRangeChanged(qreal ,qreal )
{
    if(monitorViewerState ==  MonitorViewerState_DataReceiving)
    {
    }
    else{
        redrawChart_Table();
    }
}

void LMC_Form_Monitor_Viewer::onMsgTempChart_AppendOne(QByteArray baContent)
{
    if(monitorViewerState != MonitorViewerState_DataReceiving) return;
    if(monitorSetting.seriesTrace.count()<=0) return;
    if(baContent.length() != monitorSetting.usSizeOfSingleDataFrame) return;
    const char *ptrSource = baContent.constData();

    int nNowPointCount = list_ChartSeries.at(0)->count();
    int nReadPointer = 0;
    for(uchar ucMonitorIndex =0; ucMonitorIndex < monitorSetting.seriesTrace.count();ucMonitorIndex++)
    {
        double dAmplitude = tableMonitor->getTraceOption(ucMonitorIndex).dAmplitude;
        double dOffset = tableMonitor->getTraceOption(ucMonitorIndex).dOffset;

        float fNewValue = LMC_VarPtr2_Float(ptrSource+nReadPointer,monitorSetting.seriesTrace.at(ucMonitorIndex).ucTraceVarType);
        fNewValue = dOffset+dAmplitude*fNewValue;
        nReadPointer += sizeOfVarType(monitorSetting.seriesTrace.at(ucMonitorIndex).ucTraceVarType);

        if(nNowPointCount<LMC_MONITOR_TempXYSeries_Points_MAX){
            QVector<QPointF> points = list_ChartSeries.at(ucMonitorIndex)->pointsVector();
            points.append(QPointF(nNowPointCount,fNewValue));
            list_ChartSeries.at(ucMonitorIndex)->replace(points);
        }
        else{
            QVector<QPointF> points = list_ChartSeries.at(ucMonitorIndex)->pointsVector();
            for(int nPointNo = 1; nPointNo<LMC_MONITOR_TempXYSeries_Points_MAX;nPointNo++){
                points.replace(nPointNo-1,QPointF(nPointNo-1,points.at(nPointNo).y()));
            }
            points.replace(LMC_MONITOR_TempXYSeries_Points_MAX-1,QPointF(LMC_MONITOR_TempXYSeries_Points_MAX-1,fNewValue));
            list_ChartSeries.at(ucMonitorIndex)->replace(points);
        }
    }
}
