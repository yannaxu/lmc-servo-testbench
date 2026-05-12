#ifndef LMC_TREEPARAMETERMANAGE_H
#define LMC_TREEPARAMETERMANAGE_H

#include <QtWidgets>
class LMC_TreeItem_Parameter;
class LMC_TreeParameterManage : public QTreeWidget
{
    Q_OBJECT
public:
    LMC_TreeParameterManage(QWidget *parent);
    void clearContent();
protected:
    void keyPressEvent(QKeyEvent *event);//Virtual
signals:
    void askParameterExchange(LMC_TreeItem_Parameter *treeItem,uchar exchange);
};

#endif // LMC_TREEPARAMETERMANAGE_H
