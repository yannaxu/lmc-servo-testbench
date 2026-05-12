#ifndef LMC_WIDGET_CHARTVIEW_TV_H
#define LMC_WIDGET_CHARTVIEW_TV_H

#include <QtWidgets>

class LMC_ChartView;
class LMC_ValueAxis_Assister;

class LMC_Widget_ChartView_TV : public QWidget
{
    Q_OBJECT
public:
    explicit LMC_Widget_ChartView_TV(LMC_ChartView *paraLMC_ChartView);
    LMC_ChartView *chartView;
private:
    QWidget *widgetChartAssister;
protected:
    void keyPressEvent(QKeyEvent *event);
};

#endif // LMC_WIDGET_CHARTVIEW_TV_H
