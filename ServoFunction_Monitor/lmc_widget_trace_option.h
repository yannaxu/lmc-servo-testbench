#ifndef LMC_WIDGET_TRACE_OPTION_H
#define LMC_WIDGET_TRACE_OPTION_H

#include <QtWidgets>
#include "lmc_servo_testbench_defines.h"

typedef struct _TRACE_OPTION
{
    uchar ucTraceID = TRACE_I_Alpha;
    uchar ucTraceVarType = VAR_TYPE_FLOAT;
    uchar ucTraceColor;
    double dAmplitude = 1;
    double dOffset = 0;
    bool bView = true;
    QString strComment;
}TRACE_OPTION;

class Combo_ColorSelect;

class LMC_Widget_Trace_Option : public QWidget
{
    Q_OBJECT
public:
    LMC_Widget_Trace_Option(const TRACE_OPTION& clone = TRACE_OPTION());

    bool setTraceOption(TRACE_OPTION clone);

    void setDSP_View(bool bIsShow);

    TRACE_OPTION  traceOption;
    TRACE_OPTION getTraceOption();
    TRACE_OPTION updateTraceOption();
    QComboBox *comboVariable;
    Combo_ColorSelect *comboVarColor;
    QComboBox *comboVarType;
    QLineEdit *editComment;

    //DSP_SIMPLE
    QWidget *widget_DSP;
    QCheckBox *check_DSP_AVG_ALL;
    QLineEdit *txt_DSP_AVR_ALL;

    QCheckBox *check_DSP_SqrAVG_ALL;
    QLineEdit *txt_DSP_SqrAVR_ALL;

    QCheckBox *check_DSP_MIN_ALL;
    QLineEdit *txt_DSP_MIN_ALL;

    QCheckBox *check_DSP_MAX_ALL;
    QLineEdit *txt_DSP_MAX_ALL;

    QCheckBox *check_DSP_DIST_ALL;
    QLineEdit *txt_DSP_DIST_ALL;

    QCheckBox *check_DSP_AVG_LOCAL;
    QLineEdit *txt_DSP_AVR_LOCAL;

    QCheckBox *check_DSP_SqrAVG_LOCAL;
    QLineEdit *txt_DSP_SqrAVR_LOCAL;

    QCheckBox *check_DSP_MIN_LOCAL;
    QLineEdit *txt_DSP_MIN_LOCAL;

    QCheckBox *check_DSP_MAX_LOCAL;
    QLineEdit *txt_DSP_MAX_LOCAL;

    QCheckBox *check_DSP_DIST_LOCAL;
    QLineEdit *txt_DSP_DIST_LOCAL;

    void updateOption();

private:
    QTableWidgetItem *pTableWidgetItem;
    QCheckBox *checkView;
    QDoubleSpinBox *spinAmplitude;
    QDoubleSpinBox *spinOffset;


private slots:
    void onTraceVariableChanged(int nIndex);
    void onTraceVarColorChanged(int);
    void onTraceVarTypeChanged(int);
    void onCheckViewChanged(int);
    void onSpinAmpitude(double);
    void onSpinOffset(double);
    void onComment_Changed();
signals:
    void msgTraceOptionChanged_Variable_VarType(LMC_Widget_Trace_Option *optionSeder);
    void msgTraceOptionChanged_VarColor(LMC_Widget_Trace_Option *optionSeder);
    //void msgTraceOptionChanged_VarComment(LMC_Widget_Trace_Option *optionSeder);
    void msgTraceOptionChanged_AmpOffset(LMC_Widget_Trace_Option *optionSeder/*,double dAmplitude, double dOffset*/);
    void msgTraceViewChanged(LMC_Widget_Trace_Option *optionSeder,bool bViewState);
};

#endif // LMC_WIDGET_TRACE_OPTION_H
