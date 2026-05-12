#ifndef LMC_TREEITEM_PARAMETER_H
#define LMC_TREEITEM_PARAMETER_H

#include <QtWidgets>
#include "lmc_parameter.h"

class LMC_TreeItem_Parameter : public QTreeWidgetItem
{
public:
    LMC_TreeItem_Parameter(LMC_Parameter* param);
    void setData(int column, int role, const QVariant &value);
    QVariant data(int column, int role = Qt::DisplayRole) const;
    LMC_Parameter* parameter;

private:
};
#endif // LMC_TREEITEM_PARAMETER_H
