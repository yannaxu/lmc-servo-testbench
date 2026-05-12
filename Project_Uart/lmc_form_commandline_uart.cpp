#include "lmc_form_commandline_uart.h"
#include "lmc_project_uart.h"

#include "lmc_servo_testbench_defines.h"

LMC_Form_CommandLine_Uart::LMC_Form_CommandLine_Uart(LMC_Project_Uart* paraProject)
    :LMC_Form_Project_Aux(static_cast<LMC_Project_Base*>(paraProject),PROJECT_AUX_COMMANDLINE)
{
    btnConnection = new QPushButton(QString(tr("Connection")),this);
    connect(btnConnection,SIGNAL(clicked()),this,SLOT(onBtnConnection()));

    btnClearComm = new QPushButton(QString(tr("Clear Comm")),this);
    connect(btnClearComm,SIGNAL(clicked()),this,SLOT(onBtnClearComm()));

    btnCommandTxt = new QPushButton(QString(tr("Command Txt")),this);
    connect(btnCommandTxt,SIGNAL(clicked()),this,SLOT(onBtnCommandTxt()));

    btnCommandHex = new QPushButton(QString(tr("Command Hex")),this);
    connect(btnCommandHex,SIGNAL(clicked()),this,SLOT(onBtnCommandHex()));

    editCommandTxt = new QLineEdit();
    editCommandTxt->setPlaceholderText(QString(tr("Txt Command Here!")));
    editCommandHex = new QLineEdit();
    editCommandHex->setPlaceholderText(QString(tr("Hex Command Here![0-9,A-F, Whitespace, comma only]")));

    QVBoxLayout *lay_VA = new QVBoxLayout;

    QGroupBox *groupComm = new QGroupBox(QString(tr("Comm Manage")));
    QHBoxLayout *lay_HB = new QHBoxLayout;
    lay_HB->addWidget(btnConnection);
    lay_HB->addWidget(btnClearComm);
    groupComm->setLayout(lay_HB);

    QGroupBox *groupCommandLine = new QGroupBox(QString(tr("Uart CommandLine")));
    QGridLayout *lay_GC = new QGridLayout;
    lay_GC->addWidget(btnCommandTxt,0,0);
    lay_GC->addWidget(editCommandTxt,0,1,1,2);
    lay_GC->addWidget(btnCommandHex,1,0);
    lay_GC->addWidget(editCommandHex,1,1,1,2);
    groupCommandLine->setLayout(lay_GC);

    lay_VA->addWidget(groupComm);
    lay_VA->addWidget(groupCommandLine);
    setLayout(lay_VA);
}

void LMC_Form_CommandLine_Uart::printConsole(QString strLog)
{
    pProject->printConsole(strLog.insert(0,QString(tr("CommandLine :: "))));
}

void LMC_Form_CommandLine_Uart::onBtnConnection(){
    btnConnection->setEnabled(false);
    if(static_cast<LMC_Project_Uart*>(pProject)->isUartConnected()){// Connected
        if (static_cast<LMC_Project_Uart*>(pProject)->connectUartPort(LMC_COMM_ASK_FAIL_LINK) == LMC_COMM_ASK_SUCCESS){
        }
        else{
        }

    }
    else{ //Disconnected
        if (static_cast<LMC_Project_Uart*>(pProject)->connectUartPort(LMC_COMM_ASK_SUCCESS)==LMC_COMM_ASK_SUCCESS) {
        }
        else {
        }
    }
    btnConnection->setEnabled(true);
}
void LMC_Form_CommandLine_Uart::onBtnClearComm(){
    printConsole(tr("UART Comm Port Clear Ask :"));
    if(static_cast<LMC_Project_Uart*>(pProject)->clearCOMMBuffers() == LMC_COMM_ASK_SUCCESS){
        printConsole(tr("    SUCCESS : UART Comm Port is Cleared."));

    }
    else    printConsole(tr("    FAIL : UART Comm Port is not Cleared."));
}

void LMC_Form_CommandLine_Uart::onBtnCommandTxt(){
    printConsole(QString(tr("Text Command Asked.")));
    QByteArray byteArrayTemp=editCommandTxt->text().toLocal8Bit();
    if(byteArrayTemp.count()>0) static_cast<LMC_Project_Uart*>(pProject)->writeByteArray(byteArrayTemp);
}

void LMC_Form_CommandLine_Uart::onBtnCommandHex(){
    printConsole(QString(tr("Hex Command Asked.")));
    QString strTemp =  editCommandHex->text();
    QStringList strListTemp;
    QByteArray byteArrayTemp;
    bool bResult;
    strListTemp = strTemp.split(QRegExp("\\s+"));
    foreach(QString temp,strListTemp){
        for(int nIndex =0; nIndex<temp.length();nIndex+=2){
            QString strHex;
            if(nIndex+2>temp.length()) strHex = temp.mid(nIndex);
            else strHex = temp.mid(nIndex,2);
            int nHex = strHex.toUInt(&bResult,16);
            if(bResult && nHex>=0 && nHex<256){
                byteArrayTemp.append((char)nHex);
            }
        }
    }
    if(byteArrayTemp.count()>0) static_cast<LMC_Project_Uart*>(pProject)->writeByteArray(byteArrayTemp);
}
