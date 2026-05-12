#include "lmc_widget_chartview_tv.h"

#include <QtCharts/QAbstractAxis>
#include <QtCharts/QValueAxis>
#include "LMC_Common_Class/lmc_chartview.h"
#include "LMC_Common_Class/lmc_valueaxis_assister.h"

QT_CHARTS_USE_NAMESPACE

LMC_Widget_ChartView_TV::LMC_Widget_ChartView_TV(LMC_ChartView *paraLMC_ChartView) :
    chartView(paraLMC_ChartView)
{
    QValueAxis *valueAxis_X = (static_cast<QValueAxis *>(chartView->chart()->axisX()));
    QValueAxis *valueAxis_Y = (static_cast<QValueAxis *>(chartView->chart()->axisY()));

    valueAxis_X->setTitleText(tr("T"));
    valueAxis_X->setTitleVisible(false);
    valueAxis_X->setTickCount(6);
    valueAxis_X->setRange(0,1000);
    valueAxis_Y->setTitleText(tr("V"));
    valueAxis_Y->setTitleVisible(false);
    valueAxis_Y->setTickCount(5);
    valueAxis_Y->setRange(-2000,2000);

    LMC_ValueAxis_Assister *axisAssist_X = new LMC_ValueAxis_Assister(valueAxis_X);
    LMC_ValueAxis_Assister *axisAssist_Y = new LMC_ValueAxis_Assister(valueAxis_Y);
    QVBoxLayout *layout_VA = new QVBoxLayout;
        layout_VA->addStretch(0);
        layout_VA->addWidget(new QLabel(tr("<center>F1 to Hide</center>")));
        layout_VA->addWidget(axisAssist_X);
        layout_VA->addSpacing(50);
        layout_VA->addWidget(axisAssist_Y);
    widgetChartAssister =new QWidget(this);
        widgetChartAssister->setMaximumWidth(100);
        widgetChartAssister->setLayout(layout_VA);
    QSplitter *splitter = new QSplitter();
        splitter->addWidget(chartView);
        splitter->addWidget(widgetChartAssister);
        splitter->setChildrenCollapsible(false);
    QVBoxLayout *layout_VB = new QVBoxLayout;
        layout_VB->addWidget(splitter);
    setLayout(layout_VB);
    widgetChartAssister->hide();
}
void LMC_Widget_ChartView_TV::keyPressEvent(QKeyEvent *event)
{
    switch (event->key()) {
    case Qt::Key_F1:
        if(widgetChartAssister->isHidden()){
            widgetChartAssister->show();
        }
        else{
            widgetChartAssister->hide();
        }
        break;
    default:
        QWidget::keyPressEvent(event);
        break;
    }
}
