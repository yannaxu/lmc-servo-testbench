#include "lmc_form_function_devcheck.h"

#include "lmc_servo_testbench_defines.h"

#include "Servo_Unit/lmc_servo_unit.h"

#include <QtWidgets>

#include "Project_App_Manage/lmc_projecttree_item.h"

LMC_Form_Function_DevCheck::LMC_Form_Function_DevCheck(LMC_Servo_Unit *paraServoUnit)
    :LMC_Form_Function(paraServoUnit,FUNCTION_DEVCHECK)
{
    tableData = new QTableWidget(this);

    txtFileName = new QLineEdit();
    txtFileName->setEnabled(false);
    txtFileName->setPlaceholderText(tr("To manage DevCheck function, DevCheck Base File(*.DCK) must be loaded."));

    btnLoad = new QPushButton(tr("&Open"));
    btnLoad->setShortcut(QKeySequence("Ctrl+O"));
    connect(btnLoad,SIGNAL(clicked()),this,SLOT(onBtnLoad()));

    btnRead = new QPushButton(tr("Read (F2)"));
    btnRead->setShortcut(QKeySequence(tr("Ctrl+F2")));
    connect(btnRead,SIGNAL(clicked()),this,SLOT(onBtnRead()));

    btnWrite = new QPushButton(tr("Write (F4)"));
    btnWrite->setShortcut(QKeySequence(tr("Ctrl+F4")));
    connect(btnWrite,SIGNAL(clicked()),this,SLOT(onBtnWrite()));

    btnClearLog = new QPushButton(tr("Clear Log(F1)"));
    btnClearLog->setShortcut(QKeySequence(tr("F1")));
    connect(btnClearLog,SIGNAL(clicked()),this,SLOT(onBtnClearLog()));

    QVBoxLayout *layout_VB = new QVBoxLayout();
        QHBoxLayout *layout_HC = new QHBoxLayout();
            layout_HC->addWidget(btnLoad);
            layout_HC->addWidget(txtFileName);
        QHBoxLayout *layout_HD = new QHBoxLayout();
            layout_HD->addWidget(tableData,4);
            QVBoxLayout *layout_VD = new QVBoxLayout();
                layout_VD->addSpacing(20);
                layout_VD->addWidget(btnClearLog);
                layout_VD->addSpacing(20);
                layout_VD->addWidget(btnRead);
                layout_VD->addWidget(btnWrite);
                layout_VD->addSpacing(20);
            layout_HD->addLayout(layout_VD);

        layout_VB->addLayout(layout_HC);
        layout_VB->addLayout(layout_HD);
        this->setLayout(layout_VB);

    ucFile_IsLoaded = 0;
}

