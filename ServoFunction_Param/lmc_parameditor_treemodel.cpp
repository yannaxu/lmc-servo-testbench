#include "lmc_parameditor_treemodel.h"

#include <QtWidgets>
#include "lmc_parameter.h"
#include "lmc_param_treeitem_base.h"
#include "lmc_parameditor_treemodel.h"
#include "lmc_param_treeitem_root.h"
#include "lmc_param_treeitem_parameter.h"

#include "lmc_comboboxdelegate.h"
#include <QItemSelectionModel>
LMC_ParamEditor_TreeModel::LMC_ParamEditor_TreeModel(QTreeView *treeView)
    : QAbstractItemModel(treeView),treeView(treeView)
{
    rootItem = new LMC_Param_TreeItem_Root();
    treeView->setModel(this);
    comboDelegate= new LMC_ComboBoxDelegate();
    treeView->setItemDelegateForColumn(PARAM_FIELD_TYPE,comboDelegate);
    treeView->setItemDelegateForColumn(PARAM_FIELD_VAR_TYPE,comboDelegate);
}
LMC_ParamEditor_TreeModel::~LMC_ParamEditor_TreeModel()
{
    delete rootItem;
    delete comboDelegate;
}
int LMC_ParamEditor_TreeModel::columnCount(const QModelIndex & /* parent */) const
{
    return rootItem->columnCount();
}

QVariant LMC_ParamEditor_TreeModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid())
        return QVariant();

    if (role != Qt::DisplayRole && role != Qt::EditRole)
        return QVariant();

    LMC_Param_TreeItem_Base *item = getItem(index);

    return item->data(index.column());
}

Qt::ItemFlags LMC_ParamEditor_TreeModel::flags(const QModelIndex &index) const
{
    if (!index.isValid())
        return 0;

    return Qt::ItemIsEditable | QAbstractItemModel::flags(index);
}
LMC_Param_TreeItem_Base *LMC_ParamEditor_TreeModel::getItem(const QModelIndex &index) const
{
    if (index.isValid()) {
        LMC_Param_TreeItem_Base *item = static_cast<LMC_Param_TreeItem_Base*>(index.internalPointer());
        if (item) return item;
    }
    return rootItem;
}

QVariant LMC_ParamEditor_TreeModel::headerData(int section, Qt::Orientation orientation,
                               int role) const
{
    if (orientation == Qt::Horizontal && role == Qt::DisplayRole){
        return rootItem->data(section);
    }
    else if (orientation == Qt::Vertical && role == Qt::DisplayRole){
        return (section+1);
    }
    return QVariant();
}

QModelIndex LMC_ParamEditor_TreeModel::index(int row, int column, const QModelIndex &parent) const
{
    if (parent.isValid() && parent.column() != 0)
        return QModelIndex();

    LMC_Param_TreeItem_Base *parentItem = getItem(parent);

    LMC_Param_TreeItem_Base *childItem = parentItem->child(row);
    if (childItem)
        return createIndex(row, column, childItem);
    else
        return QModelIndex();
}

bool LMC_ParamEditor_TreeModel::insertRows(int position, int rows, const QModelIndex &parent)
{
    LMC_Param_TreeItem_Base *parentItem = getItem(parent);
    bool success;

    beginInsertRows(parent, position, position + rows - 1);
    success = parentItem->insertChildren(position, rows, rootItem->columnCount());
    endInsertRows();

    return success;
}

QModelIndex LMC_ParamEditor_TreeModel::parent(const QModelIndex &index) const
{
    if (!index.isValid())
        return QModelIndex();

    LMC_Param_TreeItem_Base *childItem = getItem(index);
    LMC_Param_TreeItem_Base *parentItem = childItem->parent();

    if (parentItem == rootItem)
        return QModelIndex();

    return createIndex(parentItem->childNumber(), 0, parentItem);
}


bool LMC_ParamEditor_TreeModel::removeRows(int position, int rows, const QModelIndex &parent)
{
    LMC_Param_TreeItem_Base *parentItem = getItem(parent);
    bool success = true;

    beginRemoveRows(parent, position, position + rows - 1);
    success = parentItem->removeChildren(position, rows);
    endRemoveRows();

    return success;
}

bool LMC_ParamEditor_TreeModel::setParamData(int nPos,const LMC_Parameter& parameter)
{
    if(nPos >= 0 && nPos < rootItem->childItems.count()){
        *((static_cast<LMC_Param_TreeItem_Parameter*>(rootItem->childItems.at(nPos)))->parameter)=parameter;
        emit dataChanged(index(nPos,0), index(nPos,columnCount()-1));
        return true;
    }
    else{
        return false;
    }
}

LMC_Parameter *LMC_ParamEditor_TreeModel::getParameter(int nNo)
{
    if(nNo>=0 && nNo < rowCount()){
       return static_cast<LMC_Param_TreeItem_Parameter*>(rootItem->child(nNo))->parameter;
    }
    else{
        return NULL;
    }
}

const QList<LMC_Parameter *> LMC_ParamEditor_TreeModel::getParameterList()
{
    QList<LMC_Parameter *> listResult;
    for(int nParameter = 0;nParameter<rootItem->childCount();nParameter++){
        listResult.append(getParameter(nParameter));
    }
    return listResult;
}



int LMC_ParamEditor_TreeModel::rowCount(const QModelIndex &parent) const
{
    LMC_Param_TreeItem_Base *parentItem = getItem(parent);
    return parentItem->childCount();
}

bool LMC_ParamEditor_TreeModel::setData(const QModelIndex &index, const QVariant &value, int role)
{
    if (role != Qt::EditRole)  return false;
    LMC_Param_TreeItem_Base *item = getItem(index);
    bool result = item->setData(index.column(), value,Qt::EditRole);

    if (result)   emit dataChanged(index, index);

    return result;
}

bool LMC_ParamEditor_TreeModel::setHeaderData(int section, Qt::Orientation orientation,
                              const QVariant &value, int role)
{
    if (role != Qt::EditRole || orientation != Qt::Horizontal)
        return false;

    bool result = rootItem->setData(section, value);

    if (result)
        emit headerDataChanged(orientation, section, section);

    return result;
}

