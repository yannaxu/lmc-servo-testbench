#ifndef LMC_PARAM_TREEITEM_PARAMETER_H
#define LMC_PARAM_TREEITEM_PARAMETER_H

#include <QWidget>

#include "lmc_param_treeitem_base.h"
#include "lmc_parameter.h"

class LMC_Param_TreeItem_Parameter : public LMC_Param_TreeItem_Base
{
public:
    LMC_Param_TreeItem_Parameter(LMC_Param_TreeItem_Base *parent = 0);
    ~LMC_Param_TreeItem_Parameter();
    QVariant data(int column,int role = Qt::DisplayRole) const;
    bool setData(int column, const QVariant &value, int role);
    LMC_Parameter *parameter;
};

#endif // LMC_PARAM_TREEITEM_PARAMETER_H
