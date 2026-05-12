#include "lmc_form_function_profile.h"
#include "Project_App_Manage/lmc_projecttree_item.h"

#include <QtCharts/QAbstractAxis>
#include <QtCharts/QValueAxis>
#include "LMC_Common_Class/lmc_chartview.h"
#include "LMC_Common_Class/lmc_widget_chartview_tv.h"

#include "Servo_Unit/lmc_servo_unit.h"

#include "lmc_servo_testbench_defines.h"

LMC_Form_Function_Profile::LMC_Form_Function_Profile(LMC_Servo_Unit *paraServoUnit)
    :LMC_Form_Function(paraServoUnit,FUNCTION_PROFILE)
{
    timerOneProfile = new QTimer();
    timerOneProfile->setSingleShot(true);
    connect(timerOneProfile,SIGNAL(timeout()),this,SLOT(onTimerOneProfile()));

    timerVirtualProfile = new QTimer();
    timerVirtualProfile->setInterval(50);
    connect(timerVirtualProfile,SIGNAL(timeout()),this,SLOT(onTimerVirtualProfile()));

    timeClock= new QTime();

    profileEditor = new LMC_Form_Profile_Editor(false,this);
    profileEditor->chartView_TV->setParent(this);

    chartApplied= new QChart();
    lineApplied = new QLineSeries();
    lineApplied->setName(tr("Applied"));
    lineApplying = new QLineSeries();
    lineApplying->append(0,0);
    lineApplying->append(0,0);
    lineApplying->setName(tr("Appling"));
    chartApplied->addSeries(lineApplied);
    chartApplied->addSeries(lineApplying);
    chartApplied->createDefaultAxes();
    chartApplied->legend()->hide();

    LMC_ChartView *chartViewApplied = new LMC_ChartView(chartApplied,this);
    chartView_TV_applied = new LMC_Widget_ChartView_TV(chartViewApplied);

    chartApplied->axisX()->setRange(0,1000);
    chartApplied->axisY()->setRange(-500,500);

    btnReset = new QPushButton(tr("Reset"));
    connect(btnReset,SIGNAL(clicked()),this,SLOT(onBtnReset()));
    btnConfigure = new QPushButton(tr("Configure"));
    connect(btnConfigure,SIGNAL(clicked()),this,SLOT(onBtnConfigure()));
    btnBeginEnd = new QPushButton(tr("Begin"));
    connect(btnBeginEnd,SIGNAL(clicked()),this,SLOT(onBtnBeginEnd()));
    btnStopPlay = new QPushButton(tr("Stop"));
    connect(btnStopPlay,SIGNAL(clicked()),this,SLOT(onBtnStopPlay()));

    btnNext = new QPushButton(tr("Next"));
    connect(btnNext,SIGNAL(clicked()),this,SLOT(onBtnNext()));

    comboProfileType = new QComboBox(this);
    connect(comboProfileType,SIGNAL(currentIndexChanged(int)),this,SLOT(onCurrentIndexChanged_ProfileType(int)));

    comboVariableType = new QComboBox(this);
    comboVariableType->addItem(tr("Char"),VAR_TYPE_SChar);
    comboVariableType->addItem(tr("U-Char"),VAR_TYPE_UChar);
    comboVariableType->addItem(tr("Short"),VAR_TYPE_SHORT);
    comboVariableType->addItem(tr("U-Short"),VAR_TYPE_USHORT);
    comboVariableType->addItem(tr("Long"),VAR_TYPE_LONG);
    comboVariableType->addItem(tr("U-Long"),VAR_TYPE_ULONG);
    comboVariableType->addItem(tr("Float32"),VAR_TYPE_FLOAT);
    comboVariableType->addItem(tr("Double64"),VAR_TYPE_DOUBLE);

    comboProfileType->addItem(tr("Speed"),PROFILE_TYPE_SPEED);
    comboProfileType->addItem(tr("Moment"),PROFILE_TYPE_MOMENT);
    comboProfileType->addItem(tr("Position"),PROFILE_TYPE_POSITION);
    comboProfileType->addItem(tr("Custom0"),PROFILE_TYPE_CUSTOM0);
    comboProfileType->addItem(tr("Custom1"),PROFILE_TYPE_CUSTOM1);
    comboProfileType->addItem(tr("Custom2"),PROFILE_TYPE_CUSTOM2);
    comboProfileType->addItem(tr("Custom3"),PROFILE_TYPE_CUSTOM3);
    comboProfileType->addItem(tr("Custom4"),PROFILE_TYPE_CUSTOM4);


    txtValueWeight = new QLineEdit();
    txtValueWeight->setText("1.0");
    txtTimeWeight = new QLineEdit();
    txtTimeWeight->setText("1.0");

    txtRepeatCount = new QLineEdit();
    txtRepeatCount->setText("1");
    txtDirectValue = new QLineEdit();
    txtDirectValue->setPlaceholderText(tr("Direct Value"));
    btnDirectValue = new QPushButton(tr("Direct Value"));
    connect(btnDirectValue,SIGNAL(clicked()),this,SLOT(onBtnDirectValue()));

    txtClock = new QLineEdit();
    txtClock->setPlaceholderText(tr("Profile Clock"));

    QHBoxLayout *layout_HA = new QHBoxLayout();
        QGridLayout *layout_GH = new QGridLayout();
            layout_GH->addWidget(new QLabel(tr("T Weight")),0,0);
            layout_GH->addWidget(new QLabel(tr("V Weight")),1,0);
            layout_GH->addWidget(new QLabel(tr("Repeat")),2,0);
            layout_GH->addWidget(txtTimeWeight,0,1);
            layout_GH->addWidget(txtValueWeight,1,1);
            layout_GH->addWidget(txtRepeatCount,2,1);
        QVBoxLayout *layout_VI = new QVBoxLayout();
            layout_VI->addWidget(btnReset);
            layout_VI->addWidget(btnConfigure);
            layout_VI->addWidget(btnBeginEnd);
        QVBoxLayout *layout_VJ = new QVBoxLayout();
            layout_VJ->addWidget(btnStopPlay);
            layout_VJ->addWidget(btnNext);
            QHBoxLayout *layout_HZ = new QHBoxLayout();
                layout_HZ->addWidget(txtDirectValue);
                layout_HZ->addWidget(btnDirectValue);
            layout_VJ->addLayout(layout_HZ);
        QVBoxLayout *layout_VF = new QVBoxLayout();
            layout_VF->addWidget(profileEditor->btnUpdate);
            layout_VF->addWidget(profileEditor->btnLoad);
            layout_VF->addWidget(profileEditor->btnSave);
        QHBoxLayout *layout_HC = new QHBoxLayout();
            QVBoxLayout *layout_GX = new QVBoxLayout();
            layout_GX->addWidget(new QLabel(tr("Profile")));
            layout_GX->addWidget(comboProfileType);
            layout_GX->addWidget(comboVariableType);
            layout_HC->addLayout(layout_GX);

            layout_HC->addLayout(layout_GH);
            layout_HC->addLayout(layout_VI);
            layout_HC->addLayout(layout_VJ);
            layout_HC->addWidget(txtClock);

        layout_HC->addStretch(20);
        layout_HC->addLayout(layout_VF);
            QWidget *widget_actions = new QWidget;
                widget_actions->setLayout(layout_HC);
        QSplitter *splitter_B = new QSplitter(Qt::Vertical);
            splitter_B->addWidget(profileEditor->chartView_TV);
            splitter_B->addWidget(chartView_TV_applied);
            splitter_B->addWidget(widget_actions);
            splitter_B->setStretchFactor(0,3);
            splitter_B->setStretchFactor(1,3);
            splitter_B->setStretchFactor(2,1);

        QSplitter *splitter_A = new QSplitter;
            splitter_A->addWidget(splitter_B);
            splitter_A->addWidget(profileEditor->tableView);
    layout_HA->addWidget(splitter_A);
    setLayout(layout_HA);

    setProfileState(ProfileState_Editing);
}

