#include "lmc_form_flexible.h"
#include <QCloseEvent>
#include "LMC_Servo_TestBench.h"

#include <QtWidgets>

LMC_Form_Flexible::LMC_Form_Flexible(LMC_Servo_TestBench *paraServoTestBench) : QWidget(paraServoTestBench)
{
    nFontSize = FONT_SIZE_DEFAULT;
    onAskSetFontSize(nFontSize);

    setParent(NULL,Qt::Window);
    pServoTestBench = paraServoTestBench;
    state_FormLocation = STATE_MODAL;
    state_FormHideShow = STATE_HIDE;

    menuFormFlexible = new QMenu("Flexible Form");

    actMDI = new QAction("MDI");
    actMDI->setCheckable(true);
    connect(actMDI,SIGNAL(triggered()),this,SLOT(onActMDI()));

    actDock = new QAction("Dock");
    actDock->setCheckable(true);
    connect(actDock,SIGNAL(triggered()),this,SLOT(onActDock()));

    actModal = new QAction("Modal");
    actModal->setCheckable(true);
    connect(actModal,SIGNAL(triggered()),this,SLOT(onActModal()));

    actSmart = new QAction("Smart");
    actSmart->setCheckable(true);
    connect(actSmart,SIGNAL(triggered()),this,SLOT(onActSmart()));

    actHide = new QAction("View");
    actHide->setCheckable(true);
    connect(actHide,SIGNAL(triggered()),this,SLOT(onActMDI()));

    menuFormFlexible->addAction(actMDI);
    menuFormFlexible->addAction(actDock);
    menuFormFlexible->addAction(actModal);
    menuFormFlexible->addSeparator();
    menuFormFlexible->addAction(actSmart);
    menuFormFlexible->addSeparator();
    menuFormFlexible->addAction(actHide);
}

LMC_Form_Flexible::~LMC_Form_Flexible()
{
    setFormLocation(STATE_MODAL);
    delete menuFormFlexible;
    delete actMDI;
    delete actDock;
    delete actModal;
    delete actSmart;
    delete actHide;
}

void LMC_Form_Flexible::setFormLocation(Form_State_Location paraLocation)
{
    actDock->setChecked(false);
    actMDI->setChecked(false);
    actModal->setChecked(false);
    if(paraLocation == STATE_MDI){
        if(state_FormLocation == STATE_DOCK){
            pServoTestBench->removeDockWidget(dockWidget);
            dockWidget->setWidget(NULL);
            setParent(NULL,Qt::Window);
            delete dockWidget;
        }

        if(state_FormLocation == STATE_MDI && state_FormHideShow == STATE_SHOW){
            pServoTestBench->pMdiArea->setActiveSubWindow(mdiSubWindow);
        }
        else{
            mdiSubWindow = pServoTestBench->pMdiArea->addSubWindow(this);
            showMaximized();
        }
        state_FormLocation = STATE_MDI;
        state_FormHideShow = STATE_SHOW;
        show();
        actMDI->setChecked(true);
    }
    else if(paraLocation == STATE_MODAL){
        if(state_FormLocation == STATE_DOCK){
            pServoTestBench->removeDockWidget(dockWidget);
            dockWidget->setWidget(NULL);
            setParent(NULL,Qt::Window);
            delete dockWidget;
        }

        if(state_FormHideShow == STATE_SHOW && state_FormLocation == STATE_MDI){
            mdiSubWindow->mdiArea()->removeSubWindow(this);
            mdiSubWindow->mdiArea()->removeSubWindow(mdiSubWindow);
            delete mdiSubWindow;
        }
        state_FormLocation = STATE_MODAL;
        state_FormHideShow = STATE_SHOW;
        show();
        actModal->setChecked(true);
    }
    else if(paraLocation == STATE_DOCK){
        if(state_FormLocation == STATE_DOCK){
            dockWidget->show();
            dockWidget->activateWindow();
            return;
        }
        else if(state_FormLocation == STATE_MDI && state_FormHideShow == STATE_SHOW){
            mdiSubWindow->mdiArea()->removeSubWindow(this);
            mdiSubWindow->mdiArea()->removeSubWindow(mdiSubWindow);
            delete mdiSubWindow;
        }
        //hide();
        dockWidget = new QDockWidget();
        dockWidget->setAllowedAreas(Qt::AllDockWidgetAreas);

        dockWidget->setWidget(this);
        dockWidget->setWindowTitle(windowTitle());

        pServoTestBench->addDockWidget(Qt::BottomDockWidgetArea, dockWidget);

        state_FormLocation = STATE_DOCK;
        state_FormHideShow = STATE_SHOW;
        show();
        actDock->setChecked(true);
    }
    activateWindow();
}

void LMC_Form_Flexible::showThisWindow()
{
    setFormLocation(state_FormLocation);
}

void LMC_Form_Flexible::setWindowTitle(const QString &title)
{
    QWidget::setWindowTitle(title);
    if(state_FormHideShow == STATE_SHOW && state_FormLocation == STATE_DOCK){
        dockWidget->setWindowTitle(title);
    }
}

void LMC_Form_Flexible::closeEvent(QCloseEvent *event)
{
    event->ignore();
    if(state_FormLocation == STATE_MDI){
        mdiSubWindow->mdiArea()->removeSubWindow(this);
        mdiSubWindow->mdiArea()->removeSubWindow(mdiSubWindow);
        delete mdiSubWindow;
        hide();
    }
    else if(state_FormLocation == STATE_MODAL){
        hide();
    }
    else if(state_FormLocation == STATE_DOCK){
        pServoTestBench->removeDockWidget(dockWidget);
    }
    state_FormHideShow = STATE_HIDE;
}

void LMC_Form_Flexible::contextMenuEvent(QContextMenuEvent *event)
{
    menuFormFlexible->exec(event->globalPos());
}

void LMC_Form_Flexible::onActMDI(){
    setFormLocation(STATE_MDI);
}
void LMC_Form_Flexible::onActDock(){
    setFormLocation(STATE_DOCK);
}
void LMC_Form_Flexible::onActModal(){
    setFormLocation(STATE_MODAL);
}
void LMC_Form_Flexible::onActSmart(){

}
void LMC_Form_Flexible::onActHide(){

}

void LMC_Form_Flexible::keyPressEvent(QKeyEvent *event)
{
    bool bProcessed = false;
    switch (event->key()) {
    case Qt::Key_Plus:
        if(event->modifiers() & Qt::ControlModifier){
            nFontSize++;if(nFontSize > FONT_SIZE_MAX) nFontSize = FONT_SIZE_MAX;
            onAskSetFontSize(nFontSize);
            bProcessed = true;
        }
        break;
    case Qt::Key_Minus:
        if(event->modifiers() & Qt::ControlModifier){
            nFontSize--;if(nFontSize < FONT_SIZE_MIN) nFontSize = FONT_SIZE_MIN;
            onAskSetFontSize(nFontSize);
            bProcessed = true;
        }
        break;
    default:
        break;
    }
    if(!bProcessed){
        QWidget::keyPressEvent(event);

        //QCoreApplication::sendEvent(parentWidget(),event);
    }
}

void LMC_Form_Flexible::onAskSetFontSize(int nSize)
{
    QFont newFont = QFont(font());
    newFont.setPixelSize(nSize);
    setFont(newFont);
}
