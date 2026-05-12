#ifndef LMC_VALUEAXIS_ASSISTER_H
#define LMC_VALUEAXIS_ASSISTER_H

#include <QtWidgets>

#include <QtCharts/QAbstractAxis>
#include <QtCharts/QValueAxis>

QT_CHARTS_USE_NAMESPACE

class LMC_ValueAxis_Assister : public QWidget
{
    Q_OBJECT
public:
    explicit LMC_ValueAxis_Assister(QValueAxis *paraValueAxis,QWidget *parent = 0);
private:
    QValueAxis *valueAxis;
    QLineEdit *txtMax;
    QLineEdit *txtMin;
public slots:
    void onMaxChanged(qreal value);
    void onMinChanged(qreal value);
private slots:
    void onMaxEdited(QString str);
    void onMinEdited(QString str);
};

#endif // LMC_VALUEAXIS_ASSISTER_H