LMC_Form_Function_Profile::ProfileState LMC_Form_Function_Profile::getProfileState()
{
    return nProfileState;
}

void LMC_Form_Function_Profile::setProfileState(LMC_Form_Function_Profile::ProfileState paraProfileState)
{
    switch(paraProfileState){
    case ProfileState_Editing:
        profileEditor->lockEditor(false);
        txtValueWeight->setEnabled(true);
        txtTimeWeight->setEnabled(true);
        txtRepeatCount->setEnabled(true);
        comboProfileType->setEnabled(true);
        comboVariableType->setEnabled(true);
        btnBeginEnd->setEnabled(false);
        btnStopPlay->setEnabled(false);
        btnConfigure->setEnabled(true);
        btnDirectValue->setEnabled(false);
        btnNext->setEnabled(false);
        break;
    case ProfileState_Configured:
        profileEditor->lockEditor(true);
        txtValueWeight->setEnabled(false);
        txtTimeWeight->setEnabled(false);
        txtRepeatCount->setEnabled(false);
        comboProfileType->setEnabled(false);
        comboVariableType->setEnabled(false);
        btnConfigure->setEnabled(false);
        btnBeginEnd->setText(tr("Begin"));
        btnBeginEnd->setEnabled(true);
        btnStopPlay->setText(tr("Stop"));
        btnStopPlay->setEnabled(false);
        btnDirectValue->setEnabled(false);
        btnNext->setEnabled(false);
        break;
    case ProfileState_Providing:
        btnBeginEnd->setText(tr("End"));
        btnStopPlay->setText(tr("Stop"));
        btnStopPlay->setEnabled(true);
        btnDirectValue->setEnabled(true);
        btnNext->setEnabled(true);
        break;
    case ProfileState_Stoped:
        btnBeginEnd->setText(tr("End"));
        btnStopPlay->setText(tr("Play"));
        btnStopPlay->setEnabled(true);
        btnDirectValue->setEnabled(true);
        btnNext->setEnabled(true);
        break;
    case ProfileState_Error:
        break;
    default:
        break;
    }
    nProfileState = paraProfileState;
}

