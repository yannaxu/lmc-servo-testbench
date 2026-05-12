#include "lmc_form_project_aux.h"
#include "Project_Base/lmc_project_base.h"
#include "Project_App_Manage/lmc_projecttree_item.h"

LMC_Form_Project_Aux::LMC_Form_Project_Aux(LMC_Project_Base* paraProject,enum PROJECT_AUX_TYPE paraProjectAuxType)
    :LMC_Form_Flexible(paraProject->pServo_TestBench)
{
    pProject = paraProject;
    pProjectAuxType = paraProjectAuxType;
    treeItem = new LMC_ProjectTree_Item(ITEM_Project_Aux,this);
    if(pProjectAuxType == PROJECT_AUX_CONSOLE){
        treeItem->setText(0,"Console");
    }
    else if(pProjectAuxType == PROJECT_AUX_COMMANDLINE){
        treeItem->setText(0,"Command Line");
    }
    else{
        treeItem->setText(0,"Unknwon");
    }
    pProject->treeItem->addChild(treeItem);
}
