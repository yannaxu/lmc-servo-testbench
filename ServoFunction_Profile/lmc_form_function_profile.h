#ifndef LMC_FORM_FUNCTION_PROFILE_H
#define LMC_FORM_FUNCTION_PROFILE_H

#include <QtWidgets>

#include "lmc_form_function.h"
#include "lmc_form_profile_editor.h"

class LMC_Widget_ChartView_TV;

class LMC_Form_Function_Profile : public LMC_Form_Function
{
    Q_OBJECT
public:
    enum ProfileState {
        ProfileState_Editing,
        ProfileState_Configured,
        ProfileState_Providing,
        ProfileState_Stoped,
        ProfileState_Error
    };
public:
    LMC_Form_Function_Profile(LMC_Servo_Unit* paraServoUnit);
    LMC_Form_Function_Profile::ProfileState getProfileState();

    void setProfileState(ProfileState paraProfileState);
private:
    ProfileState nProfileState;

    LMC_Form_Profile_Editor *profileEditor;
    LMC_Widget_ChartView_TV *chartView_TV_applied;
    QChart *chartApplied;
    QLineSeries *lineApplied;
    QLineSeries *lineApplying;

    QComboBox *comboProfileType;
    QComboBox *comboVariableType;
    QLineEdit *txtValueWeight;
    QLineEdit *txtRepeatCount;
    QLineEdit *txtTimeWeight;

    QLineEdit *txtDirectValue;

    QPushButton *btnReset;
    QPushButton *btnConfigure;
    QPushButton *btnBeginEnd;
    QPushButton *btnStopPlay;
    QPushButton *btnNext;
    QPushButton *btnDirectValue;
    QLineEdit *txtClock;

    QTimer *timerOneProfile;
    QTimer *timerVirtualProfile;
    QTime  *timeClock;
    uchar ucProfileType;
    uchar ucVariableType;
    float fValueWeight;
    float fTimeWeight;
    int nRepeat;
    int nRepeated;
    int nCurrentProfileIndex;

    uchar configureProfile();
    uchar unconfigureProfile();
    uchar beginProfile();
    uchar endProfile();
    uchar stopProfile();
    uchar playProfile();
    uchar nextProfile();

    uchar sendProfileData(float fProfileValue,int nProfileNo = -1);
private slots:
    void onBtnReset();
    void onBtnConfigure();
    void onBtnBeginEnd();
    void onBtnStopPlay();
    void onBtnNext();
    void onBtnDirectValue();

    void onTimerOneProfile();
    void onTimerVirtualProfile();
    void onCurrentIndexChanged_ProfileType(int);

};

#endif // LMC_FORM_FUNCTION_PROFILE_H
