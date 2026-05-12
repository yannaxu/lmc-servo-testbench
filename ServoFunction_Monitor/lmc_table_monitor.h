#ifndef LMC_TABLE_MONITOR_H
#define LMC_TABLE_MONITOR_H

#include <QtWidgets>
#include "lmc_widget_trace_option.h"

class LMC_Table_Monitor : public QTableWidget
{
    Q_OBJECT
public:
    LMC_Table_Monitor();
    void setUnlocked(bool bUnlock);
    void insertTrace(uchar ucTraceNo);
    void removeDataArea();
    bool removeTrace(int nNo);
    bool setTraceOption(int nNo,TRACE_OPTION option);
    TRACE_OPTION getTraceOption(int nNo);
private:
    bool bTableUnlocked;
    int getTraceIndex(LMC_Widget_Trace_Option *optionSender);
protected:
    void keyPressEvent(QKeyEvent *event);
private slots:
    void onMsgTraceOptionChanged_Variable_VarType(LMC_Widget_Trace_Option *optionSender);
    void onMsgTraceOptionChanged_VarColor(LMC_Widget_Trace_Option *optionSender);
    void onMsgTraceOptionChanged_AmpOffset(LMC_Widget_Trace_Option *optionSender/*,double dAmplitude, double dOffset*/);
    void onMsgTraceViewChanged(LMC_Widget_Trace_Option *optionSender,bool bViewState);
signals:
    void msgAskInsertTrace(uchar ucTraceNo);
    void msgAskDeleteTrace(uchar ucTraceNo);
    void msgTraceOptionChanged_Variable_Color(uchar ucTraceIndex);
    void msgTraceOptionChanged_Variable_VarType(uchar ucTraceIndex);
    void msgTraceOptionChanged_AmpOffset(uchar ucTraceIndex/*,double dAmplitude, double dOffset*/);
    void msgTraceViewChanged(uchar ucTraceIndex,bool bViewState);
};

#endif // LMC_TABLE_MONITOR_H
