
#include "lmc_servo_testbench_defines.h"

#include "lmc_form_function_param.h"
#include "Servo_Unit/lmc_servo_unit.h"

#include <QtWidgets>

#include "lmc_treeitem_parameter.h"
#include "lmc_treeitem_parametergroup.h"
#include "lmc_treeparametermanage.h"

#include "lmc_parameter.h"
#include "Project_App_Manage/lmc_projecttree_item.h"

LMC_Form_Function_Param::LMC_Form_Function_Param(LMC_Servo_Unit *paraServoUnit)
    :LMC_Form_Function(paraServoUnit,FUNCTION_PARAMETER)
{
    strFileLoaded_Before = QDir::currentPath();
    treeParameterManage = new LMC_TreeParameterManage(this);
    connect(treeParameterManage,SIGNAL(itemChanged(QTreeWidgetItem*,int)),this,SLOT(onTreeParameterManage_ItemChanged(QTreeWidgetItem*,int)));
    connect(treeParameterManage,SIGNAL(askParameterExchange(LMC_TreeItem_Parameter*,uchar)),this,SLOT(onAskParameterExchange(LMC_TreeItem_Parameter*,uchar)));
    connect(treeParameterManage,SIGNAL(itemDoubleClicked(QTreeWidgetItem*,int)),this,SLOT(onTreeParameterManage_ItemDoubleClicked(QTreeWidgetItem*,int)));

    txtFileName = new QLineEdit();
    txtFileName->setEnabled(false);
    txtFileName->setPlaceholderText(tr("To manage servo parameters, Parameter Base File(*.XPB) must be loaded."));

    btnOpenClose = new QPushButton(tr("&Open"));
    btnOpenClose->setShortcut(QKeySequence("Ctrl+O"));
    connect(btnOpenClose,SIGNAL(clicked()),this,SLOT(onBtnOpenClose()));

    btnSaveData = new QPushButton(tr("&Save"));
    btnSaveData->setShortcut(QKeySequence("Ctrl+S"));
    connect(btnSaveData,SIGNAL(clicked()),this,SLOT(onBtnSaveData()));


    listColumnView = new QListWidget(this);
    connect(listColumnView,SIGNAL(itemChanged(QListWidgetItem*)),this,SLOT(onListColumnViews(QListWidgetItem*)));
    listColumnView->setMaximumWidth(150);
    comboHierarchy = new QComboBox();
    comboHierarchy->addItem(tr("All"),tr("All"));
    comboHierarchy->addItem(LMC_Parameter::getFieldName(PARAM_FIELD_TYPE),(int)PARAM_FIELD_TYPE);
    comboHierarchy->addItem(LMC_Parameter::getFieldName(PARAM_FIELD_VAR_TYPE),(int)PARAM_FIELD_VAR_TYPE);
    comboHierarchy->addItem(LMC_Parameter::getFieldName(PARAM_FIELD_CLASS),(int)PARAM_FIELD_CLASS);
    comboHierarchy->addItem(LMC_Parameter::getFieldName(PARAM_FIELD_LEVEL),(int)PARAM_FIELD_LEVEL);
    connect(comboHierarchy,SIGNAL(currentIndexChanged(int)),this,SLOT(onComboHierarchy(int)));

    txtFilter = new QLineEdit();
    txtFilter->setEnabled(false);
    comboFilter = new QComboBox();
    comboFilter->setEnabled(false);

    comboFilter->addItem(tr("All"),tr("All"));
    listColumnView->clear();
    for(int col = 0;col<LMC_Parameter::getFieldCount();col++){
        comboFilter->addItem(LMC_Parameter::getFieldName((PARAMETER_FIELD)col),col);
        QListWidgetItem *listItem = new QListWidgetItem(LMC_Parameter::getFieldName((PARAMETER_FIELD)col));
        listItem->setData(Qt::UserRole,col);
        listItem->setFlags(listItem->flags()|Qt::ItemIsUserCheckable);
        listItem->setCheckState(Qt::Unchecked);
        if(col == PARAM_FIELD_TYPE){
            listItem->setCheckState(Qt::Checked) ;
            listItem->setFlags(listItem->flags() & (~Qt::ItemIsEnabled));
        }else if(col == PARAM_FIELD_NO){
            listItem->setCheckState(Qt::Checked) ;
            listItem->setFlags(listItem->flags() & (~Qt::ItemIsEnabled));
        }else if(col == PARAM_FIELD_VALUE){
            listItem->setCheckState(Qt::Checked) ;
        }else if(col == PARAM_FIELD_USER_COMMENT){
            listItem->setCheckState(Qt::Checked) ;
        }else if(col == PARAM_FIELD_NAME){
            listItem->setCheckState(Qt::Checked) ;
        }else if(col == PARAM_FIELD_Log){
            listItem->setCheckState(Qt::Checked) ;
        }else if(col == PARAM_FIELD_DESCRIPTION){
            listItem->setCheckState(Qt::Checked) ;
        }
        listColumnView->addItem(listItem);
        treeParameterManage->resizeColumnToContents(col);
        treeParameterManage->setColumnHidden(col,listItem->checkState() == Qt::Unchecked);
    }

    btnClearLog = new QPushButton(tr("Clear Log(F1)"));
    btnClearLog->setShortcut(QKeySequence(tr("F1")));
    connect(btnClearLog,SIGNAL(clicked()),this,SLOT(onBtnClearLog()));

    btnRead = new QPushButton(tr("Read (F2)"));
    btnRead->setShortcut(QKeySequence(tr("Ctrl+F2")));
    connect(btnRead,SIGNAL(clicked()),this,SLOT(onBtnRead()));
    btnCompare = new QPushButton(tr("Compare (F3)"));
    btnCompare->setShortcut(QKeySequence(tr("Ctrl+F3")));
    connect(btnCompare,SIGNAL(clicked()),this,SLOT(onBtnCompare()));
    btnWrite = new QPushButton(tr("Write (F4)"));
    btnWrite->setShortcut(QKeySequence(tr("Ctrl+F4")));
    connect(btnWrite,SIGNAL(clicked()),this,SLOT(onBtnWrite()));

    btnRAM2ROM = new QPushButton(tr("RAM->ROM (F9)"));
    btnRAM2ROM->setShortcut(QKeySequence(tr("F9")));
    connect(btnRAM2ROM,SIGNAL(clicked()),this,SLOT(onBtnRAM2ROM()));

    btnROM2RAM = new QPushButton(tr("ROM->RAM (F10)"));
    btnROM2RAM->setShortcut(QKeySequence(tr("F10")));
    connect(btnROM2RAM,SIGNAL(clicked()),this,SLOT(onBtnROM2RAM()));

    btnDefault = new QPushButton(tr("Default (F11)"));
    btnDefault->setShortcut(QKeySequence(tr("F11")));
    connect(btnDefault,SIGNAL(clicked()),this,SLOT(onBtnDefault()));

    QVBoxLayout *layout_VB = new QVBoxLayout();
        QHBoxLayout *layout_HC = new QHBoxLayout();
            layout_HC->addWidget(btnOpenClose);
            layout_HC->addWidget(txtFileName);
            layout_HC->setSpacing(10);
            layout_HC->addWidget(btnSaveData);

        QHBoxLayout *layout_HD = new QHBoxLayout();
            layout_HD->addWidget(treeParameterManage,4);
            QVBoxLayout *layout_VD = new QVBoxLayout();
                layout_VD->addWidget(listColumnView);
                layout_VD->addWidget(comboHierarchy);
                layout_VD->addWidget(comboFilter);
                layout_VD->addWidget(txtFilter);
                layout_VD->addSpacing(20);
                layout_VD->addWidget(btnClearLog);
                layout_VD->addSpacing(20);
                layout_VD->addWidget(btnRead);
                layout_VD->addWidget(btnCompare);
                layout_VD->addWidget(btnWrite);
                layout_VD->addSpacing(20);
                layout_VD->addWidget(btnRAM2ROM);
                layout_VD->addWidget(btnROM2RAM);
                layout_VD->addWidget(btnDefault);
            layout_HD->addLayout(layout_VD);

        layout_VB->addLayout(layout_HC);
        layout_VB->addLayout(layout_HD);
        this->setLayout(layout_VB);

        comboHierarchy->setCurrentIndex(1);

        setAcceptDrops(true);
}

