#ifndef LMC_SERVO_UNIT_H
#define LMC_SERVO_UNIT_H
#include <QObject>
#include <QList>
class LMC_Form_Function;
class LMC_Form_Function_Param;
class LMC_Form_Function_Profile;
class LMC_Project_Base;
class LMC_ProjectTree_Item;
class QMenu;
class QAction;
class LMC_Servo_Unit : QObject
{
    Q_OBJECT
public:
    LMC_Servo_Unit(LMC_Project_Base *paraProject);
    QList<LMC_Form_Function*> listFormFunction;
    LMC_Project_Base* pProject;
    LMC_ProjectTree_Item *treeItem;

    QMenu *menuTree;
    QAction *actOption;
    QAction *actClose;

    void closeServoUnit();
private:
private slots:
    void onActOption();
    void onActClose();
};

#endif // LMC_SERVO_UNIT_H
