#include "lmc_project_base.h"

#include "Servo_Unit/lmc_servo_unit.h"
#include "Form_Console/lmc_console.h"

#include "lmc_form_project_aux.h"
#include "lmc_form_project_option.h"
#include "LMC_Servo_TestBench.h"

#include "lmc_servo_testbench_defines.h"
#include "Project_App_Manage/lmc_projecttree_item.h"
#include "Project_App_Manage/lmc_form_projecttree.h"
#include "Project_App_Manage/lmc_tree_project.h"

#include <QMenu>
#include <QAction>
#include <QVBoxLayout>
LMC_Project_Base::LMC_Project_Base(LMC_Servo_TestBench *paraServo_TestBench)
{
    pServo_TestBench = paraServo_TestBench;

    treeItem = new LMC_ProjectTree_Item(ITEM_Project,(void*)this);
    treeItem->setFlags(treeItem->flags()|Qt::ItemIsUserCheckable);
    treeItem->setCheckState(0,Qt::Unchecked);

    pServo_TestBench->treeProject->addTopLevelItem(treeItem);

    formConsole = new LMC_Form_Project_Aux(this,PROJECT_AUX_CONSOLE);
    pConsole = new LMC_Console(formConsole);
    QVBoxLayout *lay_Console = new QVBoxLayout;
    lay_Console->addWidget(pConsole);
    formConsole->setLayout(lay_Console);
    formConsole->setFormLocation(STATE_DOCK);

    menuTree = new QMenu();
    actAddServoUnit = new QAction("Add Servo Unit");
    actCommunication = new QAction("Communication Setting");
    actOption = new QAction("Properties");
    actClose = new QAction("Close");

    connect(actAddServoUnit,SIGNAL(triggered()),this,SLOT(onActAddServoUnit()));
    connect(actCommunication,SIGNAL(triggered()),this,SLOT(onActCommunication()));
    connect(actOption,SIGNAL(triggered()),this,SLOT(onActOption()));
    connect(actClose,SIGNAL(triggered()),this,SLOT(onActClose()));

    menuTree->addAction(actAddServoUnit);
    menuTree->addAction(actCommunication);
    menuTree->addAction(actOption);
    menuTree->addSeparator();
    menuTree->addAction(actClose);

    setName("Project");
    bProject_Use_RxTx_Mask = false;

    treeItem->treeWidget()->expandItem(treeItem);
}

LMC_Project_Base::~LMC_Project_Base()
{
    pServo_TestBench->treeProject->takeTopLevelItem(pServo_TestBench->treeProject->indexOfTopLevelItem(treeItem));

    while(!listServoUnit.isEmpty()){
         delete listServoUnit.takeFirst();
    }

    delete treeItem;

    delete formConsole;
    delete menuTree;

    delete actAddServoUnit;
    delete actCommunication;
    delete actOption;
    delete actClose;
}

void LMC_Project_Base::setName(QString paraName)
{
    strProjectName = paraName;
    treeItem->setText(0,strProjectName);
    ((LMC_Form_Flexible*)formConsole)->setWindowTitle(QString("Console : %1").arg(strProjectName));
}

void LMC_Project_Base::printConsole(QString strLog)
{
    pConsole->putData(strLog);
}


uchar LMC_Project_Base::task_RollBack(LMC_Servo_Unit */*paraServoUnit*/, uchar /*paraPktID*/, QByteArray &/*paraRetData*/,int /*nTaskTimeout*/ )
{
    return LMC_COMM_ASK_FAIL_INVALID;
}

uchar LMC_Project_Base::task_SendOnly(LMC_Servo_Unit */*paraServoUnit*/, uchar /*paraPktID*/, QByteArray &/*paraRetData*/, int /*nTaskTimeout*/)
{
    return LMC_COMM_ASK_FAIL_INVALID;
}

bool LMC_Project_Base::isAvailable_ServoID(const LMC_Servo_Unit *servoUnit, uchar ucServoID)
{
    if(ucServoID < SERVO_ID_MIN || ucServoID > SERVO_ID_MAX) return false;
    if(getServoUnit(ucServoID) == NULL) return true;
    else if(getServoUnit(ucServoID) == servoUnit) return true;
    else return false;
}

uchar LMC_Project_Base::getAvailable_ServoID()
{
    for(uchar ucServoID = SERVO_ID_MIN;ucServoID<=SERVO_ID_MAX;ucServoID++){
        if(getServoUnit(ucServoID) == NULL) return ucServoID;
    }
    return SERVO_ID_INVALID;
}
LMC_Servo_Unit *LMC_Project_Base::getServoUnit(uchar paraServoID)
{
    foreach (LMC_Servo_Unit* servoUnit, listServoUnit) {
        if(servoUnit->getServoID() == paraServoID){
            return servoUnit;
        }
    }
    return NULL;
}

void LMC_Project_Base::appendServoUnit()
{
    LMC_Servo_Unit *pServo_Unit = new LMC_Servo_Unit(this,getAvailable_ServoID());
    connect(pServo_Unit,SIGNAL(msgClose_Ask()),this,SLOT(onMsg_Close_ServoUnit()),Qt::QueuedConnection);
    treeItem->addChild(pServo_Unit->treeItem);
    listServoUnit.append(pServo_Unit);

}

void LMC_Project_Base::onActOption()
{
    LMC_Form_Project_Option *formProjectOption = new LMC_Form_Project_Option(this);
    if(formProjectOption->exec() == 1){
        setName(formProjectOption->editName->text());
        bProject_Use_RxTx_Mask = formProjectOption->check_Use_RxTx_Mask->isChecked();
    }
    else
    {
    }
    delete formProjectOption;
}

void LMC_Project_Base::onActAddServoUnit()
{
    appendServoUnit();
}

void LMC_Project_Base::onActCommunication()
{

}

void LMC_Project_Base::onActClose()
{
    emit msgClose_Ask();
}

void LMC_Project_Base::onMsg_Close_ServoUnit()
{
    LMC_Servo_Unit *pServoUnit = static_cast<LMC_Servo_Unit*>(sender());
    listServoUnit.removeOne(pServoUnit);
    delete pServoUnit;
}
