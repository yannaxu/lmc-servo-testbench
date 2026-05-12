#include <QApplication>
#include "LMC_Servo_TestBench.h"
#include "ServoFunction_Monitor/lmc_form_monitor_viewer.h"

int main(int argc, char *argv[])
{
    if(argc <= 1)
    {
        QApplication a(argc, argv);
        QApplication::setStyle("fusion");

        LMC_Servo_TestBench w;
        w.show();
        return a.exec();
    }
    else
    {
        for(int nArgIndex = 1; nArgIndex<argc;nArgIndex++)
        {
            //QString strFileName(argv[nArgIndex]);
            QString strFileName = QString::fromLocal8Bit(argv[nArgIndex]);
            if(strFileName.endsWith(QString(".CSV")) || strFileName.endsWith(QString(".MONI")))
            {
                QApplication a(argc, argv);
                QApplication::setStyle("fusion");

                LMC_Form_Monitor_Viewer *formMonitorViewer = new LMC_Form_Monitor_Viewer(strFileName);
                formMonitorViewer->show();

                return a.exec();
            }
        }
    }
    return 0;
}
