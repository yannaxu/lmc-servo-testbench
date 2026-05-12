#include "lmc_form_profile_editor.h"

#include <QtCharts/QAbstractAxis>
#include <QtCharts/QValueAxis>

#include "lmc_xml_reader_profile.h"
#include "lmc_xml_writer_profile.h"

#include "LMC_Common_Class/lmc_chartview.h"
#include "LMC_Common_Class/lmc_widget_chartview_tv.h"

LMC_Form_Profile_Editor::LMC_Form_Profile_Editor(bool bPureEditor, QWidget *parent) :
    QWidget(parent)
{
    bIsEditor=bPureEditor;
    tableModel = new LMC_TableModel_Profile();
    tableView = new LMC_TableView_Profile(tableModel);
    connect(tableView,SIGNAL(doubleClicked(QModelIndex)),this,SLOT(onDoubleClicked(QModelIndex)));
    connect(tableModel,SIGNAL(dataChanged(QModelIndex,QModelIndex,QVector<int>)),this,SLOT(onTableModelDataChanged(QModelIndex,QModelIndex,QVector<int>)));

    btnLoad = new QPushButton(tr("Load"),this);
    connect(btnLoad,SIGNAL(clicked()),this,SLOT(onBtnLoad()));
    btnSave = new QPushButton(tr("Save"),this);
    connect(btnSave,SIGNAL(clicked()),this,SLOT(onBtnSave()));
    btnUpdate = new QPushButton(tr("Update"),this);
    connect(btnUpdate,SIGNAL(clicked()),this,SLOT(onBtnUpdate()));

    chartProfile = new QChart();

    lineProfile = new QLineSeries();
    lineProfile->setName(tr("Designed Profile"));

    lineAreaUpper = new QLineSeries();
    lineAreaLower = new QLineSeries();
    areaIndicated = new QAreaSeries(lineAreaUpper,lineAreaLower);
    areaIndicated->setName(tr("Indicated Profile"));

    chartProfile->addSeries(areaIndicated);
    chartProfile->addSeries(lineProfile);
    chartProfile->createDefaultAxes();
    if(!bIsEditor) chartProfile->legend()->hide();

    chartView_TV = new LMC_Widget_ChartView_TV(new LMC_ChartView(chartProfile));

    chartProfile->axisX()->setRange(0,1000);
    chartProfile->axisY()->setRange(-500,500);

    bProfileIsValid = false;
    if(bPureEditor) makeLayout();
}
void LMC_Form_Profile_Editor:: makeLayout()
{
    QHBoxLayout *layout_HA = new QHBoxLayout();
        QVBoxLayout *layout_VB = new QVBoxLayout();
            layout_VB->addWidget(chartView_TV);
            QHBoxLayout *layout_HC = new QHBoxLayout();
                QVBoxLayout *layout_VE = new QVBoxLayout();
                     layout_VE->addWidget(btnUpdate);
                     layout_VE->addWidget(btnLoad);
                     layout_VE->addWidget(btnSave);
                 layout_HC->addLayout(layout_VE);
             layout_VB->addLayout(layout_HC);
        QWidget *widgetMain = new QWidget;
            widgetMain->setLayout(layout_VB);
        QSplitter *splitterTable = new QSplitter;
            splitterTable->addWidget(widgetMain);
            splitterTable->addWidget(tableView);
        layout_HA->addWidget(splitterTable);
    setLayout(layout_HA);
    setWindowTitle(tr("Profile Editor"));
    resize(1000,600);
}

void LMC_Form_Profile_Editor::lockEditor(bool bLock)
{
    lockData(bLock);
    btnLoad->setEnabled(!bLock);
    btnSave->setEnabled(!bLock);
    btnUpdate->setEnabled(!bLock);
}

void LMC_Form_Profile_Editor::lockData(bool bLock)
{
    if(bLock == true){
        tableModel->lockData(true);
    }
    else{
        tableModel->lockData(false);
    }
}

