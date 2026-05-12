#ifndef LMC_FORM_FLEXIBLE_H
#define LMC_FORM_FLEXIBLE_H

#include <QWidget>
class LMC_ProjectTree_Item;

#define FONT_SIZE_MIN   10
#define FONT_SIZE_MAX   18
#define FONT_SIZE_DEFAULT   12

enum Form_State_Location {
    STATE_MDI,
    STATE_DOCK,
    STATE_MODAL
};
enum Form_State_Smart {
    STATE_NORMAL,
    STATE_SMART
};
enum Form_State_HideShow {
    STATE_HIDE,
    STATE_SHOW
};
class LMC_Servo_TestBench;
class QMdiSubWindow;
class QDockWidget;

class QMenu;
class QAction;

class LMC_Form_Flexible : public QWidget
{
    Q_OBJECT
public:
    explicit LMC_Form_Flexible(LMC_Servo_TestBench *paraServoTestBench);
    ~LMC_Form_Flexible();
    LMC_Servo_TestBench *pServoTestBench;
    LMC_ProjectTree_Item *treeItem;
    QMdiSubWindow *mdiSubWindow;
    QDockWidget *dockWidget;

    QMenu *menuFormFlexible;

    QAction *actMDI;
    QAction *actDock;
    QAction *actModal;
    QAction *actSmart;
    QAction *actHide;

    Form_State_Location state_FormLocation;
    Form_State_HideShow state_FormHideShow;

    void setFormLocation(Form_State_Location paraLocation);
    void showThisWindow();

    void setWindowTitle(const QString &title);
protected:
    void keyPressEvent(QKeyEvent *event);//Virtual
    virtual void onAskSetFontSize(int nSize);
private:
    int nFontSize;
private slots:
    void onActMDI();
    void onActDock();
    void onActModal();
    void onActSmart();
    void onActHide();
protected:
    void closeEvent(QCloseEvent *event);
    void contextMenuEvent(QContextMenuEvent *event);
signals:

public slots:
};

#endif // LMC_FORM_FLEXIBLE_H
