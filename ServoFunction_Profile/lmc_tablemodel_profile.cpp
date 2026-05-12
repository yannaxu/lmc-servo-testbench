#include "lmc_tablemodel_profile.h"

LMC_TableModel_Profile::LMC_TableModel_Profile()
{
    lockData(false);
}

QVariant LMC_TableModel_Profile::data(const QModelIndex &index, int role) const
{
    if(index.isValid() && ( role == Qt::DisplayRole || role == Qt::EditRole )){
        return listProfileUnit.at(index.row()).getFieldContent(index.column());
    }
    else{
        return QVariant();
        //return QAbstractTableModel::data(index,role);
    }
}

QVariant LMC_TableModel_Profile::headerData(int section, Qt::Orientation orientation, int role) const
{
    if(role == Qt::DisplayRole || role == Qt::EditRole){
        if(orientation == Qt::Vertical){
            return QString("%1").arg(section+1);
        }
        else if(orientation == Qt::Horizontal){
            return LMC_Profile_Unit::getFieldName(section);
        }
    }
    return QVariant();
}

int LMC_TableModel_Profile::rowCount(const QModelIndex &/*parent*/) const
{
    return listProfileUnit.count();
}

int LMC_TableModel_Profile::columnCount(const QModelIndex &/*parent*/) const
{
    return  LMC_Profile_Unit::getFieldCount();
}

Qt::ItemFlags LMC_TableModel_Profile::flags(const QModelIndex &index) const
{
    if (!index.isValid()) return 0;
    if(bDataLocked && index.column()<PROFILE_UNIT_FIELD_COMMENT){
        return QAbstractItemModel::flags(index);
    }
    else{
        return Qt::ItemIsEditable | QAbstractItemModel::flags(index);
    }
}

bool LMC_TableModel_Profile::setData(const QModelIndex &index, const QVariant &value, int role)
{
    bool result;
    if(index.isValid() && (role == Qt::DisplayRole || role == Qt::EditRole)){
        result = listProfileUnit[index.row()].setFieldContent(index.column(),value.toString());
    }
    else{
        result =  QAbstractTableModel::setData(index,value,role);
    }
    if (result)  emit dataChanged(index, index);
    return result;
}

bool LMC_TableModel_Profile::insertRows(int position, int rows, const QModelIndex &parent)
{
    bool success = true;

    beginInsertRows(parent, position, position + rows - 1);
    listProfileUnit.insert(position,LMC_Profile_Unit());
    endInsertRows();

    return success;
}

bool LMC_TableModel_Profile::removeRows(int position, int rows, const QModelIndex &parent)
{
    bool success = true;
    if(rows <= 0) return false;
    beginRemoveRows(parent, position, position + rows - 1);
    while(rows>0){
        listProfileUnit.removeAt(position);
        rows--;
    }
    endRemoveRows();

    return success;
}

bool LMC_TableModel_Profile::setProfileUnit(int position, const LMC_Profile_Unit &profileUnit)
{
    if(position>=0 && position < rowCount()){
        listProfileUnit.replace(position,profileUnit);
        emit dataChanged(index(position,0),index(position,columnCount()-1));
        return true;
    }
    else return false;
}

bool LMC_TableModel_Profile::lockData(bool bLock)
{
    bDataLocked  = bLock;
    return true;
}


