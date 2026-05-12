#include "lmc_valueaxis_assister.h"

LMC_ValueAxis_Assister::LMC_ValueAxis_Assister(QValueAxis *paraValueAxis,QWidget *parent) :
    QWidget(parent),
    valueAxis(paraValueAxis)
{
    txtMax = new QLineEdit();
    txtMin = new QLineEdit();
    QLabel *label = new QLabel(QString("-%1-").arg(valueAxis->titleText()));
    txtMax->setText(QString("%1").arg(valueAxis->max()));
    txtMin->setText(QString("%1").arg(valueAxis->min()));

    connect(txtMax,SIGNAL(textEdited(QString)),this,SLOT(onMaxEdited(QString)));
    connect(txtMin,SIGNAL(textEdited(QString)),this,SLOT(onMinEdited(QString)));
    connect(valueAxis,SIGNAL(maxChanged(qreal)),this,SLOT(onMaxChanged(qreal)));
    connect(valueAxis,SIGNAL(minChanged(qreal)),this,SLOT(onMinChanged(qreal)));

    QGridLayout *layout_GA = new QGridLayout;
    layout_GA->addWidget(label,0,0);
    layout_GA->addWidget(new QLabel("From"),2,0);
    layout_GA->addWidget(txtMin,3,0);
    layout_GA->addWidget(new QLabel("To"),4,0);
    layout_GA->addWidget(txtMax,5,0);
    setLayout(layout_GA);
}
void LMC_ValueAxis_Assister::onMaxChanged(qreal value){
    txtMax->setText(QString("%1").arg(value));
}
void LMC_ValueAxis_Assister::onMinChanged(qreal value){
    txtMin->setText(QString("%1").arg(value));
}

void LMC_ValueAxis_Assister::onMaxEdited(QString str){
    bool  bResult;
    qreal temp_Max = str.toDouble(&bResult);
    qreal temp_Min = txtMin->text().toDouble(&bResult);

    if(temp_Max > temp_Min)
    {
        valueAxis->setMax(temp_Max);
        valueAxis->setMin(temp_Min);
    }
    else if(bResult && valueAxis->min()<temp_Max){valueAxis->setMax(temp_Max);}
}
void LMC_ValueAxis_Assister::onMinEdited(QString str){
    bool  bResult;

    qreal temp_Max = txtMax->text().toDouble(&bResult);
    qreal temp_Min = str.toDouble(&bResult);

    if(temp_Max > temp_Min)
    {
        valueAxis->setMax(temp_Max);
        valueAxis->setMin(temp_Min);
    }
    else if(bResult && valueAxis->max()>temp_Min){valueAxis->setMin(temp_Min);}
}
