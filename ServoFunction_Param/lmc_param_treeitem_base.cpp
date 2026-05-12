#include "lmc_param_treeitem_base.h"
#include <QStringList>
#include "lmc_parameter.h"

LMC_Param_TreeItem_Base::LMC_Param_TreeItem_Base(LMC_Param_TreeItem_Base *parent)
{
    parentItem = parent;
}
LMC_Param_TreeItem_Base::~LMC_Param_TreeItem_Base()
{
    qDeleteAll(childItems);
}
LMC_Param_TreeItem_Base *LMC_Param_TreeItem_Base::child(int number)
{
    return childItems.value(number);
}
int LMC_Param_TreeItem_Base::childCount() const
{
    return childItems.count();
}
int LMC_Param_TreeItem_Base::childNumber() const
{
    if (parentItem)
        return parentItem->childItems.indexOf(const_cast<LMC_Param_TreeItem_Base*>(this));
    return 0;
}
int LMC_Param_TreeItem_Base::columnCount() const
{
    return LMC_Parameter::getFieldCount();
}

QVariant LMC_Param_TreeItem_Base::data(int column, int /*role*/) const
{
    return column;
}

bool LMC_Param_TreeItem_Base::insertChildren(int, int, int)
{
    return true;
}
LMC_Param_TreeItem_Base *LMC_Param_TreeItem_Base::parent()
{
    return parentItem;
}
bool LMC_Param_TreeItem_Base::removeChildren(int position, int count)
{
    if (position < 0 || position + count > childItems.size())
        return false;

    for (int row = 0; row < count; ++row)
        delete childItems.takeAt(position);

    return true;
}
bool LMC_Param_TreeItem_Base::setData(int /*column*/, const QVariant &/*value*/, int /*role*/)
{
    return true;
}