void LMC_Form_Function_Param::onAskSetFontSize(int nSize)
{
    LMC_Form_Flexible::onAskSetFontSize(nSize);
    for(int nCol = 0;nCol<treeParameterManage->columnCount();nCol++){
        treeParameterManage->resizeColumnToContents(nCol);
    }
}

int LMC_Form_Function_Param::Open_CSV(QString fileName){
    QFile fileOpen(fileName);
    if (!fileOpen.open(QFile::ReadOnly | QFile::Text)) {
        QMessageBox::warning(this, tr("Open Parameter Excel File in Read Mode"), tr("Error : Cannot open file %1:\n%2.").arg(fileName).arg(fileOpen.errorString()));
        return -1;
    }


    QTextStream fileStream(&fileOpen);

    bool bResult = true;
    bool bFileState_OK = false;

    QString line;
    if(!fileStream.atEnd())
    {
        line = fileStream.readLine();
        if(line.split(',').at(1) == "LMC_PARAMETER_FILE_CSV_FORMAT_2023")
        {
            bFileState_OK = true;

            treeParameterManage->clearContent();
            qDeleteAll(listParameter);
            listParameter.clear();

            if(!fileStream.atEnd())
            {
                line = fileStream.readLine();
                if(!fileStream.atEnd())
                {
                    line = fileStream.readLine();
                    if(!fileStream.atEnd())
                    {
                        line = fileStream.readLine();
                        if(!fileStream.atEnd())
                        {
                            line = fileStream.readLine();

                            while(!fileStream.atEnd())
                            {
                                line = fileStream.readLine();
                                LMC_Parameter tempParameter;
                                QStringList strListParameter  = line.split(',');

                                if(strListParameter.count() < LMC_Parameter::getFieldCount())
                                {
                                    bFileState_OK = false;
                                    break;
                                }

                                if(
                                        tempParameter.setFieldData(PARAM_FIELD_TYPE,(QString)(strListParameter.at(PARAM_FIELD_TYPE)),Qt::DisplayRole)
                                        && tempParameter.setFieldData(PARAM_FIELD_NO,((QString)(strListParameter.at(PARAM_FIELD_NO))).toUInt(),Qt::DisplayRole)
                                        && tempParameter.setFieldData(PARAM_FIELD_VAR_TYPE,(QString)(strListParameter.at(PARAM_FIELD_VAR_TYPE)),Qt::DisplayRole)
                                        && tempParameter.setFieldData(PARAM_FIELD_VAR_NO,((QString)(strListParameter.at(PARAM_FIELD_VAR_NO))).toUInt(),Qt::DisplayRole)
                                        && tempParameter.setFieldData(PARAM_FIELD_NAME,(QString)(strListParameter.at(PARAM_FIELD_NAME)),Qt::DisplayRole)
                                        && tempParameter.setFieldData(PARAM_FIELD_DESCRIPTION,(QString)(strListParameter.at(PARAM_FIELD_DESCRIPTION)),Qt::DisplayRole)
                                        && tempParameter.setFieldData(PARAM_FIELD_UNIT,(QString)(strListParameter.at(PARAM_FIELD_UNIT)),Qt::DisplayRole)
                                        && tempParameter.setFieldData(PARAM_FIELD_CLASS,((QString)(strListParameter.at(PARAM_FIELD_CLASS))).toUInt(),Qt::DisplayRole)
                                        && tempParameter.setFieldData(PARAM_FIELD_LEVEL,(QString)(strListParameter.at(PARAM_FIELD_LEVEL)),Qt::DisplayRole)
                                        && tempParameter.setFieldData(PARAM_FIELD_VALUE_MIN,(QString)(strListParameter.at(PARAM_FIELD_VALUE_MIN)),Qt::DisplayRole)
                                        && tempParameter.setFieldData(PARAM_FIELD_VALUE_MAX,(QString)(strListParameter.at(PARAM_FIELD_VALUE_MAX)),Qt::DisplayRole)
                                        && tempParameter.setFieldData(PARAM_FIELD_VALUE_DEFAULT,(QString)(strListParameter.at(PARAM_FIELD_VALUE_DEFAULT)),Qt::DisplayRole)
                                        && tempParameter.setFieldData(PARAM_FIELD_VALUE,(QString)(strListParameter.at(PARAM_FIELD_VALUE)),Qt::DisplayRole)
                                        && tempParameter.setFieldData(PARAM_FIELD_USER_COMMENT,(QString)(strListParameter.at(PARAM_FIELD_USER_COMMENT)),Qt::DisplayRole)
                                        && tempParameter.setFieldData(PARAM_FIELD_Log,(QString)(strListParameter.at(PARAM_FIELD_Log)),Qt::DisplayRole)
                                   )
                                {
                                }
                                else
                                {
                                    bFileState_OK = false;
                                    break;
                                }

                                listParameter.append(new LMC_Parameter(tempParameter));
                            }
                        }
                    }
                }
            }
        }
    }

    fileOpen.close();

    if(bResult == false)
    {
        bFileState_OK = false;
    }
    if(!bFileState_OK)
    {
        QMessageBox::information(NULL,tr("Strange Parameter File"),tr("Any of the content are broken or unsupported!"));
        return 0;
    }
    return 1;

}

