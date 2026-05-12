#ifndef LMC_Param_TreeItem_Base_H
#define LMC_Param_TreeItem_Base_H

#include <QList>
#include <QVariant>
#include <QVector>

class LMC_Param_TreeItem_Base
{
public:
    explicit LMC_Param_TreeItem_Base(LMC_Param_TreeItem_Base *parent = 0);
    virtual ~LMC_Param_TreeItem_Base() ;

    LMC_Param_TreeItem_Base *child(int number);
    int childCount() const;
    int columnCount() const;
    virtual QVariant data(int column,int role = Qt::DisplayRole) const;
    virtual bool insertChildren(int /*position*/, int /*count*/, int /*columns*/);
    LMC_Param_TreeItem_Base *parent();
    bool removeChildren(int position, int count);
    int childNumber() const;
    virtual bool setData(int column, const QVariant &value, int role = Qt::EditRole);

public:
    QList<LMC_Param_TreeItem_Base*> childItems;
protected:
private:
    LMC_Param_TreeItem_Base *parentItem;
};

#endif // LMC_Param_TreeItem_Base_H

