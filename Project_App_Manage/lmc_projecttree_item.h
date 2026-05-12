#ifndef LMC_PROJECTTREE_ITEM_H
#define LMC_PROJECTTREE_ITEM_H

#include <QTreeWidgetItem>

enum ITEM_TYPE{
    ITEM_Project,
    ITEM_Project_Aux,
    ITEM_ServoUnit,
    ITEM_Function,
    ITEM_ToolGroup,
    ITEM_Tool
};

class LMC_ProjectTree_Item : public QTreeWidgetItem
{
public:
    LMC_ProjectTree_Item(enum ITEM_TYPE paraItemType,void *paraInstance);
public:
    enum ITEM_TYPE itemType;
    void* pInstance;
};

#endif // LMC_PROJECTTREE_ITEM_H
