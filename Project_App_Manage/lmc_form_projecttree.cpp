#include "lmc_form_projecttree.h"
#include "LMC_Servo_TestBench.h"
#include "Project_App_Manage/lmc_tree_project.h"

#include <QtWidgets>

LMC_Form_ProjectTree::LMC_Form_ProjectTree(LMC_Servo_TestBench *paraServo_TestBench)
{
    pServo_TestBench = paraServo_TestBench;
    QLabel *labelHead = new QLabel("Project Hierarchy");
    QVBoxLayout *lay_VA = new QVBoxLayout;
    lay_VA->addWidget(labelHead);
    lay_VA->addWidget(pServo_TestBench->treeProject);
    setLayout(lay_VA);
}
