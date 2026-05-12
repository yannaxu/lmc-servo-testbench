#ifndef LMC_FORM_MONITOR_VIEWER_H
#define LMC_FORM_MONITOR_VIEWER_H

#include <QtWidgets>
#include <QtCharts/QChart>
#include <QtCharts/QAbstractAxis>
#include <QtCharts/QValueAxis>
#include <QtCharts/QScatterSeries>
#include <QtCharts/QLineSeries>
#include <QTimer>

#include "lmc_servo_testbench_defines.h"
#include "lmc_widget_trace_option.h"
#include "lmc_table_monitor.h"

#include "LMC_Common_Class/lmc_chartview.h"
#include "LMC_Common_Class/lmc_widget_chartview_tv.h"


QT_CHARTS_USE_NAMESPACE

typedef struct _MONITOR_SETTING
{
    uchar ucMonitorMode = MONITOR_MODE_ONLINE;
    ushort usTsample = 100;
    float fTin = SERVO_Tin_ms_DEFAULT;
    unsigned long ulNsample = 100000;
    unsigned long ulNsample_received = 0;
    unsigned long ulNsample_OffliningReceived = 0;
    QList<TRACE_OPTION> seriesTrace;
    unsigned short usSizeOfSingleDataFrame;
}MONITOR_SETTING;

//#define LMC_MONITOR_TempChart_TotalPoints_MAX 1000
#define LMC_MONITOR_TempXYSeries_Points_MAX 100
#define LMC_MONITOR_TempXYSeries_floatingTime_s 3 // 3초동안의 림시 실시간파형이 흐르면서 현시된다.

//#define LMC_MONITOR_Chart_TotalPoints_MAX 10000
#define LMC_MONITOR_XYSeries_Points_Max 1000

class LMC_Form_Monitor_Viewer : public QWidget
{
    Q_OBJECT
public:
    enum MonitorViewerState {
        MonitorViewerState_Tool_Unloaded,
        MonitorViewerState_Tool_Loaded,
        MonitorViewerState_Unconfigured,
        MonitorViewerState_Configured,
        MonitorViewerState_DataReceiving,
        MonitorViewerState_DataReceived,
        MonitorViewerState_Firmware_Offlineing,
        MonitorViewerState_Firmware_OfflineEnded,
    };

    explicit LMC_Form_Monitor_Viewer(QWidget *parent = 0);
    LMC_Form_Monitor_Viewer(QString fileName);

    static int getSizeOfTraces(const MONITOR_SETTING& paraMonitorSetting,int nVarIndex = -1);
    uchar processMonitorData();
    void makeLayout();
    void updateMonitorSetting(bool bDirection = true);
    void setMonitorViewerState(MonitorViewerState paraMonitorVieweState);
    TRACE_OPTION getTraceOption(uchar ucTraceIndex);

    MONITOR_SETTING monitorSetting;
    LMC_Table_Monitor *tableMonitor;

    LMC_Widget_ChartView_TV *chartView_TV;

    char *pcMonitorData;

    int nTempChartSampling_Counter;
    int nTempChartSampling;

    unsigned long ulFIFO_Pointer_Write;
    unsigned long ulFIFO_Pointer_Read;

    int MonitorFIFO_Push(const QByteArray &content);
    int MonitorFIFO_Pop(void *ptrData);
    int MonitorFIFO_Get_At(void *ptrData, unsigned long ulAt);

    QGroupBox *groupMonitorOption;
    QLineEdit *txtNsample_received;

    QPushButton *btnOpenData;
    QPushButton *btnSaveData;
    QPushButton *btnSaveChart;

    QHBoxLayout *layout_HC;
public:
    QRadioButton *radioOnline;
    QRadioButton *radioOffline;
    QLineEdit *txtTsample;

protected:
    void dragEnterEvent(QDragEnterEvent *event) Q_DECL_OVERRIDE;
    void dropEvent(QDropEvent *event) Q_DECL_OVERRIDE;

private:
    void calculateChartAxisT_variables();
    void redrawOneTrace(uchar ucTraceIndex);
    void updateTableData();
    void update_DSP_Local();
    void update_DSP_Global();
    void clearMonitorViewer();
    void insertTrace(uchar ucTraceNo);
    void removeTrace(uchar ucTraceNo);

    void redrawChart_Table();

    int prepare_TempChart();

    int Load_DataFile(QString fileName);
    int Save_DataFile(QString fileName);

    QString strLastDataFileName;
    QString strFileSaved_Before;

    MonitorViewerState monitorViewerState;

    int nChartPointStartNo;
    int nChartPointResolution;
    int nChartPointCount;

    QChart *chartMonitor;
    QList<QLineSeries *> list_ChartSeries;
    QCheckBox *checkDetailTable;
    QCheckBox *checkAxisXisTime;
    QCheckBox *checkHEXView;
    QCheckBox *checkDSP_Show;

    QLineEdit *txtNsample;
    QLineEdit *txtTin;
    QLineEdit *txtNsample_OfflineReceived;
    QTimer *timerMonitoring;
private slots:
    void onBtnOpenData();
    void onBtnSaveData();
    void onBtnSaveChart();

    void onTimerMonitoring_Timeout();

    void onCheckDetailTable(int );
    void onCheckAxisXisTime(int nCheckState);
    void onCheckHEXView(int nCheckState);
    void onCheckDSP_Show(int nCheckState);

    void onMsgAskInsertTrace(uchar ucTraceNo);
    void onMsgAskDeleteTrace(uchar ucTraceNo);
    void onMsgTraceOptionChanged_Variable_VarType(uchar ucTraceIndex);
    void onMsgTraceOptionChanged_AmpOffset(uchar ucTraceIndex/*,double dAmplitude, double dOffset*/);
    void onMsgTraceViewChanged(uchar ucTraceIndex,bool bViewState);
    void onMsgTraceOptionChanged_Variable_Color(uchar ucTraceIndex);

    void onMsgXRangeChanged(qreal, qreal);
    void onMsgTempChart_AppendOne(QByteArray baContent);

signals:
    void msgTempChart_AppendOne(QByteArray baContent);
};
#endif // LMC_FORM_MONITOR_VIEWER_H
