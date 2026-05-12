#ifndef LMC_CHARTVIEW_H
#define LMC_CHARTVIEW_H

#include <QtWidgets>
#include <QtCharts/QChartView>
#include <QtWidgets/QRubberBand>

QT_CHARTS_USE_NAMESPACE

class LMC_ChartView : public QChartView
{
    Q_OBJECT
public:
    LMC_ChartView(QChart *chart, QWidget *parent = 0);
protected:
    void keyPressEvent(QKeyEvent *event);
    void contextMenuEvent(QContextMenuEvent */*event*/);
signals:
    void msgFitChart();
};

#endif // LMC_CHARTVIEW_H