uchar LMC_Form_Function_Profile::configureProfile()
{
    if(nProfileState != ProfileState_Editing)
    {
        QMessageBox::critical(this, tr("Prepare Error!"),tr("Invalid Condition to Configure."));
        return LMC_COMM_ASK_FAIL_INVALID;
    }
    if(profileEditor->bProfileIsValid == false)
    {
        QMessageBox::critical(this, tr("Prepare Error!"),tr("Please Update Profile Table."));
        return LMC_COMM_ASK_FAIL_INVALID;
    }
    bool bResult;
    fValueWeight = txtValueWeight->text().toFloat(&bResult);
    if(!bResult){
        QMessageBox::critical(this, tr("Profile Configure Error"),tr("Value Weight is ambigous."));
        return LMC_COMM_ASK_FAIL_INVALID;
    }
    fTimeWeight  = txtTimeWeight->text().toFloat(&bResult);
    if(!bResult){
        QMessageBox::critical(this, tr("Profile Configure Error"),tr("Time Weight is ambigous."));
        return LMC_COMM_ASK_FAIL_INVALID;
    }
    nRepeat  = txtRepeatCount->text().toUInt(&bResult);
    if(!bResult){
        QMessageBox::critical(this, tr("Profile Configure Error"),tr("Repeat Field is ambigous."));
        return LMC_COMM_ASK_FAIL_INVALID;
    }
    ucProfileType = comboProfileType->currentData().toUInt();
    ucVariableType = comboVariableType->currentData().toUInt();

    nRepeated  = 0;
    chartApplied->axisX()->setRange(0,1.2*fTimeWeight*nRepeat*profileEditor->fTotalTime);
    float fVAxisMax = fValueWeight*profileEditor->fValueMax;
    float fVAxisMin = fValueWeight*profileEditor->fValueMin;
    float fVAxisRange = qAbs(fVAxisMax-fVAxisMin);
    if(fVAxisRange <=0) fVAxisRange = 100;
    chartApplied->axisY()->setRange(fVAxisMin-fVAxisRange/10,fVAxisMin+fVAxisRange*1.1);

    uchar ucResult = LMC_COMM_ASK_SUCCESS;
    uchar ucAskResult = LMC_COMM_ASK_FAIL_INVALID;
    uchar pucValue[8];
    memset(pucValue,0,8);
    printConsole(tr("Profile Configure Started."));
    ucAskResult = pServoUnit->profileOperation(PACKET_ID_PROFILE_CONFIGURE,ucProfileType,ucVariableType,pucValue,&ucResult);
    if(ucAskResult == LMC_COMM_ASK_SUCCESS){
        if(ucResult == PROFILE_CONFIGURE_SUCCESS){
            setProfileState(ProfileState_Configured);
            printConsole(tr("Profile Configure Successed."));
        }        
        else if(ucResult == PROFILE_CONFIGURE_FAIL_INVALID_STATE){
            QMessageBox::critical(this, tr("PROFILE_CONFIGURE_ERROR"),tr("Can not make Servo  Ready to Profile Mode! \nIt seems profile-order function is yet configured, please unconfigure/reset before trying configuration.\n:: Servo Rejected!"));
            printConsole(tr("Profile Configure : Failed."));
        }
        else if(ucResult == PROFILE_CONFIGURE_FAIL_INVALID_ID){
            QMessageBox::critical(this, tr("PROFILE_CONFIGURE_ERROR"),tr("Can not make Servo  Ready to Profile Mode! \nIt seems device-side- firmware dose not support ProfileID you selected, Sorry\n:: Servo Rejected!"));
            printConsole(tr("Profile Configure : Failed."));
        }
        else if(ucResult == PROFILE_CONFIGURE_FAIL_CONFIGURED_ID){
            QMessageBox::critical(this, tr("PROFILE_CONFIGURE_ERROR"),tr("Can not make Servo  Ready to Profile Mode! \nIt seems device configured ProfileID you selected yet, Please confirm.\n:: Servo Rejected!"));
            printConsole(tr("Profile Configure : Failed."));
        }
        else if(ucResult == PROFILE_CONFIGURE_FAIL_INVALID_VARTYPE){
            QMessageBox::critical(this, tr("PROFILE_CONFIGURE_ERROR"),tr("Can not make Servo  Ready to Profile Mode! \nIt seems device selected ProfileID is invalid, Please confirm.\n:: Servo Rejected!"));
            printConsole(tr("Profile Configure : Failed."));
        }
        else{
            QMessageBox::critical(this, tr("PROFILE_CONFIGURE_ERROR"),tr("Can not make Servo  Ready to Profile Mode! :: Servo Rejected!"));
            printConsole(tr("Profile Configure : Failed."));
        }
        return ucResult;
    }
    else{
        QMessageBox::critical(this, tr("PROFILE_CONFIGURE_ERROR"),tr("Can not make Servo  Ready to Profile Mode! :: Unknown Problems."));
        printConsole(tr("Profile Configure : Failed."));
        return ucAskResult;
    }
}

