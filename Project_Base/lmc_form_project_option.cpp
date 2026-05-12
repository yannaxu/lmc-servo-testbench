#include "lmc_form_project_option.h"
#include "lmc_project_base.h"

LMC_Form_Project_Option::LMC_Form_Project_Option(LMC_Project_Base *paraProject)
{
    pProject = paraProject;
    btnOK = new QPushButton(tr("OK"),this);
    connect(btnOK,SIGNAL(clicked()),this,SLOT(onBtnOK()));


    btnCancel = new QPushButton(tr("Cancel"),this);
    connect(btnCancel,SIGNAL(clicked()),this,SLOT(onBtnCancel()));

    editName = new QLineEdit(paraProject->strProjectName,this);
    check_Use_RxTx_Mask = new QCheckBox(QString(tr("RxTx_Mask")),this);
    check_Use_RxTx_Mask->setChecked(paraProject->bProject_Use_RxTx_Mask);

    QVBoxLayout *lay_VA = new QVBoxLayout;
    QGridLayout *lay_GB = new QGridLayout;
    QHBoxLayout *lay_HC = new QHBoxLayout;

    lay_GB->addWidget(new QLabel("Project Name",this),0,0,1,1);
    lay_GB->addWidget(editName,0,1,1,2);
    lay_GB->addWidget(new QLabel("LIN",this),1,0,1,1);
    lay_GB->addWidget(check_Use_RxTx_Mask,1,1,1,2);

    lay_HC->addStretch(100);
    lay_HC->addWidget(btnOK);
    lay_HC->addWidget(btnCancel);
    lay_VA->addLayout(lay_GB);
    lay_VA->addLayout(lay_HC);
    setLayout(lay_VA);
}

void LMC_Form_Project_Option::onBtnOK(){
    done(1);
}
void LMC_Form_Project_Option::onBtnCancel(){
    done(0);
}