void LMC_Form_Function_Param::OpenCSVFile(QString fileName)
{
    if (fileName.isEmpty())   return;

    int nResult = 0;

    nResult = Open_CSV(fileName);

    if(nResult > 0){// Read Success
        redrawParameterTree();
        btnOpenClose->setText(QString(tr("&Unload")));
        btnOpenClose->setShortcut(QKeySequence("Ctrl+U"));

        txtFileName->setText(QString("%1").arg(fileName));
        strFileLoaded_Before = fileName;
    }
}

void LMC_Form_Function_Param::onBtnOpenClose(){
    if( txtFileName->text() == ""){ // Open Operation
        QString fileName = QFileDialog::getOpenFileName(this, tr("Open Parameter Base File"),strFileLoaded_Before, tr("Parameter Files (*.CSV)"));
        OpenCSVFile(fileName);
    }
    else{ // Close Operation
        treeParameterManage->clearContent();
        qDeleteAll(listParameter);
        listParameter.clear();
        txtFileName->clear();
        btnOpenClose->setText(QString(tr("&Open")));
        btnOpenClose->setShortcut(QKeySequence("Ctrl+O"));
    }
}

void LMC_Form_Function_Param::onBtnSaveData()
{
    QString str_Dir_Name_Expected = QString("Parameter_")+QDate::currentDate().toString("yy_MM_dd_") + QTime::currentTime().toString("hh_mm_ss");
    if(!strFileSaved_Before.isEmpty() && QFileInfo(strFileSaved_Before).absoluteDir().exists())
    {
        str_Dir_Name_Expected = QFileInfo(strFileSaved_Before).absolutePath() +QString("\\") + str_Dir_Name_Expected;
    }
    else
    {
        str_Dir_Name_Expected = QDir::currentPath() +QString("\\") + str_Dir_Name_Expected;
    }

    QString fileName = QFileDialog::getSaveFileName(this, tr("Save Paramter Data"),str_Dir_Name_Expected,tr("Excel files (*.CSV)"));

    if (fileName.isEmpty())  return;

    QFile fileSave;
    fileSave.setFileName(fileName);
    if (!fileSave.open(QFile::WriteOnly | QFile::Truncate)) {
        QMessageBox::critical(this, tr("File Open Error"),tr("Cannot Create File!"));
        return;
    }
    strFileSaved_Before = fileName;

    if(QFileInfo(fileSave).suffix().toUpper() == QString("CSV"))
    {
        QTextStream fileStream(&fileSave);

        fileStream<<"File Type" << "," << "LMC_PARAMETER_FILE_CSV_FORMAT_2023" << "\n";
        fileStream<<"Template File"
                 << ","
                 << txtFileName->text()
                 << "\n";

        fileStream<<"Saved Date / Time "
                 << ","
                 << QDate::currentDate().toString("yy_MM_dd_") + QTime::currentTime().toString("hh_mm_ss")
                 << "\n";

        fileStream<<"\n";

        int nField;
        for(nField = 0;nField< LMC_Parameter::getFieldCount();nField++)
        {
            fileStream<<LMC_Parameter::getFieldName((PARAMETER_FIELD)nField)<<",";
        }
        fileStream<<"\n";

        for(int nIndex = 0;nIndex<listParameter.count();nIndex++)
        {
            for(nField = 0;nField< LMC_Parameter::getFieldCount();nField++)
            {
                fileStream<<listParameter.at(nIndex)->getFieldData((PARAMETER_FIELD)nField).toString().replace("\""," ").replace(",","  ")<<",";
                //fileStream<<listParameter.at(nIndex)->getFieldData((PARAMETER_FIELD)nField).toString().replace("\"","\"\"\"").replace(",","\",\"")<<",";
            }
            fileStream<<"\n";
        }
    }

    fileSave.close();
}

