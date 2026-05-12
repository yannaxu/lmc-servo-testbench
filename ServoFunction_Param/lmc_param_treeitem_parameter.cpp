#include "lmc_param_treeitem_parameter.h"

LMC_Param_TreeItem_Parameter::LMC_Param_TreeItem_Parameter(LMC_Param_TreeItem_Base *parent)
    :LMC_Param_TreeItem_Base(parent)
{
    parameter = new LMC_Parameter();
}

LMC_Param_TreeItem_Parameter::~LMC_Param_TreeItem_Parameter()
{
    delete parameter;
}

QVariant LMC_Param_TreeItem_Parameter::data(int column, int role) const
{
    return parameter->getFieldData((enum PARAMETER_FIELD)column,role);
}

bool LMC_Param_TreeItem_Parameter::setData(int column, const QVariant &value, int role)
{
    return parameter->setFieldData((PARAMETER_FIELD)column,value,role);
}

