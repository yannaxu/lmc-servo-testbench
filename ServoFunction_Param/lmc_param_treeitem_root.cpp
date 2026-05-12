#include "lmc_param_treeitem_root.h"
#include "lmc_parameter.h"
#include "lmc_param_treeitem_parameter.h"

LMC_Param_TreeItem_Root::LMC_Param_TreeItem_Root()
{
}


QVariant LMC_Param_TreeItem_Root::data(int column, int /*role*/) const
{
    return LMC_Parameter::getFieldName((enum PARAMETER_FIELD)column);
}

bool LMC_Param_TreeItem_Root::insertChildren(int position, int count, int /*columns*/)
{
    while(count--) childItems.insert(position,new LMC_Param_TreeItem_Parameter(this));
    return true;
}
