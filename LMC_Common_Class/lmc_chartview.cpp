#include "lmc_chartview.h"
#include <QtGui/QMouseEvent>
#include <QtCharts/QChart>
#include <QtCharts/QValueAxis>
#include "lmc_valueaxis_assister.h"

LMC_ChartView::LMC_ChartView(QChart *chart, QWidget *parent):
    QChartView(chart, parent)
{
    setRubberBand(QChartView::HorizontalRubberBand);
}

inline double LMC_QtBug_QChartScroll_A(double dMove)
{
    return dMove;
    if(dMove > 0) return  (qSqrt(qAbs(dMove)/10)*60);
    else if(dMove < 0) return  (qSqrt(qAbs(dMove)/10)*(-60));
    else return 0;
}


void LMC_ChartView::contextMenuEvent(QContextMenuEvent */*event*/)
{
    //QChartView::contextMenuEvent(event);
    //QCoreApplication::sendEvent(parentWidget(),event);
}

void LMC_ChartView::keyPressEvent(QKeyEvent *event)
{
    bool bProcessed = false;
    if(chart()->axisX() == NULL) return;
    bool axisX_ValueType = (chart()->axisX()->type() == QAbstractAxis::AxisTypeValue);
    double dXRange = 0;
    if(axisX_ValueType){
       dXRange = (static_cast<QValueAxis *>(chart()->axisX()))->max()-(static_cast<QValueAxis *>(chart()->axisX()))->min();
    }
    bool axisY_ValueType = (chart()->axisY()->type() == QAbstractAxis::AxisTypeValue);
    double dYRange = 0;
    if(axisY_ValueType){
        dYRange = (static_cast<QValueAxis *>(chart()->axisY()))->max()-(static_cast<QValueAxis *>(chart()->axisY()))->min();
    }
    switch (event->key()) {
    case Qt::Key_Home:
        emit msgFitChart();
        bProcessed = true;
        break;
    case Qt::Key_Plus:
        if(!(event->modifiers() & Qt::ControlModifier)){
            chart()->zoomIn();
            bProcessed = true;
        }
        break;
    case Qt::Key_Minus:
        if(!(event->modifiers() & Qt::ControlModifier)){
            chart()->zoomOut();
            bProcessed = true;
        }
        break;
    case Qt::Key_Space:
        if(axisX_ValueType){
            if(event->modifiers()|Qt::ShiftModifier ) chart()->scroll(dXRange/100*(-1), 0);
            else chart()->scroll(dXRange/100, 0);
            bProcessed = true;
        }
        break;
    case Qt::Key_Left:
        if(axisX_ValueType){
            chart()->scroll(LMC_QtBug_QChartScroll_A(dXRange/10*(-1)), 0);
            bProcessed = true;
        }
        break;
    case Qt::Key_Right:
        if(axisX_ValueType){
            chart()->scroll(LMC_QtBug_QChartScroll_A(dXRange/10), 0);
            bProcessed = true;
        }
        break;
    case Qt::Key_Up:
        if(axisY_ValueType){
            chart()->scroll(0,LMC_QtBug_QChartScroll_A(dYRange*0.1));
            bProcessed = true;
        }
        break;
    case Qt::Key_Down:
        if(axisY_ValueType){
            chart()->scroll(0,LMC_QtBug_QChartScroll_A(dYRange*(-0.1)));
            bProcessed = true;
        }
        break;
    default:
        QGraphicsView::keyPressEvent(event);
        break;
    }
    if(!bProcessed){
        QChartView::keyPressEvent(event);

        //QCoreApplication::sendEvent(parentWidget(),event);
    }
}

