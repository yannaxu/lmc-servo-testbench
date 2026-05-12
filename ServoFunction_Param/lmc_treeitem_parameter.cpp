#include "lmc_treeitem_parameter.h"
#include "lmc_servo_testbench_defines.h"
LMC_TreeItem_Parameter::LMC_TreeItem_Parameter(LMC_Parameter* param):
    QTreeWidgetItem()
{
    parameter = param;
    for(int nCol = 0;nCol<LMC_Parameter::getFieldCount();nCol++){
        setText(nCol,parameter->getFieldData((PARAMETER_FIELD)nCol).toString());
    }
    setCheckState(0, Qt::Unchecked);
}

void LMC_TreeItem_Parameter::setData(int column, int role, const QVariant &value)
{
    if(role == Qt::DisplayRole || role == Qt::EditRole)
        parameter->setFieldData((PARAMETER_FIELD)column,value,role);

    QTreeWidgetItem::setData(column,role,value);
}

QVariant LMC_TreeItem_Parameter::data(int column, int role) const
{
    if(role == Qt::DisplayRole || role == Qt::EditRole)
        return parameter->getFieldData((PARAMETER_FIELD)column,role);
    else
        return QTreeWidgetItem::data(column,role);
}
