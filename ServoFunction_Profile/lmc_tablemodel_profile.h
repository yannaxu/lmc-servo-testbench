#ifndef LMC_TABLEMODEL_PROFILE_H
#define LMC_TABLEMODEL_PROFILE_H

#include <QObject>
#include <QAbstractTableModel>

#include "lmc_profile_unit.h"

class LMC_TableModel_Profile : public QAbstractTableModel
{
    Q_OBJECT
public:
    LMC_TableModel_Profile();

    QVariant data(const QModelIndex &index, int role) const override;
    QVariant headerData(int section, Qt::Orientation orientation,
                        int role = Qt::DisplayRole) const override;

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    Qt::ItemFlags flags(const QModelIndex &index) const override;
    bool setData(const QModelIndex &index, const QVariant &value,
                 int role = Qt::EditRole) override;

    bool insertRows(int position, int rows,
                    const QModelIndex &parent = QModelIndex()) override;
    bool removeRows(int position, int rows,
                    const QModelIndex &parent = QModelIndex()) override;

    bool setProfileUnit(int position,const LMC_Profile_Unit& profileUnit);
    bool lockData(bool bLock = true);
    bool isDataLocked(){return bDataLocked;}
    QList<LMC_Profile_Unit> listProfileUnit;
private:
    bool bDataLocked;
/*
    QModelIndex index(int row, int column,
                      const QModelIndex &parent = QModelIndex()) const override;
    QModelIndex parent(const QModelIndex &index) const override;
*/
};

#endif // LMC_TABLEMODEL_PROFILE_H
