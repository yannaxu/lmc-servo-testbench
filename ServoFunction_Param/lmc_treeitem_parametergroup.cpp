#include "lmc_treeitem_parametergroup.h"

LMC_TreeItem_ParameterGroup::LMC_TreeItem_ParameterGroup(QString paraGroupName)
{
    setText(0,paraGroupName);
    setFlags(flags()|Qt::ItemIsAutoTristate);
    setCheckState(0, Qt::Unchecked);
}

QString LMC_TreeItem_ParameterGroup::getGroupName()
{
    return data(0,Qt::DisplayRole).toString();
}
