#ifndef LMC_FORM_PROJECT_AUX_H
#define LMC_FORM_PROJECT_AUX_H

#include <QObject>
#include "Form_Flexible/lmc_form_flexible.h"
class LMC_Project_Base;

enum PROJECT_AUX_TYPE{
    PROJECT_AUX_CONSOLE,
    PROJECT_AUX_COMMANDLINE
};

class LMC_Form_Project_Aux : public LMC_Form_Flexible
{
    Q_OBJECT
public:
    LMC_Form_Project_Aux(LMC_Project_Base* paraProject,enum PROJECT_AUX_TYPE paraProjectAuxType);
    LMC_Project_Base* pProject;
    enum PROJECT_AUX_TYPE pProjectAuxType;
};

#endif // LMC_FORM_PROJECT_AUX_H
