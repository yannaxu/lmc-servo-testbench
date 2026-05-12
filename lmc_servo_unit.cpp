#include "lmc_servo_unit.h"
#include "Project_Base/lmc_project_base.h"
#include "lmc_projecttree_item.h"
#include "lmc_form_function.h"
#include "ServoFunction_Param/lmc_form_function_param.h"
#include "ServoFunction_Profile/lmc_form_function_profile.h"

#include <QMenu>
#include <QAction>

LMC_Servo_Unit::LMC_Servo_Unit(LMC_Project_Base *paraProject)
{
    pProject = paraProject;
    treeItem = new LMC_ProjectTree_Item(ITEM_ServoUnit,(void*)this);
    treeItem->setText(0,"ServoUnit");
    treeItem->setFlags(treeItem->flags()|Qt::ItemIsUserCheckable);
    treeItem->setCheckState(0,Qt::Unchecked);

    LMC_Form_Function_Param *functionParam = new LMC_Form_Function_Param(this);
    listFormFunction.append(functionParam);
    treeItem->addChild(functionParam->treeItem);
    LMC_Form_Function_Profile *functionProfile = new LMC_Form_Function_Profile(this);
    listFormFunction.append(functionProfile);
    treeItem->addChild(functionProfile->treeItem);

    menuTree = new QMenu();
    actOption = new QAction("Option");
    actClose = new QAction("Close");
    connect(actOption,SIGNAL(triggered()),this,SLOT(onActOption()));
    connect(actClose,SIGNAL(triggered()),this,SLOT(onActClose()));
    menuTree->addAction(actOption);
    menuTree->addSeparator();
    menuTree->addAction(actClose);
}

void LMC_Servo_Unit::closeServoUnit()
{
}

void LMC_Servo_Unit::onActOption(){

}
void LMC_Servo_Unit::onActClose(){
    pProject->treeItem->removeChild(treeItem);

}
