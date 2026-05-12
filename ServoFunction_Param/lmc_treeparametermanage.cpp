#include "lmc_treeparametermanage.h"
#include "lmc_treeitem_parameter.h"
#include "lmc_servo_testbench_defines.h"
LMC_TreeParameterManage::LMC_TreeParameterManage(QWidget *parent):QTreeWidget(parent)
{
    clear();
    setColumnCount(LMC_Parameter::getFieldCount());
    QTreeWidgetItem *treeHeader = headerItem();
    for(int col = 0;col<LMC_Parameter::getFieldCount();col++){
        treeHeader->setText(col,LMC_Parameter::getFieldName((PARAMETER_FIELD)col));
        treeHeader->setData(col,Qt::UserRole,col);
    }
}

void LMC_TreeParameterManage::clearContent()
{
    while(topLevelItemCount() > 0){
        delete takeTopLevelItem(0);
    }
}

void LMC_TreeParameterManage::keyPressEvent(QKeyEvent *event)
{
    if(currentItem() != NULL && currentItem()->parent() != NULL){
        switch (event->key()) {
        case Qt::Key_F2:
            emit askParameterExchange((LMC_TreeItem_Parameter*)currentItem(),PACKET_ID_PARAM_READ);
            break;
        case Qt::Key_F3:
            emit askParameterExchange((LMC_TreeItem_Parameter*)currentItem(),PACKET_ID_PARAM_COMPARE);
            break;
        case Qt::Key_F4:
            emit askParameterExchange((LMC_TreeItem_Parameter*)currentItem(),PACKET_ID_PARAM_WRITE);
            break;
        default:
            break;
        }
    }
    QTreeWidget::keyPressEvent(event);
    //QCoreApplication::sendEvent(parentWidget(),event);
}