void LMC_Form_Profile_Editor::onBtnLoad()
{
    QString fileName = QFileDialog::getOpenFileName(this, tr("Open Profile File"),strBeforeDir, tr("Profile XML Files (*.XPF *.XML)"));
    if (fileName.isEmpty())   return;
    strBeforeDir = fileName;
    QFile file(fileName);
    if (!file.open(QFile::ReadOnly | QFile::Text)) {
        QMessageBox::warning(this, tr("Open Profile File"), tr("Error : Cannot open file in ReadOnly|Text Mode\n %1\n%2.").arg(fileName).arg(file.errorString()));
        return;
    }
    tableModel->removeRows(0,tableModel->rowCount());

    LMC_XML_Reader_Profile reader;
    if (!reader.readXPF(&file)) {
        QMessageBox::warning(this, tr("QXmlStream Profile File"),tr("Parse error in file %1:\n\n%2").arg(fileName).arg(reader.errorString()));
        return;
    }
    foreach (LMC_Profile_Unit profile_Unit, reader.listProfileUnit){
        int nRow = tableModel->rowCount();
        tableModel->insertRow(nRow);
        tableModel->setProfileUnit(nRow,profile_Unit);
    }
    if(bIsEditor)  chartProfile->setTitle(QString("Load from : ")+fileName);
}
void LMC_Form_Profile_Editor::onBtnSave()
{
    QString fileName = QFileDialog::getSaveFileName(this, tr("Save As Profile File"), strBeforeDir,tr("Profile Files (*.XPF *.XML)"));
    if (fileName.isEmpty())  return;
    strBeforeDir = fileName;
    QFile file(fileName);
    if (!file.open(QFile::WriteOnly | QFile::Text)) {
        QMessageBox::warning(this, tr("Open Profile File"),tr("Error : Cannot open file in WriteOnly|Text Mode\n %1\n%2.").arg(fileName).arg(file.errorString()));
        return;
    }
    LMC_XML_Writer_Profile writer;
    writer.writeXPF(&file,tableModel->listProfileUnit);
    if(bIsEditor)  chartProfile->setTitle(QString("Save As : ")+fileName);
    return;
}

void LMC_Form_Profile_Editor::onBtnUpdate()
{
    float timeStart=0;
    float timeSpan =0;
    float value = 0;
    fTotalTime = timeStart;

    int nCol,nRow=0;

    bProfileIsValid = false;
    tableModel->lockData(true);
    lineProfile->clear();

    bool bProfileTableIsValid;
    nRow = tableModel->rowCount();
    if(nRow<=0 || nRow > PROFILE_COUNT_MAX){
        QMessageBox::critical(this, tr("Update Failed!"),QString(tr("Error : INVALID_PROFILE_COUNT\nProfile Count Error!\n Too many(>%1) or too small(<1) profile points")).arg(PROFILE_COUNT_MAX));
    }
    else{//프로필개수가 유효함
        //아이텀이 없는 마당에 빈 아이텀추가,simplify하여 공백등을 없앤다.
        for(nRow = 0;nRow<tableModel->rowCount();nRow++){
            for(nCol = 0;nCol < PROFILE_UNIT_FIELD_COMMENT;nCol++){
                QString strData = tableModel->data(tableModel->index(nRow,nCol),Qt::DisplayRole).toString();
                strData = strData.simplified().replace(" ","");
                tableModel->setData(tableModel->index(nRow,nCol),strData,Qt::DisplayRole);
            }
        }

        LMC_Profile_Unit unitTemp = tableModel->listProfileUnit.at(0);
        if(nextValue(0,unitTemp.getFieldContent(PROFILE_UNIT_FIELD_TIMESTART),&timeStart) &&  timeStart>=0){
            bProfileTableIsValid = true;
            //lineProfile->clear();
            for(nRow=0;nRow<tableModel->rowCount();nRow++){// 매 프로필항목의 자동값설정 및 검사
                unitTemp = tableModel->listProfileUnit.at(nRow);
                //시작시간
                timeStart = timeStart + timeSpan;
                tableModel->setData(tableModel->index(nRow,PROFILE_UNIT_FIELD_TIMESTART),QString("%1").arg(timeStart));
                //지속시간
                if(nextValue(timeSpan,unitTemp.getFieldContent(PROFILE_UNIT_FIELD_TIMESPAN),&timeSpan) && timeSpan > 0){
                    tableModel->setData(tableModel->index(nRow,PROFILE_UNIT_FIELD_TIMESPAN),QString("%1").arg(timeSpan));
                }
                else{
                    QMessageBox::critical(this, tr("Update Failed!"),QString(tr("Error : INVALID_TIME_SPAN\n\tProfile No : %1\n\tProfile Column : %2")).arg(nRow).arg(PROFILE_UNIT_FIELD_TIMESPAN));
                    tableModel->setData(tableModel->index(nRow,PROFILE_UNIT_FIELD_COMMENT),QString("ERR: INVALID_TIME_SPAN"));
                    tableView->setCurrentIndex(tableModel->index(nRow,PROFILE_UNIT_FIELD_TIMESPAN));
                    bProfileTableIsValid = false;
                    break;
                }
                //프로필값
                if(nextValue(value,unitTemp.getFieldContent(PROFILE_UNIT_FIELD_VALUE),&value)){
                    tableModel->setData(tableModel->index(nRow,PROFILE_UNIT_FIELD_VALUE),QString("%1").arg(value));
                }
                else{
                    QMessageBox::critical(this, tr("Update Failed!"),QString(tr("Error : INVALID_VALUE\n\tProfile No : %1\n\tProfile Column : %2")).arg(nRow).arg(PROFILE_UNIT_FIELD_VALUE));
                    tableModel->setData(tableModel->index(nRow,PROFILE_UNIT_FIELD_COMMENT),QString("ERR: INVALID_VALUE"));
                    tableView->setCurrentIndex(tableModel->index(nRow,PROFILE_UNIT_FIELD_VALUE));
                    bProfileTableIsValid = false;
                    break;
                }

                if(nRow == 0){
                    fValueMax = value;
                    fValueMin = value;
                }
                else{
                    if(fValueMax<value)  fValueMax = value;
                    if(fValueMin>value)  fValueMin = value;
                }

                fTotalTime = timeStart + timeSpan;
                //Chart에 추가
                lineProfile->append(timeStart,value);
                lineProfile->append(timeStart+timeSpan,value);
            }
            if(bProfileTableIsValid == true){//Update 성공
                bProfileIsValid = true;
                QMessageBox::information(this, tr("Update Successed!"),
                                             QString(tr("Successfully  Updated!\n Max Value : %1 \n Min Value : %2 \n Total Time : %3 (Tunit -ms)%4"))
                                             .arg(fValueMax)
                                             .arg(fValueMin)
                                             .arg(fTotalTime)
                                             );
            }
        }
        else{
            QMessageBox::critical(this, tr("Update Failed!"),QString(tr("Error : INVALID_START_TIME\n\tProfile No : %1\n\tProfile Column : %2")).arg(0).arg(0));
            tableModel->setData(tableModel->index(0,PROFILE_UNIT_FIELD_COMMENT),QString("ERR: INVALID_START_TIME"));
            tableView->setCurrentIndex(tableModel->index(0,PROFILE_UNIT_FIELD_TIMESTART));
        }
    }
    //Update Chart Axis
    if (fTotalTime <= 0) fTotalTime = 1000;
    if(fValueMax<=fValueMin)fValueMax=fValueMin+100;
    chartProfile->axisX()->setRange(0,fTotalTime *12/10);
    chartProfile->axisY()->setRange(fValueMin-(fValueMax-fValueMin)/10,fValueMax+(fValueMax-fValueMin)/10);

    lockData(false);
}