void LMC_Form_Function_Param::onBtnClearLog()
{
     for(int nGroup=0;nGroup<treeParameterManage->topLevelItemCount();nGroup++){
         for(int nParamIndex=0;nParamIndex<treeParameterManage->topLevelItem(nGroup)->childCount();nParamIndex++){
             QTreeWidgetItem *treeItemParameter =treeParameterManage->topLevelItem(nGroup)->child(nParamIndex);
             ((LMC_TreeItem_Parameter*)treeItemParameter)->setData(PARAM_FIELD_Log,Qt::EditRole,QString(""));
         }
     }
}
void LMC_Form_Function_Param::onBtnRead(){
    exchangeMultipleParameters(PACKET_ID_PARAM_READ);
}
void LMC_Form_Function_Param::onBtnCompare(){
    exchangeMultipleParameters(PACKET_ID_PARAM_COMPARE);
}
void LMC_Form_Function_Param::onBtnWrite(){
    exchangeMultipleParameters(PACKET_ID_PARAM_WRITE);
}
void LMC_Form_Function_Param::onBtnRAM2ROM(){
    printConsole(tr("All Parameter RAM->ROM Operation Ask."));
    uchar ucServoResponse = PARAM_EXCHANGE_SUCCESS;
    uchar ucBufferExchange[8]; memset(ucBufferExchange,0,8);
    int ret = pServoUnit->parameterOperation(PACKET_ID_PARAM_RAM2ROM,0,0,0,0,&ucServoResponse,ucBufferExchange);
    switch(ret){
    case LMC_COMM_ASK_SUCCESS:
    {
        switch(ucServoResponse){
        case PARAM_EXCHANGE_SUCCESS:
            printConsole(tr("    SUCCESS : All Parameter RAM->ROM Operation is successed."));
            break;
        default:
            printConsole(tr("    FAILED : All Parameter RAM->ROM Operation is failed : Packet Exchange is successed but SERVO Device rejected."));
            break;
        }
        QMessageBox::warning(
            this, tr("Servo Device Configuration changed!"),
            tr("Your Operation changed servo driver configuration.\n"
               "For Safe Operation of servo driver ,please restart your servo driver."),
            QMessageBox::Ok);
        break;
    }
    default:
        printConsole(tr("    FAIL : All Parameter RAM->ROM Operation is failed."));
        break;
    }
}
void LMC_Form_Function_Param::onBtnROM2RAM(){
    printConsole(tr("All Parameter ROM->RAM Operation Ask."));
    uchar ucServoResponse = PARAM_EXCHANGE_SUCCESS;
    uchar ucBufferExchange[8]; memset(ucBufferExchange,0,8);
    int ret = pServoUnit->parameterOperation(PACKET_ID_PARAM_ROM2RAM,0,0,0,0,&ucServoResponse,ucBufferExchange);
    switch(ret){
    case LMC_COMM_ASK_SUCCESS:
    {
        switch(ucServoResponse){
        case PARAM_EXCHANGE_SUCCESS:
            printConsole(tr("    SUCCESS : All Parameter ROM->RAM Operation is successed."));
            break;
        default:
            printConsole(tr("    FAILED : All Parameter ROM->RAM Operation is failed : Packet Exchange is successed but SERVO Device rejected."));
            break;
        }
        break;
    }
    default:
        printConsole(tr("    FAIL : All Parameter ROM->RAM Operation is failed."));
        break;
    }
}
void LMC_Form_Function_Param::onBtnDefault(){
    printConsole(tr("All Parameter Default Operation Ask."));
    uchar ucServoResponse = PARAM_EXCHANGE_SUCCESS;
    uchar ucBufferExchange[8]; memset(ucBufferExchange,0,8);
    int ret = pServoUnit->parameterOperation(PACKET_ID_PARAM_DEFAULT,0,0,0,0,&ucServoResponse,ucBufferExchange);
    switch(ret){
    case LMC_COMM_ASK_SUCCESS:
    {
        switch(ucServoResponse){
        case PARAM_EXCHANGE_SUCCESS:
            printConsole(tr("    SUCCESS : All Parameter Default Operation is successed."));
            break;
        default:
            printConsole(tr("    FAILED : All Parameter Default Operation is failed : Packet Exchange is successed but SERVO Device rejected."));
            break;
        }
        QMessageBox::warning(
            this, tr("Servo Device Configuration changed!"),
            tr("Your Operation changed servo driver configuration.\n"
               "For Safe Operation of servo driver ,please restart your servo driver."),
            QMessageBox::Ok);
        break;
    }
    default:
        printConsole(tr("    FAIL : All Parameter Default Operation is failed."));
        break;
    }
}