void LMC_Form_Function_DevCheck::onBtnLoad()
{
    /*
    if(ucFile_IsLoaded == 1)
    {//close operation
        tableData->clear();
        btnLoad->setText(QString(tr("&Open Template")));
    }
    else if(ucFile_IsLoaded == 0)
    {//Open operation
        QString fileName = QFileDialog::getOpenFileName(this, tr("Open DevCheck Template"), (strLastDataFileName == "" ?QDir::currentPath():strLastDataFileName),tr("Excel files (*.CSV)"));
        if (fileName.isEmpty())  return;
        QFile fileLoad;
        fileLoad.setFileName(fileName);
        if (!fileLoad.open(QFile::ReadOnly)){
            QMessageBox::critical(this, tr("File Open Error"),tr("Cannot Open File!"));
            return;
        }

        if(QFileInfo(fileLoad).suffix().toUpper() == QString("CSV"))
        {
            QTextStream fileStream(&fileLoad);
            tableData->clear();
            listData.clear();

            bool bResult = false;
            QString line;
            if(!fileStream.atEnd())
            {
                line = fileStream.readLine();
                if(line.split(',').at(1) == "DevCheck_2023")
                {
                    if(!fileStream.atEnd())
                    {
                        line = fileStream.readLine();
                        line = fileStream.readLine();
                        QString strTemp = static_cast<QString>(line.split(',').at(0));
                        if(listDevCheck_Class_Comment.)

                            if(!fileStream.atEnd())
                        {
                            line = fileStream.readLine();
                            monitorSetting.usTsample = static_cast<QString>(line.split(',').at(1)).toUShort();

                            if(!fileStream.atEnd())
                            {
                                line = fileStream.readLine();
                                monitorSetting.fTin = static_cast<QString>(line.split(',').at(1)).toFloat();

                                if(!fileStream.atEnd())
                                {
                                    line = fileStream.readLine();
                                    monitorSetting.ulNsample = static_cast<QString>(line.split(',').at(1)).toULong();

                                    if(!fileStream.atEnd())
                                    {
                                        line = fileStream.readLine();
                                        monitorSetting.ulNsample_received = static_cast<QString>(line.split(',').at(1)).toULong();

                                        if(!fileStream.atEnd())
                                        {
                                            line = fileStream.readLine();
                                            monitorSetting.ulNsample_OffliningReceived = static_cast<QString>(line.split(',').at(1)).toULong();

                                            if(!fileStream.atEnd())
                                            {
                                                line = fileStream.readLine();
                                                QStringList strSplited;
                                                int nTrace_Poiner = 0;
                                                int nTraceCount = static_cast<QString>(line.split(',').at(1)).toInt();
                                                TRACE_OPTION pListTraceOption[nTraceCount];
                                                if(!fileStream.atEnd())
                                                {
                                                    line = fileStream.readLine();
                                                    if(!fileStream.atEnd())
                                                    {
                                                        line = fileStream.readLine();
                                                        if(!fileStream.atEnd())
                                                        {
                                                            line = fileStream.readLine();
                                                            strSplited = line.split(',');
                                                            for(nTrace_Poiner = 0;nTrace_Poiner<nTraceCount;nTrace_Poiner++)
                                                            {
                                                                pListTraceOption[nTrace_Poiner].bView =  static_cast<QString>(strSplited.at(1+nTrace_Poiner)).toInt();
                                                            }

                                                            if(!fileStream.atEnd())
                                                            {
                                                                line = fileStream.readLine();
                                                                strSplited = line.split(',');
                                                                for(nTrace_Poiner = 0;nTrace_Poiner<nTraceCount;nTrace_Poiner++)
                                                                {
                                                                    pListTraceOption[nTrace_Poiner].dAmplitude =  static_cast<QString>(strSplited.at(1+nTrace_Poiner)).toDouble();
                                                                }

                                                                if(!fileStream.atEnd())
                                                                {
                                                                    line = fileStream.readLine();
                                                                    strSplited = line.split(',');
                                                                    for(nTrace_Poiner = 0;nTrace_Poiner<nTraceCount;nTrace_Poiner++)
                                                                    {
                                                                        pListTraceOption[nTrace_Poiner].dOffset =  static_cast<QString>(strSplited.at(1+nTrace_Poiner)).toDouble();
                                                                    }

                                                                    if(!fileStream.atEnd())
                                                                    {
                                                                        line = fileStream.readLine();
                                                                        strSplited = line.split(',');
                                                                        for(nTrace_Poiner = 0;nTrace_Poiner<nTraceCount;nTrace_Poiner++)
                                                                        {
                                                                            pListTraceOption[nTrace_Poiner].ucTraceID =  static_cast<QString>(strSplited.at(1+nTrace_Poiner)).toInt();
                                                                        }
                                                                    }

                                                                    if(!fileStream.atEnd())
                                                                    {
                                                                        line = fileStream.readLine();
                                                                        if(!fileStream.atEnd())
                                                                        {
                                                                            line = fileStream.readLine();
                                                                            strSplited = line.split(',');
                                                                            for(nTrace_Poiner = 0;nTrace_Poiner<nTraceCount;nTrace_Poiner++)
                                                                            {
                                                                                pListTraceOption[nTrace_Poiner].ucTraceColor =  static_cast<QString>(strSplited.at(1+nTrace_Poiner)).toInt();
                                                                            }

                                                                            if(!fileStream.atEnd())
                                                                            {
                                                                                line = fileStream.readLine();
                                                                                strSplited = line.split(',');
                                                                                for(nTrace_Poiner = 0;nTrace_Poiner<nTraceCount;nTrace_Poiner++)
                                                                                {
                                                                                    pListTraceOption[nTrace_Poiner].ucTraceVarType =  static_cast<QString>(strSplited.at(1+nTrace_Poiner)).toInt();
                                                                                }

                                                                                if(!fileStream.atEnd())
                                                                                {
                                                                                    line = fileStream.readLine();
                                                                                    if(!fileStream.atEnd())
                                                                                    {
                                                                                        line = fileStream.readLine();
                                                                                        strSplited = line.split(',');
                                                                                        for(nTrace_Poiner = 0;nTrace_Poiner<nTraceCount;nTrace_Poiner++)
                                                                                        {
                                                                                            pListTraceOption[nTrace_Poiner].strComment =  static_cast<QString>(strSplited.at(1+nTrace_Poiner));
                                                                                            monitorSetting.seriesTrace.append(pListTraceOption[nTrace_Poiner]);
                                                                                        }
                                                                                        monitorSetting.usSizeOfSingleDataFrame = getSizeOfTraces(monitorSetting);

                                                                                        if(pcMonitorData != NULL) {
                                                                                            delete [] pcMonitorData;
                                                                                            pcMonitorData = NULL;
                                                                                        }
                                                                                        int nReadLen = monitorSetting.ulNsample_received*monitorSetting.usSizeOfSingleDataFrame;
                                                                                        pcMonitorData = new char[nReadLen];



                                                                                        unsigned long ulNsample_Received_Pointer = 0;
                                                                                        for(ulNsample_Received_Pointer = 0;ulNsample_Received_Pointer<monitorSetting.ulNsample_received;ulNsample_Received_Pointer++)
                                                                                        {
                                                                                            if(!fileStream.atEnd())
                                                                                            {
                                                                                                line = fileStream.readLine();
                                                                                                strSplited = line.split(',');
                                                                                                int nMiniOffset = 0;

                                                                                                for(nTrace_Poiner = 0;nTrace_Poiner<nTraceCount;nTrace_Poiner++)
                                                                                                {
                                                                                                    char *pcDataAt = pcMonitorData+ulNsample_Received_Pointer*monitorSetting.usSizeOfSingleDataFrame + nMiniOffset;
                                                                                                    nMiniOffset += sizeOfVarType(pListTraceOption[nTrace_Poiner].ucTraceVarType);
                                                                                                    if(pListTraceOption[nTrace_Poiner].ucTraceVarType == VAR_TYPE_SChar)
                                                                                                    {
                                                                                                        signed int snValue = static_cast<QString>(strSplited.at(nTrace_Poiner+1)).toInt();
                                                                                                        signed char scTmp = snValue;
                                                                                                        memcpy(pcDataAt,&scTmp,sizeOfVarType(pListTraceOption[nTrace_Poiner].ucTraceVarType));

                                                                                                    }
                                                                                                    else if(pListTraceOption[nTrace_Poiner].ucTraceVarType == VAR_TYPE_UChar)
                                                                                                    {
                                                                                                        unsigned int unValue = static_cast<QString>(strSplited.at(nTrace_Poiner+1)).toUInt();
                                                                                                        unsigned char ucTmp = unValue;
                                                                                                        memcpy(pcDataAt,&ucTmp,sizeOfVarType(pListTraceOption[nTrace_Poiner].ucTraceVarType));

                                                                                                    }
                                                                                                    else if(pListTraceOption[nTrace_Poiner].ucTraceVarType == VAR_TYPE_SHORT)
                                                                                                    {
                                                                                                        signed short sTmp = static_cast<QString>(strSplited.at(nTrace_Poiner+1)).toShort();
                                                                                                        memcpy(pcDataAt,&sTmp,sizeOfVarType(pListTraceOption[nTrace_Poiner].ucTraceVarType));

                                                                                                    }
                                                                                                    else if(pListTraceOption[nTrace_Poiner].ucTraceVarType == VAR_TYPE_USHORT)
                                                                                                    {
                                                                                                        unsigned short usTmp = static_cast<QString>(strSplited.at(nTrace_Poiner+1)).toUShort();
                                                                                                        memcpy(pcDataAt,&usTmp,sizeOfVarType(pListTraceOption[nTrace_Poiner].ucTraceVarType));

                                                                                                    }
                                                                                                    else if(pListTraceOption[nTrace_Poiner].ucTraceVarType == VAR_TYPE_LONG)
                                                                                                    {
                                                                                                        signed long lTmp = static_cast<QString>(strSplited.at(nTrace_Poiner+1)).toLong();
                                                                                                        memcpy(pcDataAt,&lTmp,sizeOfVarType(pListTraceOption[nTrace_Poiner].ucTraceVarType));

                                                                                                    }
                                                                                                    else if(pListTraceOption[nTrace_Poiner].ucTraceVarType == VAR_TYPE_ULONG)
                                                                                                    {
                                                                                                        unsigned long ulTmp = static_cast<QString>(strSplited.at(nTrace_Poiner+1)).toULong();
                                                                                                        memcpy(pcDataAt,&ulTmp,sizeOfVarType(pListTraceOption[nTrace_Poiner].ucTraceVarType));

                                                                                                    }
                                                                                                    else if(pListTraceOption[nTrace_Poiner].ucTraceVarType == VAR_TYPE_FLOAT)
                                                                                                    {
                                                                                                        float fTmp = static_cast<QString>(strSplited.at(nTrace_Poiner+1)).toFloat();
                                                                                                        memcpy(pcDataAt,&fTmp,sizeOfVarType(pListTraceOption[nTrace_Poiner].ucTraceVarType));

                                                                                                    }
                                                                                                    else if(pListTraceOption[nTrace_Poiner].ucTraceVarType == VAR_TYPE_DOUBLE)
                                                                                                    {
                                                                                                        double dTmp = static_cast<QString>(strSplited.at(nTrace_Poiner+1)).toDouble();
                                                                                                        memcpy(pcDataAt,&dTmp,sizeOfVarType(pListTraceOption[nTrace_Poiner].ucTraceVarType));

                                                                                                    }
                                                                                                }
                                                                                            }
                                                                                        }

                                                                                        chartMonitor->setTitle(fileName);
                                                                                        strLastDataFileName = fileName;
                                                                                        updateMonitorSetting(true);
                                                                                        setMonitorViewerState(MonitorViewerState_Tool_Loaded);
                                                                                        processMonitorData();

                                                                                        bResult = true;

                                                                                    }
                                                                                }
                                                                            }

                                                                        }
                                                                    }
                                                                }
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
                if(bResult == false)
                {

                }
            }
        }
        fileLoad.close();
    }
    */
}

void LMC_Form_Function_DevCheck::onBtnClearLog()
{

}

void LMC_Form_Function_DevCheck::onBtnRead()
{

}

void LMC_Form_Function_DevCheck::onBtnWrite()
{

}


