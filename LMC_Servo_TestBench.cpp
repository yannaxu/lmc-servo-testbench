#include <QtWidgets>

#include "LMC_Servo_TestBench.h"
#include "lmc_form_function.h"
#include "Project_Base/lmc_project_base.h"
#include "Project_Uart/lmc_project_uart.h"

#include "Project_App_Manage/lmc_projecttree_item.h"
#include "Project_App_Manage/lmc_tree_project.h"
#include "Project_App_Manage/lmc_form_projecttree.h"

#include "Form_Flexible/lmc_form_flexible.h"
#include "ServoFunction_Profile/lmc_form_profile_editor.h"
#include "ServoFunction_Monitor/lmc_form_monitor_viewer.h"


LMC_Servo_TestBench::LMC_Servo_TestBench(QWidget *parent): QMainWindow(parent)
{
    strVersion = "V040";
    strDate_Updated = "2024.11.21";

    createMenu();
    createMDI();
    createDockTree();

    pDialogAbout = new QDialog(this);
    pDialogAbout->setWindowTitle(QString(tr("About")));
    QLabel *plabel_1 = new QLabel(QString(tr("LMC_Servo_TestBench.")));
    QLabel *plabel_2 = new QLabel(QString(tr("Coder : LMC-ZXZZ-CMI")));
    QLabel *plabel_3 = new QLabel(QString(tr("Tel : 02-338-7035 : 191-211-7847")));
    QLabel *plabel_4 = new QLabel(QString(tr("Version : %1 (%2)")).arg(strVersion).arg(strDate_Updated));

    QVBoxLayout *play_About = new QVBoxLayout;
    play_About->addWidget(plabel_1);
    play_About->addWidget(plabel_2);
    play_About->addWidget(plabel_3);
    play_About->addWidget(plabel_4);

    pDialogAbout->setLayout(play_About);
    pDialogAbout->hide();
    pDialogAbout->setModal(true);

    showMaximized();

    setWindowTitle(QString(tr("LMC_Servo_TestBench_%1(%2)")).arg(strVersion).arg(strDate_Updated));
}

LMC_Servo_TestBench::~LMC_Servo_TestBench()
{

}

void LMC_Servo_TestBench::closeEvent(QCloseEvent *event)
{
    while(!listProject.isEmpty()) {
        delete listProject.takeFirst();
    }
    event->accept();
}

void LMC_Servo_TestBench::createMenu()
{
    menuProject = menuBar()->addMenu(tr("Project"));
    menuTools = menuBar()->addMenu(tr("Tools"));
    menuWindow = menuBar()->addMenu(tr("Window"));
    menuHelp =  menuBar()->addMenu(tr("Help"));

    actProject_UART = new QAction(tr("Create UART Project"), this);
    connect(actProject_UART, &QAction::triggered, this, &LMC_Servo_TestBench::onActProject_UART);
    menuProject->addAction(actProject_UART);

    actProject_MODBUS = new QAction(tr("Create MODBUS Project"), this);
    connect(actProject_MODBUS, &QAction::triggered, this, &LMC_Servo_TestBench::onActProject_MODBUS);
    menuProject->addAction(actProject_MODBUS);

    menuProject->addSeparator();
    actProject_Close = new QAction(tr("Close Current Project"), this);
    connect(actProject_Close, &QAction::triggered, this, &LMC_Servo_TestBench::onActProject_Close);
    menuProject->addAction(actProject_Close);


    actTools_ProfileEditor= new QAction(tr("Profile Editor"), this);
    connect(actTools_ProfileEditor, &QAction::triggered, this, &LMC_Servo_TestBench::onActTools_ProfileEditor);
    menuTools->addAction(actTools_ProfileEditor);

    actTools_MonitorViewer= new QAction(tr("Monitor Data Viewer"), this);
    connect(actTools_MonitorViewer, &QAction::triggered, this, &LMC_Servo_TestBench::onActTools_MonitorViewer);
    menuTools->addAction(actTools_MonitorViewer);

    actWindow_Welcome= new QAction(tr("Welcome"), this);
    connect(actWindow_Welcome, &QAction::triggered, this, &LMC_Servo_TestBench::onActWindow_Welcome);
    menuWindow->addAction(actWindow_Welcome);

    actWindow_Options= new QAction(tr("Options"), this);
    connect(actWindow_Options, &QAction::triggered, this, &LMC_Servo_TestBench::onActWindow_Options);
    menuWindow->addAction(actWindow_Options);


    actHelp_Assist= new QAction(tr("Assist"), this);
    connect(actHelp_Assist, &QAction::triggered, this, &LMC_Servo_TestBench::onActHelp_Assist);
    menuHelp->addAction(actHelp_Assist);

    actHelp_About= new QAction(tr("About"), this);
    connect(actHelp_About, &QAction::triggered, this, &LMC_Servo_TestBench::onActHelp_About);
    menuHelp->addAction(actHelp_About);

}

void LMC_Servo_TestBench::createMDI()
{
    pMdiArea = new QMdiArea(this);
    pMdiArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    pMdiArea->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    pMdiArea->setViewMode(QMdiArea::TabbedView);
    pMdiArea->setTabsClosable(true);
    pMdiArea->setTabsMovable(true);
    connect(pMdiArea,SIGNAL(subWindowActivated(QMdiSubWindow*)),this,SLOT(onMdiSubWnd_Activated(QMdiSubWindow*)));
    setCentralWidget(pMdiArea);
}

void LMC_Servo_TestBench::createDockTree()
{
    treeProject = new LMC_Tree_Project(this);

    QDockWidget *dockProjectTree = new QDockWidget(tr("Project and Servo Hierachy"), this);
    dockProjectTree->setAllowedAreas(Qt::LeftDockWidgetArea | Qt::RightDockWidgetArea);
    menuWindow->addAction(dockProjectTree->toggleViewAction());
    formProjectTree = new LMC_Form_ProjectTree(this);
    dockProjectTree->setWidget(formProjectTree);
    addDockWidget(Qt::RightDockWidgetArea, dockProjectTree);
    //dockProjectTree->hide();
}

void LMC_Servo_TestBench::onMdiSubWnd_Activated(QMdiSubWindow *window)
{
    if(window != NULL){
       window->widget()->showMaximized();
    }
}

void LMC_Servo_TestBench::onActProject_UART(){
    LMC_Project_Uart *projectUart = new LMC_Project_Uart(this);
    connect(projectUart,SIGNAL(msgClose_Ask()),this,SLOT(onMsg_Close_Project()),Qt::QueuedConnection);
    listProject.append(projectUart);
}

void LMC_Servo_TestBench::onActProject_MODBUS(){
}

void LMC_Servo_TestBench::onActProject_Close(){
}


void LMC_Servo_TestBench::onActTools_ProfileEditor(){
    LMC_Form_Profile_Editor *formProfileEditor = new LMC_Form_Profile_Editor;
    formProfileEditor->show();
}

void LMC_Servo_TestBench::onActTools_MonitorViewer()
{
    LMC_Form_Monitor_Viewer *formMonitorViewer = new LMC_Form_Monitor_Viewer;
    formMonitorViewer->show();
}

void LMC_Servo_TestBench::onActWindow_Welcome(){
}
void LMC_Servo_TestBench::onActWindow_Options(){
}

void LMC_Servo_TestBench::onActHelp_Assist()
{

}

void LMC_Servo_TestBench::onActHelp_About()
{
      pDialogAbout->show();
}

void LMC_Servo_TestBench::onMsg_Close_Project()
{
    LMC_Project_Base *pProject = static_cast<LMC_Project_Base*>(sender());
    delete pProject;
}