void LMC_Form_Function_Param::onComboHierarchy(int /*nIndex*/){
    redrawParameterTree();
}

void LMC_Form_Function_Param::onListColumnViews(QListWidgetItem *item)
{
    if(item != NULL){
        treeParameterManage->setColumnHidden(item->data(Qt::UserRole).toInt(),item->checkState() == Qt::Unchecked);
    }
}

void LMC_Form_Function_Param::onTreeParameterManage_ItemChanged(QTreeWidgetItem *treeItem,int nColumn)
{
    if(nColumn == 0){//Checking changed
        int nChecked = 0;
        QTreeWidgetItem *treeItemGroup;
        if(treeItem->parent()!=NULL){
            treeItemGroup = treeItem->parent();
        }
        else{
            treeItemGroup = treeItem;
        }
        for(int nChild = 0 ; nChild <treeItemGroup->childCount();nChild++){
            if(treeItemGroup->child(nChild)->checkState(0)==Qt::Checked) nChecked++;
        }
        treeItemGroup->setText(1,QString("%1/%2").arg(nChecked).arg(treeItemGroup->childCount()));
    }
}
void LMC_Form_Function_Param::onTreeParameterManage_ItemDoubleClicked(QTreeWidgetItem *item, int column)
{
    if(column == PARAM_FIELD_VALUE ||column == PARAM_FIELD_USER_COMMENT ||  column == PARAM_FIELD_Log){
        if(item->flags() != (item->flags()|Qt::ItemIsEditable)) item->setFlags(item->flags()|Qt::ItemIsEditable);
        treeParameterManage->editItem(item,column);
    }
    else{
        if(item->flags() == (item->flags()|Qt::ItemIsEditable)) item->setFlags(item->flags() & (~(Qt::ItemIsEditable)));
    }
}

