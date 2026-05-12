#ifndef LMC_FORM_PROFILE_EDITOR_H
#define LMC_FORM_PROFILE_EDITOR_H

#include <QtWidgets>
#include <QtCharts/QChart>
#include <QtCharts/QLineSeries>
#include <QtCharts/QAreaSeries>

class LMC_Widget_ChartView_TV;

#include "lmc_profile_unit.h"
#include "lmc_tableview_profile.h"
#include "lmc_tablemodel_profile.h"

QT_CHARTS_USE_NAMESPACE

#define PROFILE_COUNT_MAX 10000

class LMC_Form_Profile_Editor : public QWidget
{
    Q_OBJECT
public:
    explicit LMC_Form_Profile_Editor(bool bPureEditor = true, QWidget *parent = NULL);
public:
    LMC_TableView_Profile *tableView;
    LMC_TableModel_Profile *tableModel;

    QChart *chartProfile;
    LMC_Widget_ChartView_TV *chartView_TV;

    QPushButton *btnLoad;
    QPushButton *btnSave;
    QPushButton *btnUpdate;

    void makeLayout();
    void lockEditor(bool bLock = true);
    void lockData(bool bLock = true);
    bool indicateChartProfile(int nProfileNo);
    bool bProfileIsValid;
    float fTotalTime;
    float fValueMax;
    float fValueMin;
private:
    QString strBeforeDir;
    bool bIsEditor;
private:
    QLineSeries *lineProfile;
    QLineSeries *lineAreaUpper;
    QLineSeries *lineAreaLower;
    QAreaSeries *areaIndicated;
private:
    bool nextValue(float fBefore, QString strOperation, float *fNext);
private slots:
    void onBtnLoad();
    void onBtnSave();
    void onBtnUpdate();

    void onDoubleClicked(const QModelIndex &index);
    void onTableModelDataChanged(const QModelIndex &topLeft, const QModelIndex &bottomRight, const QVector<int>&);
};

#endif // LMC_FORM_PROFILE_EDITOR_H
