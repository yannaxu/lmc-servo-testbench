#include "lmc_table_monitor.h"

LMC_Table_Monitor::LMC_Table_Monitor()
{
    setRowCount(1);
    setRowHeight(0,100);
    setVerticalHeaderItem(0,new QTableWidgetItem("No"));
    setUnlocked(true);
}

void LMC_Table_Monitor::keyPressEvent(QKeyEvent *event)
{
    int nColumn = 0;
    int nColumnCount = columnCount();
    switch (event->key()) {
    case Qt::Key_Insert:
        if(nColumnCount>0){
            nColumn = currentColumn();
            if(nColumn < 0) break;
            if((event->modifiers() | Qt::ShiftModifier) != event->modifiers()) nColumn++;
            emit msgAskInsertTrace(nColumn);
        }
        else{
            emit msgAskInsertTrace(0);
        }
        break;
    case Qt::Key_Delete:
        if(nColumnCount>0){
            nColumn = currentColumn();
            if(nColumn>=0 && nColumn < columnCount()){
                emit msgAskDeleteTrace(nColumn);
            }
            else break;
        }
        break;
    default:
        QAbstractItemView::keyPressEvent(event);
        return ;
    }
}
void LMC_Table_Monitor::insertTrace(uchar ucTraceNo)
{
    insertColumn(ucTraceNo);
    QTableWidgetItem *tableWidgetItem = new QTableWidgetItem();
    setItem(0,ucTraceNo,tableWidgetItem);
    LMC_Widget_Trace_Option* widgetTraceOption = new LMC_Widget_Trace_Option();
    //setColumnWidth(ucTraceNo,widgetTraceOption->width());
    setColumnWidth(ucTraceNo,100);
    //setRowHeight(0,widgetTraceOption->height());
    setCellWidget(0,ucTraceNo,widgetTraceOption);
    setCurrentCell(0,ucTraceNo);

    connect(widgetTraceOption,SIGNAL(msgTraceOptionChanged_Variable_VarType(LMC_Widget_Trace_Option*)),this,SLOT(onMsgTraceOptionChanged_Variable_VarType(LMC_Widget_Trace_Option*)));
    connect(widgetTraceOption,SIGNAL(msgTraceOptionChanged_VarColor(LMC_Widget_Trace_Option*)),this,SLOT(onMsgTraceOptionChanged_VarColor(LMC_Widget_Trace_Option*)));
    connect(widgetTraceOption,SIGNAL(msgTraceOptionChanged_AmpOffset(LMC_Widget_Trace_Option*)),this,SLOT(onMsgTraceOptionChanged_AmpOffset(LMC_Widget_Trace_Option*)));
    connect(widgetTraceOption,SIGNAL(msgTraceViewChanged(LMC_Widget_Trace_Option*,bool)),this,SLOT(onMsgTraceViewChanged(LMC_Widget_Trace_Option*,bool)));

    widgetTraceOption->updateOption();
}

void LMC_Table_Monitor::setUnlocked(bool bUnlock)
{
    int nCol = 0;
    for(nCol = 0 ;nCol<columnCount();nCol++){
        (static_cast<LMC_Widget_Trace_Option *>(cellWidget(0,nCol)))->comboVariable->setEnabled(bUnlock);
        (static_cast<LMC_Widget_Trace_Option *>(cellWidget(0,nCol)))->comboVarType->setEnabled(bUnlock);
    }
    bTableUnlocked = bUnlock;
}

int LMC_Table_Monitor::getTraceIndex(LMC_Widget_Trace_Option *optionSender){
    for(int nCol = 0;nCol < columnCount();nCol++){
        if(cellWidget(0,nCol) == optionSender) return nCol;
    }
    return -1;
}

bool LMC_Table_Monitor::setTraceOption(int nNo, TRACE_OPTION option)
{
    return ((LMC_Widget_Trace_Option*)cellWidget(0,nNo))->setTraceOption(option);
}

TRACE_OPTION LMC_Table_Monitor::getTraceOption(int nNo)
{
    return ((LMC_Widget_Trace_Option*)cellWidget(0,nNo))->getTraceOption();
}

void LMC_Table_Monitor::onMsgTraceOptionChanged_Variable_VarType(LMC_Widget_Trace_Option *optionSender)
{
    emit msgTraceOptionChanged_Variable_VarType(getTraceIndex(optionSender));
}

void LMC_Table_Monitor::onMsgTraceOptionChanged_VarColor(LMC_Widget_Trace_Option *optionSender)
{
    emit msgTraceOptionChanged_Variable_Color(getTraceIndex(optionSender));
}
void LMC_Table_Monitor::onMsgTraceOptionChanged_AmpOffset(LMC_Widget_Trace_Option *optionSender/*,double dAmplitude, double dOffset*/)
{
    emit msgTraceOptionChanged_AmpOffset(getTraceIndex(optionSender)/*,dAmplitude,dOffset*/);
}

void LMC_Table_Monitor::onMsgTraceViewChanged(LMC_Widget_Trace_Option *optionSender,bool bViewState)
{
    emit msgTraceViewChanged(getTraceIndex(optionSender),bViewState);
}
void LMC_Table_Monitor::removeDataArea()
{
    for(int nRow =1;nRow<rowCount();nRow++)
    {
       delete takeVerticalHeaderItem(nRow);
    }
    setRowCount(1);
}

bool LMC_Table_Monitor::removeTrace(int nNo)
{
    QWidget *widgetOption = cellWidget(0,nNo);
    removeColumn(nNo);
    delete widgetOption;
    return true;
}

