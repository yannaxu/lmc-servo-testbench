#include "lmc_form_function.h"
#include "Servo_Unit/lmc_servo_unit.h"
#include "Project_Base/lmc_project_base.h"
#include "Project_App_Manage/lmc_projecttree_item.h"

LMC_Form_Function::LMC_Form_Function(LMC_Servo_Unit *paraServoUnit,enum FUNCTION_TYPE paraFunctionType)
    :LMC_Form_Flexible(paraServoUnit->pProject->pServo_TestBench)
{
    functionType = paraFunctionType;
    pServoUnit = paraServoUnit;
    treeItem = new LMC_ProjectTree_Item(ITEM_Function,this);
    treeItem->setText(0,getFunctionName(functionType));
    paraServoUnit->treeItem->addChild(treeItem);
}

LMC_Form_Function::~LMC_Form_Function()
{
    pServoUnit->treeItem->removeChild(treeItem);
    delete treeItem;
}

QString LMC_Form_Function::getFunctionName(FUNCTION_TYPE paraFunctionType)
{
    switch(paraFunctionType){
    case FUNCTION_ORDERS:
        return QString(tr("Orders"));
        break;
    case FUNCTION_PARAMETER:
        return QString(tr("Parameter"));
        break;
    case FUNCTION_PROFILE:
        return QString(tr("Profile"));
        break;
    case FUNCTION_MONITOR_ONLINE:
        return QString(tr("Monitor_Online"));
        break;
    case FUNCTION_MONITOR_OFFLINE:
        return QString(tr("Monitor_Offline"));
        break;
    case FUNCTION_ERRORS:
        return QString(tr("Errors"));
        break;
    case FUNCTION_DEVCHECK:
        return QString(tr("DevCheck"));
        break;
    default:
        return QString(tr("Unknown"));
        break;
    }
}

void LMC_Form_Function::printConsole(QString strLog)
{
    strLog.insert(0,getFunctionName(functionType).append("::    "));
    pServoUnit->printConsole(strLog);
}

