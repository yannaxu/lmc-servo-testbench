#ifndef LMC_FORM_FUNCTION_PARAM_H
#define LMC_FORM_FUNCTION_PARAM_H

#include "lmc_form_function.h"
#include <QtWidgets>

class LMC_Servo_Unit;
class LMC_TreeItem_Parameter;
class LMC_TreeParameterManage;
class LMC_Parameter;

class LMC_Form_Function_Param : public LMC_Form_Function
{
    Q_OBJECT
public:
    LMC_Form_Function_Param(LMC_Servo_Unit* paraServoUnit);
protected:
    void onAskSetFontSize(int nSize) override;
private:
    QString strFileLoaded_Before;
    QString strFileSaved_Before;

    LMC_TreeParameterManage *treeParameterManage;
    QLineEdit *txtFileName;
    QPushButton *btnOpenClose;
    QPushButton *btnSaveData;

    QListWidget *listColumnView;
    QComboBox *comboHierarchy;
    QLineEdit *txtFilter;
    QComboBox *comboFilter;
    QPushButton *btnClearLog;

    QPushButton *btnRead;
    QPushButton *btnCompare;
    QPushButton *btnWrite;
    QPushButton *btnRAM2ROM;
    QPushButton *btnROM2RAM;
    QPushButton *btnDefault;

    QList<LMC_Parameter *> listParameter;

    int Open_CSV(QString fileName);
    void exchangeMultipleParameters(uchar exchange);
    void redrawParameterTree();

    void OpenCSVFile(QString fileName);

protected:
    void dragEnterEvent(QDragEnterEvent *event) Q_DECL_OVERRIDE;
    void dropEvent(QDropEvent *event) Q_DECL_OVERRIDE;

private slots:
    void onBtnOpenClose();
    void onBtnSaveData();
    void onBtnClearLog();
    void onBtnRead();
    void onBtnCompare();
    void onBtnWrite();
    void onBtnRAM2ROM();
    void onBtnROM2RAM();
    void onBtnDefault();
    void onListColumnViews(QListWidgetItem *item);
    void onComboHierarchy(int);
    void onTreeParameterManage_ItemChanged(QTreeWidgetItem *treeItem,int nColumn);
    int onAskParameterExchange(LMC_TreeItem_Parameter *treeItem, uchar exchange);
    void onTreeParameterManage_ItemDoubleClicked(QTreeWidgetItem *item, int column);

};

#endif // LMC_FORM_FUNCTION_PARAM_H

