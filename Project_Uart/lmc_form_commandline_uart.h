#ifndef LMC_FORM_COMMANDLINE_UART_H
#define LMC_FORM_COMMANDLINE_UART_H

#include "lmc_form_project_aux.h"
#include <QtWidgets>
class LMC_Project_Uart;
class LMC_Form_CommandLine_Uart : public LMC_Form_Project_Aux
{
	Q_OBJECT
public:
    LMC_Form_CommandLine_Uart(LMC_Project_Uart* paraProject);
    QPushButton *btnConnection;
private:
    QPushButton *btnClearComm;

    QLineEdit *editCommandTxt;
    QLineEdit *editCommandHex;
    QPushButton *btnCommandTxt;
    QPushButton *btnCommandHex;

    void printConsole(QString strLog);

private slots:
    void onBtnConnection();
    void onBtnClearComm();

    void onBtnCommandTxt();
    void onBtnCommandHex();
};

#endif // LMC_FORM_COMMANDLINE_UART_H