void LMC_Form_Profile_Editor::onDoubleClicked(const QModelIndex &index)
{
    if(!index.isValid() || !bProfileIsValid) return;
    indicateChartProfile(index.row());
}

void LMC_Form_Profile_Editor::onTableModelDataChanged(const QModelIndex &topLeft, const QModelIndex &bottomRight, const QVector<int> &/*roles*/)
{
    if(topLeft.column() >= PROFILE_UNIT_FIELD_TIMESPAN && topLeft.column()<= PROFILE_UNIT_FIELD_VALUE ){
        bProfileIsValid = false;
    }
    else if(bottomRight.column() >= PROFILE_UNIT_FIELD_TIMESPAN && bottomRight.column()<= PROFILE_UNIT_FIELD_VALUE ){
        bProfileIsValid = false;
    }
}

bool LMC_Form_Profile_Editor::nextValue(float fBefore,QString strOperation,float *fNext)
{
    bool bResult ;
    if(strOperation == "") strOperation  = "0+";
    *fNext = strOperation.toFloat(&bResult);
    if(bResult){
        return true;
    }
    else{
        if(strOperation.length()>1){
            char cOperand = strOperation.at(strOperation.length()-1).toLatin1();
            strOperation.remove(strOperation.length()-1,1);
            *fNext = strOperation.toFloat(&bResult);
            if(bResult){
                switch(cOperand){
                case '+':
                    *fNext = fBefore + (*fNext);
                    return true;
                    break;
                case '-':
                    *fNext = fBefore - (*fNext);
                    return true;
                    break;
                case '*':
                    *fNext = fBefore * (*fNext);
                    return true;
                    break;
                default:
                    return false;
                    break;
                }
            }
        }
    }
    return false;
}
bool LMC_Form_Profile_Editor::indicateChartProfile(int nProfileNo)
{
    lineAreaUpper->clear();
    lineAreaLower->clear();
    if(nProfileNo < 0) return true;
    if(lineProfile->count()>(nProfileNo*2+1)){
        lineAreaUpper->append(lineProfile->at(nProfileNo*2));
        lineAreaUpper->append(lineProfile->at(nProfileNo*2+1));
        lineAreaLower->append(lineProfile->at(nProfileNo*2).x(),-10000);
        lineAreaLower->append(lineProfile->at(nProfileNo*2+1).x(),-10000);
        return true;
    }
    else{
        return false;
    }
}