int LMC_Form_Function_Param::onAskParameterExchange(LMC_TreeItem_Parameter *treeItem,uchar exchange)
{
    printConsole("Parameter Exchange Requested.");
    int ret=LMC_COMM_ASK_FAIL_INVALID;
    bool bResult = false;

    uchar ucParaType = treeItem->parameter->ucType;
    unsigned short usParaNo = treeItem->parameter->usNo;
    uchar ucParaVarType = treeItem->parameter->ucVarType;
    unsigned short usParaVarNo = treeItem->parameter->usVarNo;

    QString strValue = treeItem->data(PARAM_FIELD_VALUE).toString();
    uchar ucServoResponse=PARAM_EXCHANGE_SUCCESS;

    unsigned char ucBufferExchange[8];   memset(ucBufferExchange,0,8);
    bResult = false;
    if(ucParaVarType == VAR_TYPE_SChar){
        int nValue =  strValue.toInt(&bResult);
        if(!bResult || ( nValue <-128 || nValue > 127)){
            bResult = false;
        }
        else{
            signed char cTemp  = nValue;
            memcpy(ucBufferExchange,&cTemp,1);
        }
    }
    else if(ucParaVarType == VAR_TYPE_UChar){
        int nValue =  strValue.toInt(&bResult);
        if(!bResult || ( nValue < 0 || nValue > 256)){
            bResult = false;
        }
        else{
            unsigned char ucTemp  = nValue;
            memcpy(ucBufferExchange,&ucTemp,1);
        }
    }
    else if(ucParaVarType == VAR_TYPE_SHORT){
        signed short sTemp =  strValue.toShort(&bResult);
        if(!bResult){
            bResult = false;
        }
        else{
            memcpy(ucBufferExchange,&sTemp,sizeof(short));
        }
    }
    else if(ucParaVarType == VAR_TYPE_USHORT){
        unsigned short usTemp =  strValue.toUShort(&bResult);
        if(!bResult){
            bResult = false;
        }
        else{
            memcpy(ucBufferExchange,&usTemp,sizeof(unsigned short));
        }
    }
    else if(ucParaVarType == VAR_TYPE_LONG){
        long lValue =  strValue.toLong(&bResult);
        if(!bResult ){
            bResult = false;
        }
        else{
            memcpy(ucBufferExchange,&lValue,sizeof(long));
        }
    }
    else if(ucParaVarType == VAR_TYPE_ULONG){
        unsigned long ulValue =  strValue.toULong(&bResult);
        if(!bResult){
            bResult = false;
        }
        else{
            memcpy(ucBufferExchange,&ulValue,sizeof(unsigned long));
        }
    }
    else if(ucParaVarType == VAR_TYPE_FLOAT){
        float fValue =  strValue.toFloat(&bResult);
        if(!bResult ){
            bResult = false;
        }
        else{
            memcpy(ucBufferExchange,&fValue,sizeof(float));
        }
    }
    else if(ucParaVarType == VAR_TYPE_DOUBLE){
        double dValue =  strValue.toDouble(&bResult);
        if(!bResult ){
            bResult = false;
        }
        else{
            memcpy(ucBufferExchange,&dValue,sizeof(double));
        }
    }
    unsigned char ucBufferOriginal[8]; memcpy(ucBufferOriginal,ucBufferExchange,8);
    if(!bResult && (exchange == PACKET_ID_PARAM_WRITE)){
        printConsole("FAIL : Para Exchange is failed : Invalid Value.");
        treeItem->setData(PARAM_FIELD_Log,Qt::DisplayRole,QString("Invalid Value"));
        return LMC_COMM_ASK_FAIL_INVALID;
    }
    if(exchange == PACKET_ID_PARAM_READ){
        ret = pServoUnit->parameterOperation(exchange,ucParaType,usParaNo,ucParaVarType,usParaVarNo,&ucServoResponse,ucBufferExchange);
    }
    else if(exchange == PACKET_ID_PARAM_COMPARE){
        ret = pServoUnit->parameterOperation(PACKET_ID_PARAM_READ,ucParaType,usParaNo,ucParaVarType,usParaVarNo,&ucServoResponse,ucBufferExchange);
    }
    else if(exchange == PACKET_ID_PARAM_WRITE){
        ret = pServoUnit->parameterOperation(exchange,ucParaType,usParaNo,ucParaVarType,usParaVarNo,&ucServoResponse,ucBufferExchange);
    }
    switch(ret){
    case LMC_COMM_ASK_SUCCESS:
    {
       QString strResult;
       if(ucParaVarType == VAR_TYPE_SChar){
           char cValue;
           memcpy(&cValue,ucBufferExchange,sizeof(signed char));
           strResult = QString("%1").arg((int)cValue);
       }
       else if(ucParaVarType == VAR_TYPE_UChar){
           unsigned char ucValue;
           memcpy(&ucValue,ucBufferExchange,sizeof(unsigned char));
           strResult = QString("%1").arg((int)ucValue);
       }
       else if(ucParaVarType == VAR_TYPE_SHORT){
           short sValue;
           memcpy(&sValue,ucBufferExchange,sizeof(signed short));
           strResult = QString("%1").arg((int)sValue);
       }
       else if(ucParaVarType == VAR_TYPE_USHORT){
           unsigned short usValue;
           memcpy(&usValue,ucBufferExchange,sizeof(unsigned short));
           strResult = QString("%1").arg((int)usValue);
       }
       else if(ucParaVarType == VAR_TYPE_LONG){
           long lValue;
           memcpy(&lValue,ucBufferExchange,sizeof(signed long));
           strResult = QString("%1").arg((int)lValue);
       }
       else if(ucParaVarType == VAR_TYPE_ULONG){
           unsigned long ulValue;
           memcpy(&ulValue,ucBufferExchange,sizeof(unsigned long));
           strResult = QString("%1").arg((unsigned int)ulValue);
       }
       else if(ucParaVarType == VAR_TYPE_FLOAT){
           float fValue;
           memcpy(&fValue,ucBufferExchange,sizeof(float));
           strResult = QString("%1").arg(fValue);
       }
       else if(ucParaVarType == VAR_TYPE_DOUBLE){
           double dValue;
           memcpy(&dValue,ucBufferExchange,sizeof(double));
           strResult = QString("%1").arg(dValue);
       }

        switch (ucServoResponse) {
        case PARAM_EXCHANGE_SUCCESS:
            if(exchange == PACKET_ID_PARAM_READ){
                treeItem->setData(PARAM_FIELD_Log,Qt::DisplayRole,QString("READ_OK : %1").arg(strResult));;
                treeItem->setData(PARAM_FIELD_VALUE,Qt::DisplayRole,strResult);
            }
            else if(exchange == PACKET_ID_PARAM_COMPARE){
                if(memcmp(ucBufferOriginal,ucBufferExchange,8) == 0)
                    treeItem->setData(PARAM_FIELD_Log,Qt::DisplayRole,QString(tr("Equal")));
                else
                    treeItem->setData(PARAM_FIELD_Log,Qt::DisplayRole,QString(tr("Different (%1)")).arg(strResult));
            }
            else if(exchange == PACKET_ID_PARAM_WRITE){
                treeItem->setData(PARAM_FIELD_Log,Qt::DisplayRole,QString("WRITE_OK : %1").arg(strResult));
            }
            break;
        case PARAM_EXCHANGE_FAIL_NO:
            unsigned short usValue;
            memcpy(&usValue,ucBufferExchange,sizeof(unsigned short));
            treeItem->setData(PARAM_FIELD_Log,Qt::DisplayRole,QString(tr("FAIL_NO: Invalid Parameter No! No%2 is not undefined and/or in [0~%1].")).arg(usValue));
            break;
        case PARAM_EXCHANGE_FAIL_MAX:
            treeItem->setData(PARAM_FIELD_Log,Qt::DisplayRole,QString(tr("FAIL_MAX: VALUE_MAX= %1")).arg(strResult));
            break;
        case PARAM_EXCHANGE_FAIL_MIN:
            treeItem->setData(PARAM_FIELD_Log,Qt::DisplayRole,QString(tr("FAIL_MAX: VALUE_MIN= %1")).arg(strResult));
            break;
        case PARAM_EXCHANGE_FAIL_VARTYPE:
            treeItem->setData(PARAM_FIELD_Log,Qt::DisplayRole,QString(tr("FAIL_VarType: Variable Type must be %1")).arg(LMC_VarType2String(ucBufferExchange[0])));
            break;
        case PARAM_EXCHANGE_FAIL_LEVEL:
            treeItem->setData(PARAM_FIELD_Log,Qt::DisplayRole,QString(tr("FAIL_LEVEL: Necessary PARA_LEVEL= %1")).arg((int)(ucBufferExchange[0])));
            break;
        default:
            treeItem->setData(PARAM_FIELD_Log,Qt::DisplayRole,QString(tr("PARAM_EXCHANGE_FAIL_UNKNOWN : Error Code = %1")).arg((int)ucServoResponse));
            break;
        }
        break;
    }
    case LMC_COMM_ASK_FAIL_LINK_TRANSMIT:
        treeItem->setData(PARAM_FIELD_Log,Qt::DisplayRole,QString(tr("FAIL_LINK_TRANSMIT")));
        break;
    case LMC_COMM_ASK_FAIL_LINK_RECEIVE:
       treeItem->setData(PARAM_FIELD_Log,Qt::DisplayRole,QString(tr("FAIL_LINK_RECEIVE")));
        break;
    case LMC_COMM_ASK_FAIL_LINK:
       treeItem->setData(PARAM_FIELD_Log,Qt::DisplayRole,QString(tr("FAIL_LINK")));
        break;
    case LMC_COMM_ASK_FAIL_FRAME:
       treeItem->setData(PARAM_FIELD_Log,Qt::DisplayRole,QString(tr("FAIL_FRAME")));
        break;
    case LMC_COMM_ASK_FAIL_INVALID:
       treeItem->setData(PARAM_FIELD_Log,Qt::DisplayRole,QString(tr("FAIL_INVALID")));
        break;
    case LMC_COMM_ASK_FAIL_UNKNOWN:
       treeItem->setData(PARAM_FIELD_Log,Qt::DisplayRole,QString(tr("FAIL_UNKNOWN")));
        break;
    default:
       treeItem->setData(PARAM_FIELD_Log,Qt::DisplayRole,QString(tr("FAIL_UNKNOWN")));
        break;
    }
    if(ret == LMC_COMM_ASK_SUCCESS){
        printConsole("  SUCCESS : Parameter Exchange is successed.");
    }
    else{
        printConsole("  FAIL : Parameter Exchange is failed.");
    }
    return ret;
}
void LMC_Form_Function_Param::exchangeMultipleParameters(uchar exchange)
{
    printConsole(tr("Multiple Parameter Operation Ask."));
    onBtnClearLog();
    int nSeccessed = 0;
    for(int nGroup=0;nGroup<treeParameterManage->topLevelItemCount();nGroup++){
        for(int nParamIndex=0;nParamIndex<treeParameterManage->topLevelItem(nGroup)->childCount();nParamIndex++){
            QTreeWidgetItem *treeItemParameter =treeParameterManage->topLevelItem(nGroup)->child(nParamIndex);
            if(treeItemParameter->checkState(0)==Qt::Checked){
                int nOneResult = onAskParameterExchange((LMC_TreeItem_Parameter*)treeItemParameter,exchange);
                treeParameterManage->setCurrentItem(treeItemParameter);
                if (nOneResult != LMC_COMM_ASK_SUCCESS){
                    printConsole(QString(tr("Multiple Parameter Operation is Stoped\n\tSuccessed:%1")).arg(nSeccessed));
                    return;
                }
                nSeccessed++;
            }
        }
    }
    printConsole(QString(tr("    Multiple Parameter Operation is terminated.   Successed:%1")).arg(nSeccessed));
}

