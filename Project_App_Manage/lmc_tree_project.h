#ifndef LMC_TREE_PROJECT_H
#define LMC_TREE_PROJECT_H

#include <QTreeWidget>

#include <QMenu>
#include <QAction>
class LMC_Servo_TestBench;
class LMC_Tree_Project : public QTreeWidget
{
    Q_OBJECT
public:
    LMC_Tree_Project(LMC_Servo_TestBench *paraServo_TestBench);
    LMC_Servo_TestBench *pServo_TestBench;
protected:
    void contextMenuEvent(QContextMenuEvent *event);
private:
private slots:
    void onItemDoubleClicked(QTreeWidgetItem *item, int column);
};

#endif // LMC_TREE_PROJECT_H
