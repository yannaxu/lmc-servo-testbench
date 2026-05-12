#ifndef LMC_TREEITEM_PARAMETERGROUP_H
#define LMC_TREEITEM_PARAMETERGROUP_H

#include <QtWidgets>

class LMC_TreeItem_ParameterGroup : public QTreeWidgetItem
{
public:
    LMC_TreeItem_ParameterGroup(QString paraGroupName);
    QString getGroupName();
private:
};

#endif // LMC_TREEITEM_PARAMETERGROUP_H