void LMC_Form_Function_Param::redrawParameterTree()
{
    treeParameterManage->clearContent();
    if(comboHierarchy->currentData().toString() == tr("All"))
    {
        LMC_TreeItem_ParameterGroup *treeItemGroup = new LMC_TreeItem_ParameterGroup(comboHierarchy->currentText());
        treeParameterManage->addTopLevelItem(treeItemGroup);
        for(int row = 0;row< listParameter.count();row++){
            LMC_TreeItem_Parameter *treeItemParameter = new LMC_TreeItem_Parameter(listParameter[row]);
            treeItemGroup->addChild(treeItemParameter);
        }
        treeItemGroup->setText(1,QString("Total: %1").arg(treeItemGroup->childCount()));
    }
    else
    {
        PARAMETER_FIELD fieldHierarchy = LMC_Parameter::getFieldID_ByName(comboHierarchy->currentText());
        for(int row = 0;row<listParameter.count();row++){
            bool bGroupExist = false;
            LMC_TreeItem_ParameterGroup *treeItemGroup;
            for(int group=0;group<treeParameterManage->topLevelItemCount();group++){
                treeItemGroup = (LMC_TreeItem_ParameterGroup*)(treeParameterManage->topLevelItem(group));
                if(treeItemGroup->getGroupName() == (listParameter.at(row))->getFieldData(fieldHierarchy).toString()){
                    bGroupExist = true;
                    break;
                }
            }
            if(bGroupExist == false){
                treeItemGroup = new LMC_TreeItem_ParameterGroup((listParameter.at(row))->getFieldData(fieldHierarchy).toString());
                treeParameterManage->addTopLevelItem(treeItemGroup);
            }
            LMC_TreeItem_Parameter *treeItemParameter = new LMC_TreeItem_Parameter(listParameter[row]);
            treeItemGroup->addChild(treeItemParameter);
            treeItemGroup->setText(1,QString("ToTal: %1").arg(treeItemGroup->childCount()));
        }
    }
    treeParameterManage->expandAll();
    for(int nCol=0;nCol<treeParameterManage->columnCount();nCol++){
        treeParameterManage->resizeColumnToContents(nCol);
    }
    treeParameterManage->setColumnWidth(0,treeParameterManage->columnWidth(0)*1.5);
    if(treeParameterManage->columnWidth(PARAM_FIELD_VALUE) < 60) treeParameterManage->setColumnWidth(PARAM_FIELD_VALUE,60);

}

void LMC_Form_Function_Param::dragEnterEvent(QDragEnterEvent *event)
{
    //if( txtFileName->text() == ""){ // Openable State
        if (event->mimeData()->hasUrls())
        {
            if(event->mimeData()->urls().first().fileName().endsWith(QString("CSV"),Qt::CaseInsensitive))
            {
                event->acceptProposedAction();
            }
        }
    //}
}

void LMC_Form_Function_Param::dropEvent(QDropEvent *event)
{
    if( txtFileName->text() != "") onBtnOpenClose();

    if (event->mimeData()->hasUrls())
    {
        QString fileName = event->mimeData()->urls().first().toLocalFile();
        if(fileName.endsWith(QString("CSV"),Qt::CaseInsensitive))
        {
            //event->acceptProposedAction();
            OpenCSVFile(fileName);
        }
    }
}
