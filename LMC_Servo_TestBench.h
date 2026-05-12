#ifndef LMC_SERVO_TESTBENCH_H
#define LMC_SERVO_TESTBENCH_H

#include <QMainWindow>
#include <QList>
class LMC_Project_Base;
class LMC_Form_ProjectTree;
class QMdiArea;
class QMdiSubWindow;
class LMC_Form_Flexible;
class LMC_Form_ProjectTree;
class LMC_Tree_Project;

class LMC_Servo_TestBench : public QMainWindow
{
    Q_OBJECT

public:
    LMC_Servo_TestBench(QWidget *parent = 0);
    ~LMC_Servo_TestBench();
public :
    QList<LMC_Project_Base*> listProject;
    QMenu *menuProject;
    QMenu *menuTools;
    QMenu *menuWindow;
    QMenu *menuHelp;

    QMdiArea *pMdiArea;
    LMC_Form_ProjectTree *formProjectTree;
    LMC_Tree_Project *treeProject;
protected :
    void closeEvent(QCloseEvent *event);
private:
    void createMenu();
    void createMDI();
    void createDockTree();

private:
    QDialog *pDialogAbout;

    QAction *actProject_UART;
    QAction *actProject_MODBUS;
    QAction *actProject_Close;

    QAction *actTools_ProfileEditor;
    QAction *actTools_MonitorViewer;

    QAction *actWindow_Welcome;
    QAction *actWindow_Options;

    QAction *actHelp_Assist;
    QAction *actHelp_About;

    QString strVersion;
    QString strDate_Updated;
private slots:
    void onMdiSubWnd_Activated(QMdiSubWindow *window);
    void onActProject_UART();
    void onActProject_MODBUS();
    void onActProject_Close();

    void onActTools_ProfileEditor();
    void onActTools_MonitorViewer();

    void onActWindow_Welcome();
    void onActWindow_Options();

    void onActHelp_Assist();
    void onActHelp_About();
    //
    void onMsg_Close_Project();
};

#endif // LMC_SERVO_TESTBENCH_H
