#ifndef LMC_TABLEVIEW_PROFILE_H
#define LMC_TABLEVIEW_PROFILE_H

#include <QTableView>
#include <QKeyEvent>
#include <QModelIndex>
#include "lmc_tablemodel_profile.h"
#include "lmc_profile_unit.h"

class LMC_TableView_Profile : public QTableView
{
public:
    LMC_TableView_Profile(LMC_TableModel_Profile *paraTableModel);
protected:
    void keyPressEvent(QKeyEvent *event);
private:
    LMC_TableModel_Profile *tableModel;
};

#endif // LMC_TABLEVIEW_PROFILE_H
