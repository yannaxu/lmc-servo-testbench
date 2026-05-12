#ifndef LMC_FORM_PROJECTTREE_H
#define LMC_FORM_PROJECTTREE_H

#include <QWidget>
class LMC_Servo_TestBench;
class QTreeWidget;
class LMC_Tree_Project;
class LMC_Form_ProjectTree : public QWidget
{
    Q_OBJECT
public:
    explicit LMC_Form_ProjectTree(LMC_Servo_TestBench *paraServo_TestBench);

signals:

public slots:
private:
    LMC_Servo_TestBench *pServo_TestBench;
};

#endif // LMC_FORM_PROJECTTREE_H
