#ifndef LMC_PARAM_TREEITEM_ROOT_H
#define LMC_PARAM_TREEITEM_ROOT_H

#include "lmc_param_treeitem_base.h"

class LMC_Param_TreeItem_Root : public LMC_Param_TreeItem_Base
{
public:
    LMC_Param_TreeItem_Root();
    QVariant data(int column,int role = Qt::DisplayRole) const;
    bool insertChildren(int position, int count, int /*columns*/);
};

#endif // LMC_PARAM_TREEITEM_ROOT_H