uchar LMC_Form_Function_Profile::unconfigureProfile()
{
    uchar ucResult = LMC_COMM_ASK_SUCCESS;
    uchar pucValue[8];
    memset(pucValue,0,8);
    uchar ucRet = pServoUnit->profileOperation(PACKET_ID_PROFILE_UNCONFIGURE,ucProfileType,ucVariableType,pucValue,&ucResult);
    setProfileState(ProfileState_Editing);
    return ucRet;
}

uchar LMC_Form_Function_Profile::beginProfile()
{
    for(int row =0; row<profileEditor->tableModel->rowCount();row++ ){
        profileEditor->tableModel->setData(profileEditor->tableModel->index(row,PROFILE_UNIT_FIELD_COMMENT),QString(""));
    }
    lineApplied->clear();
    nCurrentProfileIndex = 0;
    nRepeated = 0;
    uchar pucValue[8];
    memset(pucValue,0,8);
    uchar ucResult = LMC_COMM_ASK_SUCCESS;
    uchar ucRet = pServoUnit->profileOperation(PACKET_ID_PROFILE_BEGIN,ucProfileType,ucVariableType,pucValue,&ucResult);
    if(ucRet == LMC_COMM_ASK_SUCCESS){
        setProfileState(ProfileState_Providing);
        float fStartTime = profileEditor->tableModel->listProfileUnit.at(nCurrentProfileIndex).strTimeStart.toFloat()*fTimeWeight;
        timeClock->start();
        timerVirtualProfile->start();
        timerOneProfile->start(fStartTime);
    }
    return LMC_COMM_ASK_SUCCESS;
}

