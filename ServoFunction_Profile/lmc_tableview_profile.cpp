#include "lmc_tableview_profile.h"

LMC_TableView_Profile::LMC_TableView_Profile(LMC_TableModel_Profile *paraTableModel)
{
    tableModel  = paraTableModel;
    setModel(tableModel);
    setSelectionMode(QAbstractItemView::ExtendedSelection);

    setColumnWidth(0,50);
    setColumnWidth(1,50);
    setColumnWidth(2,50);
    setColumnWidth(3,100);
    setMaximumWidth(300);
    setMinimumWidth(250);
}

void LMC_TableView_Profile::keyPressEvent(QKeyEvent *event)
{
    int nInsertRow = 0;
    int nInsertCount = 0;

    QModelIndex indexCurrent = currentIndex();
    LMC_Profile_Unit profile_Clone;

    switch (event->key()) {
    case Qt::Key_Delete:
        if(tableModel->isDataLocked()) break;
        while(selectedIndexes().count()>0)
        {
            tableModel->removeRow(selectedIndexes().first().row());
        }
        break;
    case Qt::Key_Backspace:
        if(tableModel->isDataLocked()) break;
        foreach(QModelIndex tempIndex,selectedIndexes())
        {
            tableModel->setData(tempIndex,QString(""));
        }
        break;
    case Qt::Key_Insert:
        if(tableModel->isDataLocked()) break;
        if(event->modifiers() & Qt::AltModifier ) nInsertCount = 5;
        else nInsertCount = 1;

        if(indexCurrent.isValid()){
            if(event->modifiers() & Qt::ShiftModifier)
            {
                nInsertRow = indexCurrent.row();
            }
            else{
                nInsertRow = indexCurrent.row()+1;
            }
        }
        else{
            nInsertRow=0;
        }

        if((event->modifiers() & Qt::ControlModifier) && indexCurrent.isValid())
        {
            LMC_Profile_Unit cloned = tableModel->listProfileUnit.at(indexCurrent.row());
            foreach(QModelIndex tempIndex,selectionModel()->selectedIndexes()){
                if(tempIndex.row() != indexCurrent.row()) continue;
                profile_Clone.setFieldContent(tempIndex.column(),cloned.getFieldContent(tempIndex.column()));
            }
        }

        while(nInsertCount>0){
            nInsertCount--;
            tableModel->insertRow(nInsertRow);
            tableModel->setProfileUnit(nInsertRow,profile_Clone);
            nInsertRow++;
        }
        break;
    default:
        QTableView::keyPressEvent(event);
        break;
    }
}
