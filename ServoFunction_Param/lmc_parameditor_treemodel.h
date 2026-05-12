#ifndef LMC_ParamEditor_TreeModel_H
#define LMC_ParamEditor_TreeModel_H

#include <QAbstractItemModel>
#include <QModelIndex>
#include <QVariant>
#include <QTreeView>
#include "lmc_parameter.h"
class LMC_ComboBoxDelegate;
class LMC_Param_TreeItem_Base;
class LMC_Param_TreeItem_Root;
//! [0]
class LMC_ParamEditor_TreeModel : public QAbstractItemModel
{
    Q_OBJECT
public:
    LMC_ParamEditor_TreeModel(QTreeView *treeView = 0);
    ~LMC_ParamEditor_TreeModel();

    QVariant data(const QModelIndex &index, int role) const override;
    QVariant headerData(int section, Qt::Orientation orientation,
                        int role = Qt::DisplayRole) const override;

    QModelIndex index(int row, int column,
                      const QModelIndex &parent = QModelIndex()) const override;
    QModelIndex parent(const QModelIndex &index) const override;

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;

    Qt::ItemFlags flags(const QModelIndex &index) const override;
    bool setData(const QModelIndex &index, const QVariant &value,
                 int role = Qt::EditRole) override;
    bool setHeaderData(int section, Qt::Orientation orientation,
                       const QVariant &value, int role = Qt::EditRole) override;

    bool insertRows(int position, int rows,
                    const QModelIndex &parent = QModelIndex()) override;
    bool removeRows(int position, int rows,
                    const QModelIndex &parent = QModelIndex()) override;
public:
    bool setParamData(int nPos,const LMC_Parameter& parameter);
    LMC_Parameter* getParameter(int nNo);
    const QList<LMC_Parameter*> getParameterList();

private:
    QTreeView *treeView;
    LMC_Param_TreeItem_Base *getItem(const QModelIndex &index) const;
    LMC_ComboBoxDelegate *comboDelegate;
    LMC_Param_TreeItem_Root *rootItem;
};

#endif // LMC_ParamEditor_TreeModel_H