uchar LMC_Form_Function_Profile::endProfile()
{
    timerOneProfile->stop();
    timerVirtualProfile->stop();
    uchar pucValue[8];
    memset(pucValue,0,8);
    uchar ucResult = LMC_COMM_ASK_SUCCESS;
    uchar ucRet = pServoUnit->profileOperation(PACKET_ID_PROFILE_END,ucProfileType,ucVariableType,pucValue,&ucResult);
    if(ucRet == LMC_COMM_ASK_SUCCESS){
        if(nProfileState == ProfileState_Providing || nProfileState == ProfileState_Stoped){
            if(lineApplied->count()>0)  lineApplied->append(timeClock->elapsed(),lineApplied->points().last().y());
            setProfileState(ProfileState_Configured);
        }
    }
    lineApplying->replace(0,QPointF(0,0));
    lineApplying->replace(1,QPointF(0,0));
    return ucRet;
}

uchar LMC_Form_Function_Profile::stopProfile()
{
    timerOneProfile->stop();
    setProfileState(ProfileState_Stoped);
    return LMC_COMM_ASK_SUCCESS;
}

uchar LMC_Form_Function_Profile::playProfile()
{
    timerOneProfile->start();
    setProfileState(ProfileState_Providing);
    return LMC_COMM_ASK_SUCCESS;
}

uchar LMC_Form_Function_Profile::nextProfile()
{
    timerOneProfile->stop();
    timerOneProfile->setInterval(0);
    timerOneProfile->start();
    return LMC_COMM_ASK_SUCCESS;
}

void LMC_Form_Function_Profile::onCurrentIndexChanged_ProfileType(int)
{
    unsigned char ucProfileType = comboProfileType->currentData().toUInt();
    unsigned char ucVariableType_Want = VAR_TYPE_SHORT;
    if(ucProfileType == PROFILE_TYPE_POSITION) ucVariableType_Want = VAR_TYPE_LONG;
    else if(ucProfileType == PROFILE_TYPE_SPEED) ucVariableType_Want = VAR_TYPE_SHORT;
    else if(ucProfileType == PROFILE_TYPE_MOMENT) ucVariableType_Want = VAR_TYPE_SHORT;
    for(int i = 0; i<comboVariableType->count();i++)
    {
        if(comboVariableType->itemData(i).toUInt() == ucVariableType_Want)
        {
            comboVariableType->setCurrentIndex(i);
            break;
        }
    }
}

uchar LMC_Form_Function_Profile::sendProfileData(float fProfileValue, int nProfileNo)
{
    uchar pucValue[8];
    memset(pucValue,0,8);
    switch(ucVariableType){
    case VAR_TYPE_SChar:{
        signed char valueTemp = fProfileValue;
        fProfileValue = valueTemp;
        memcpy(pucValue,&valueTemp,sizeOfVarType(ucVariableType));
        break;}
    case VAR_TYPE_UChar:{
        unsigned char valueTemp = fProfileValue;
        fProfileValue = valueTemp;
        memcpy(pucValue,&valueTemp,sizeOfVarType(ucVariableType));
        break;}
    case VAR_TYPE_SHORT:{
        signed short valueTemp = fProfileValue;
        fProfileValue = valueTemp;
        memcpy(pucValue,&valueTemp,sizeOfVarType(ucVariableType));
        break;}
    case VAR_TYPE_USHORT:{
        unsigned short valueTemp = fProfileValue;
        fProfileValue = valueTemp;
        memcpy(pucValue,&valueTemp,sizeOfVarType(ucVariableType));
        break;}
    case VAR_TYPE_LONG:{
        signed long valueTemp = fProfileValue;
        fProfileValue = valueTemp;
        memcpy(pucValue,&valueTemp,sizeOfVarType(ucVariableType));
        break;}
    case VAR_TYPE_ULONG:{
        unsigned long valueTemp = fProfileValue;
        fProfileValue = valueTemp;
        memcpy(pucValue,&valueTemp,sizeOfVarType(ucVariableType));
        break;}
    case VAR_TYPE_FLOAT:{
        float valueTemp = fProfileValue;
        fProfileValue = valueTemp;
        memcpy(pucValue,&valueTemp,sizeOfVarType(ucVariableType));
        break;}
    case VAR_TYPE_DOUBLE:{
        double valueTemp = fProfileValue;
        fProfileValue = valueTemp;
        memcpy(pucValue,&valueTemp,sizeOfVarType(ucVariableType));
        break;}
    }

    uchar ucResult = LMC_COMM_ASK_SUCCESS;
    int nNowTime = timeClock->elapsed();
    lineApplying->replace(1,QPointF(nNowTime,fProfileValue));
    lineApplying->replace(0,QPointF(nNowTime,fProfileValue));
    if(lineApplied->count()==0){
        lineApplied->append(nNowTime,fProfileValue);
    }
    else{
        lineApplied->append(nNowTime,lineApplied->points().last().y());
        lineApplied->append(nNowTime,fProfileValue);
    }
    if(nProfileNo >= 0 && nProfileNo <profileEditor->tableModel->rowCount()){
        profileEditor->tableModel->setData(profileEditor->tableModel->index(nCurrentProfileIndex,PROFILE_UNIT_FIELD_COMMENT),QString(tr("%1")).arg(nRepeated+1));
        profileEditor->tableView->setCurrentIndex(profileEditor->tableModel->index(nCurrentProfileIndex,PROFILE_UNIT_FIELD_TIMESTART));
        profileEditor->indicateChartProfile(nCurrentProfileIndex);
    }
    else{
        printConsole(QString("Direct Value : %1").arg(fProfileValue));
    }
    return pServoUnit->profileOperation(PACKET_ID_PROFILE_DATA,ucProfileType,ucVariableType,pucValue,&ucResult);
}

