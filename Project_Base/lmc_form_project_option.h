#ifndef LMC_FORM_PROJECT_OPTION_H
#define LMC_FORM_PROJECT_OPTION_H

#include <QtWidgets>

class LMC_Project_Base;
class LMC_Form_Project_Option : public QDialog
{
    Q_OBJECT
public:
    explicit LMC_Form_Project_Option(LMC_Project_Base *paraProject);
    QLineEdit *editName;
    QCheckBox *check_Use_RxTx_Mask;
private:
    LMC_Project_Base *pProject;
    QPushButton *btnOK;
    QPushButton *btnCancel;
private slots:
    void onBtnOK();
    void onBtnCancel();
signals:

public slots:
};

#endif // LMC_FORM_PROJECT_OPTION_H
