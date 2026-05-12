#include "lmc_form_servo_unit_option.h"
#include "lmc_servo_unit.h"
LMC_Form_Servo_Unit_Option::LMC_Form_Servo_Unit_Option(LMC_Servo_Unit *paraServo_Unit)
{
    pServo_Unit = paraServo_Unit;
    editName = new QLineEdit(pServo_Unit->strName,this);

    editServoID = new QLineEdit(QString("%1").arg((int)pServo_Unit->getServoID()),this);
    editServoID->setPlaceholderText(QString("[%1-%2]").arg(SERVO_ID_MIN).arg(SERVO_ID_MAX));

    editType_Major = new QLineEdit(pServo_Unit->strVersion_Major,this);
    editType_Minor = new QLineEdit(pServo_Unit->strVersion_Minir,this);
    btnOK = new QPushButton("OK",this);
    btnCancel = new QPushButton("Cancel",this);
    connect(btnOK,SIGNAL(clicked()),this,SLOT(onBtnOK()));
    connect(btnCancel,SIGNAL(clicked()),this,SLOT(onBtnCancel()));

    QVBoxLayout *lay_VA = new QVBoxLayout;
    QHBoxLayout *lay_HB = new QHBoxLayout;
    QGridLayout *lay_GC = new QGridLayout;

    lay_GC->addWidget(new QLabel("Servo ID",this),0,0,1,1);
    lay_GC->addWidget(new QLabel("Name",this),1,0,1,1);
    lay_GC->addWidget(new QLabel("Major Version",this),2,0,1,1);
    lay_GC->addWidget(new QLabel("Minor Version",this),3,0,1,1);

    lay_GC->addWidget(editServoID,0,1,1,2);
    lay_GC->addWidget(editName,1,1,1,2);
    lay_GC->addWidget(editType_Major,2,1,1,2);
    lay_GC->addWidget(editType_Minor,3,1,1,2);

    lay_HB->addStretch(100);
    lay_HB->addWidget(btnOK);
    lay_HB->addWidget(btnCancel);
    lay_VA->addLayout(lay_GC);
    lay_VA->addLayout(lay_HB);
    setLayout(lay_VA);    
}

void LMC_Form_Servo_Unit_Option::onBtnOK(){
    done(1);
}
void LMC_Form_Servo_Unit_Option::onBtnCancel(){
    done(0);
}
