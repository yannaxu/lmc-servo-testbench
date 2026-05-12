#include "lmc_tree_project.h"
#include "Project_App_Manage/lmc_projecttree_item.h"

#include "Project_Base/lmc_project_base.h"
#include "Servo_Unit/lmc_servo_unit.h"
#include "LMC_Servo_TestBench.h"

#include "Form_Flexible/lmc_form_flexible.h"
#include "lmc_form_project_aux.h"
#include "lmc_form_function.h"

#include <QtWidgets>
LMC_Tree_Project::LMC_Tree_Project(LMC_Servo_TestBench *paraServo_TestBench)
{
    pServo_TestBench = paraServo_TestBench;
    connect(this,SIGNAL(itemDoubleClicked(QTreeWidgetItem*,int)),this,SLOT(onItemDoubleClicked(QTreeWidgetItem*,int)));
    setColumnCount(3);
    setColumnWidth(0,150);
    setColumnWidth(1,70);
    setColumnWidth(2,70);
    setHeaderLabels(QStringList()<<"ID"<<"STATE"<<"Comment");
}

void LMC_Tree_Project::contextMenuEvent(QContextMenuEvent *event)
{
    QTreeWidgetItem *itemCurrent = itemAt(event->pos());
    if(itemCurrent == NULL) {
        pServo_TestBench->menuProject->exec(event->globalPos());
        return;
    }
    LMC_ProjectTree_Item *itemTree = static_cast<LMC_ProjectTree_Item *>(itemCurrent);
    if(itemTree->itemType == ITEM_Project){
        static_cast<LMC_Project_Base*>(itemTree->pInstance)->menuTree->exec(event->globalPos());
    }
    else if(itemTree->itemType == ITEM_ServoUnit){
        static_cast<LMC_Servo_Unit*>(itemTree->pInstance)->menuTree->exec(event->globalPos());
    }
    else if(itemTree->itemType == ITEM_Project_Aux){
        static_cast<LMC_Form_Project_Aux*>(itemTree->pInstance)->menuFormFlexible->exec(event->globalPos());
    }
    else if(itemTree->itemType == ITEM_Function){
        static_cast<LMC_Form_Function*>(itemTree->pInstance)->menuFormFlexible->exec(event->globalPos());
    }
    event->ignore();
}

void LMC_Tree_Project::onItemDoubleClicked(QTreeWidgetItem *item, int column)
{
    LMC_ProjectTree_Item *itemTree = static_cast<LMC_ProjectTree_Item *>(item);
    if(column == 0){
        if(itemTree->itemType == ITEM_Project){

        }
        else if(itemTree->itemType == ITEM_ServoUnit){

        }
        else if(itemTree->itemType == ITEM_Project_Aux){
            (static_cast<LMC_Form_Project_Aux *>(itemTree->pInstance))->showThisWindow();
        }
        else if(itemTree->itemType == ITEM_Function){
            (static_cast<LMC_Form_Function *>(itemTree->pInstance))->showThisWindow();
        }
    }
}