void LMC_Form_Function_Profile::onBtnReset()
{
    endProfile();
    unconfigureProfile();
}

void LMC_Form_Function_Profile::onBtnConfigure()
{
    configureProfile();
}

void LMC_Form_Function_Profile::onBtnBeginEnd()
{
    if(nProfileState == ProfileState_Configured) beginProfile();
    else if(nProfileState == ProfileState_Providing || nProfileState == ProfileState_Stoped ) endProfile();
}

void LMC_Form_Function_Profile::onBtnStopPlay()
{
    if(nProfileState == ProfileState_Providing) stopProfile();
    else if(nProfileState == ProfileState_Stoped) playProfile();
}

void LMC_Form_Function_Profile::onBtnNext()
{
    if(getProfileState() == ProfileState_Providing || getProfileState() == ProfileState_Stoped){
        nextProfile();
    }
}

void LMC_Form_Function_Profile::onBtnDirectValue()
{
    if(getProfileState() == ProfileState_Providing || getProfileState() == ProfileState_Stoped){
        bool bResult;
        float fDirectValue = txtDirectValue->text().toFloat(&bResult);
        if(bResult){
             sendProfileData(fDirectValue);
             return;
        }
    }
    else printConsole(tr("Profile>>Operation skipped. Invalid Direct Profile Value or invalid state to send."));
}

void LMC_Form_Function_Profile::onTimerOneProfile()
{
    if(nRepeated >= nRepeat){
        endProfile();
        return ;
    }
    float fTimeSpan = profileEditor->tableModel->listProfileUnit.at(nCurrentProfileIndex).strTimeSpan.toFloat()*fTimeWeight;
    float fProfileValue = profileEditor->tableModel->listProfileUnit.at(nCurrentProfileIndex).strValue.toFloat()*fValueWeight;
    sendProfileData(fProfileValue,nCurrentProfileIndex);
    nCurrentProfileIndex++;
    if(nCurrentProfileIndex >= profileEditor->tableModel->rowCount())
    {
        nRepeated++;
        nCurrentProfileIndex = 0;
    }
    timerOneProfile->setInterval(fTimeSpan);
    if(nProfileState == ProfileState_Providing) timerOneProfile->start();
}

void LMC_Form_Function_Profile::onTimerVirtualProfile()
{
    QPointF newPoint(lineApplying->at(1)+QPointF(timerVirtualProfile->interval(),0));
    lineApplying->replace(1,newPoint);
    txtClock->setText(QString("%1 ms").arg(timeClock->elapsed()));
}
