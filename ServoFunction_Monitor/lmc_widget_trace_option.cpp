#include "lmc_widget_trace_option.h"
#include "combo_colorselect.h"

LMC_Widget_Trace_Option::LMC_Widget_Trace_Option(const TRACE_OPTION &clone)
{
    comboVarType = new QComboBox(this);

    comboVarType->addItem(LMC_VarType2String(VAR_TYPE_SChar),VAR_TYPE_SChar);
    comboVarType->addItem(LMC_VarType2String(VAR_TYPE_UChar),VAR_TYPE_UChar);
    comboVarType->addItem(LMC_VarType2String(VAR_TYPE_SHORT),VAR_TYPE_SHORT);
    comboVarType->addItem(LMC_VarType2String(VAR_TYPE_USHORT),VAR_TYPE_USHORT);
    comboVarType->addItem(LMC_VarType2String(VAR_TYPE_LONG),VAR_TYPE_LONG);
    comboVarType->addItem(LMC_VarType2String(VAR_TYPE_ULONG),VAR_TYPE_ULONG);
    comboVarType->addItem(LMC_VarType2String(VAR_TYPE_FLOAT),VAR_TYPE_FLOAT);
    comboVarType->addItem(LMC_VarType2String(VAR_TYPE_DOUBLE),VAR_TYPE_DOUBLE);
    comboVarType->addItem(LMC_VarType2String(VAR_TYPE_LONGLONG),VAR_TYPE_LONGLONG);
    comboVarType->addItem(LMC_VarType2String(VAR_TYPE_ULONGLONG),VAR_TYPE_ULONGLONG);

    comboVarType->setMaxVisibleItems(comboVarType->count());

    comboVariable = new QComboBox(this);

    for(int nTemp = 0;nTemp < TRACE_COUNT;nTemp++){
        comboVariable->addItem(LMC_MonitorVar2String(nTemp),nTemp);
    }

    comboVariable->setMaxVisibleItems(comboVariable->count());

    comboVarColor = new Combo_ColorSelect();

    checkView = new QCheckBox(tr("View"),this);
    checkView->setChecked(true);

    spinAmplitude = new QDoubleSpinBox(this);
    spinAmplitude->setRange(-100000,100000);
    spinAmplitude->setValue(1);
    spinAmplitude->setSingleStep(1);
    spinAmplitude->setDecimals(3);
    spinAmplitude->setPrefix(tr("X "));

    spinOffset = new QDoubleSpinBox(this);
    spinOffset->setRange(-1000000,1000000);
    spinOffset->setValue(0);
    spinOffset->setSingleStep(1);
    spinOffset->setDecimals(3);
    spinOffset->setPrefix(tr("& "));

    editComment = new QLineEdit(this);
    connect(editComment,SIGNAL(textChanged(QString)),this,SLOT(onComment_Changed()));
    editComment->setPlaceholderText("Please Type your Comment");

//
    check_DSP_AVG_ALL =  new QCheckBox(tr("AVR"),this);
    txt_DSP_AVR_ALL = new QLineEdit(this);
    txt_DSP_AVR_ALL->setReadOnly(true);

    check_DSP_SqrAVG_ALL =  new QCheckBox(tr("RMS"),this);
    txt_DSP_SqrAVR_ALL = new QLineEdit(this);
    txt_DSP_SqrAVR_ALL->setReadOnly(true);

    check_DSP_MIN_ALL =  new QCheckBox(tr("MIN"),this);
    txt_DSP_MIN_ALL = new QLineEdit(this);
    txt_DSP_MIN_ALL->setReadOnly(true);

    check_DSP_MAX_ALL =  new QCheckBox(tr("MAX"),this);
    txt_DSP_MAX_ALL = new QLineEdit(this);
    txt_DSP_MAX_ALL->setReadOnly(true);

    check_DSP_DIST_ALL =  new QCheckBox(tr("DIST"),this);
    txt_DSP_DIST_ALL = new QLineEdit(this);
    txt_DSP_DIST_ALL->setReadOnly(true);

    check_DSP_AVG_LOCAL =  new QCheckBox(tr("AVR_LOC"),this);
    txt_DSP_AVR_LOCAL = new QLineEdit(this);
    txt_DSP_AVR_LOCAL->setReadOnly(true);

    check_DSP_SqrAVG_LOCAL =  new QCheckBox(tr("RMS_LOC"),this);
    txt_DSP_SqrAVR_LOCAL = new QLineEdit(this);
    txt_DSP_SqrAVR_LOCAL->setReadOnly(true);

    check_DSP_MIN_LOCAL =  new QCheckBox(tr("MIN_LOC"),this);
    txt_DSP_MIN_LOCAL = new QLineEdit(this);
    txt_DSP_MIN_LOCAL->setReadOnly(true);

    check_DSP_MAX_LOCAL =  new QCheckBox(tr("MAX_LOC"),this);
    txt_DSP_MAX_LOCAL = new QLineEdit(this);
    txt_DSP_MAX_LOCAL->setReadOnly(true);

    check_DSP_DIST_LOCAL =  new QCheckBox(tr("DIST_LOC"),this);
    txt_DSP_DIST_LOCAL = new QLineEdit(this);
    txt_DSP_DIST_LOCAL->setReadOnly(true);

//
    QVBoxLayout *layout_VA = new QVBoxLayout;
        layout_VA->addWidget(comboVariable);
        layout_VA->addWidget(comboVarType);
        layout_VA->addWidget(editComment);
        layout_VA->addWidget(comboVarColor);
        layout_VA->addWidget(checkView);
        layout_VA->addWidget(spinAmplitude);
        layout_VA->addWidget(spinOffset);

        widget_DSP = new QWidget(this);
        QVBoxLayout *layout_VDSP = new QVBoxLayout;

        layout_VDSP->addWidget(check_DSP_AVG_ALL);
        layout_VDSP->addWidget(txt_DSP_AVR_ALL);
        layout_VDSP->addWidget(check_DSP_SqrAVG_ALL);
        layout_VDSP->addWidget(txt_DSP_SqrAVR_ALL);
        layout_VDSP->addWidget(check_DSP_MIN_ALL);
        layout_VDSP->addWidget(txt_DSP_MIN_ALL);
        layout_VDSP->addWidget(check_DSP_MAX_ALL);
        layout_VDSP->addWidget(txt_DSP_MAX_ALL);
        layout_VDSP->addWidget(check_DSP_DIST_ALL);
        layout_VDSP->addWidget(txt_DSP_DIST_ALL);

        layout_VDSP->addWidget(check_DSP_AVG_LOCAL);
        layout_VDSP->addWidget(txt_DSP_AVR_LOCAL);
        layout_VDSP->addWidget(check_DSP_SqrAVG_LOCAL);
        layout_VDSP->addWidget(txt_DSP_SqrAVR_LOCAL);
        layout_VDSP->addWidget(check_DSP_MIN_LOCAL);
        layout_VDSP->addWidget(txt_DSP_MIN_LOCAL);
        layout_VDSP->addWidget(check_DSP_MAX_LOCAL);
        layout_VDSP->addWidget(txt_DSP_MAX_LOCAL);
        layout_VDSP->addWidget(check_DSP_DIST_LOCAL);
        layout_VDSP->addWidget(txt_DSP_DIST_LOCAL);

        widget_DSP->setLayout(layout_VDSP);

        layout_VA->addWidget(widget_DSP);
        layout_VA->setMargin(2);

        setLayout(layout_VA);

        setTraceOption(clone);
        updateTraceOption();

        connect(comboVariable,SIGNAL(currentIndexChanged(int)),this,SLOT(onTraceVariableChanged(int)));
        connect(comboVarColor,SIGNAL(currentIndexChanged(int)),this,SLOT(onTraceVarColorChanged(int)));
        connect(comboVarType,SIGNAL(currentIndexChanged(int)),this,SLOT(onTraceVarTypeChanged(int)));
        connect(spinAmplitude,SIGNAL(valueChanged(double)),this,SLOT(onSpinAmpitude(double)));
        connect(spinOffset,SIGNAL(valueChanged(double)),this,SLOT(onSpinOffset(double)));
        connect(checkView,SIGNAL(stateChanged(int)),this,SLOT(onCheckViewChanged(int)));

        setMaximumSize(120,1000);
}

bool LMC_Widget_Trace_Option::setTraceOption(TRACE_OPTION clone)
{
    bool bReturn = true;
    bool bResult = true;
    bResult = false;
    int nItem = 0;
    for(nItem = 0;nItem < comboVariable->count();nItem++){
        if(comboVariable->itemData(nItem).toInt() == clone.ucTraceID){
            bResult = true;
            comboVariable->setCurrentIndex(nItem); break;
        }
    }
    if(bResult == false){
        comboVariable->setCurrentIndex(0);
        bReturn = false;
    }

    bResult = false;
    for(nItem = 0;nItem < comboVarType->count();nItem++){
        if(comboVarType->itemData(nItem).toInt() == clone.ucTraceVarType){
            bResult = true;
            comboVarType->setCurrentIndex(nItem);
            break;
        }
    }
    if(bResult == false){
        comboVarType->setCurrentIndex(0);
        bReturn = false;
    }

    comboVarColor->setColorId(clone.ucTraceColor);
    checkView->setChecked(clone.bView);
    spinAmplitude->setValue(clone.dAmplitude);
    spinOffset->setValue(clone.dOffset);

    editComment->setText(clone.strComment);

    return bReturn;
}

void LMC_Widget_Trace_Option::setDSP_View(bool bIsShow)
{
    if(bIsShow)
    {
        setMaximumSize(120,1000);
        widget_DSP->show();
    }
    else
    {
        setMaximumSize(120,400);
        widget_DSP->hide();
    }
}

TRACE_OPTION LMC_Widget_Trace_Option::getTraceOption()
{
    return traceOption;
}

void LMC_Widget_Trace_Option::onSpinAmpitude(double /*dAmplitude*/)
{
    updateTraceOption();
    emit msgTraceOptionChanged_AmpOffset(this/*,traceOption.dAmplitude,traceOption.dOffset*/);
}

void LMC_Widget_Trace_Option::onSpinOffset(double /*dOffset*/)
{
    updateTraceOption();
    emit msgTraceOptionChanged_AmpOffset(this/*,traceOption.dAmplitude,traceOption.dOffset*/);
}


void LMC_Widget_Trace_Option::onCheckViewChanged(int /*nState*/)
{
    updateTraceOption();
    emit msgTraceViewChanged(this,traceOption.bView);
}

void LMC_Widget_Trace_Option::onTraceVariableChanged(int nIndex)
{
    if( comboVariable->itemData(nIndex) != traceOption.ucTraceID ){
    }
    updateTraceOption();
    emit msgTraceOptionChanged_Variable_VarType(this);
    comboVarColor->setColorId(nIndex);
    if(nIndex == TRACE_Speed
            || nIndex == TRACE_Speed_Target
            || nIndex == TRACE_Torque
            || nIndex == TRACE_Torque_Target
            || nIndex == TRACE_I_D
            || nIndex == TRACE_I_Q
            )
    {
        comboVarType->setCurrentIndex(VAR_TYPE_LONG);
    }
    else if(nIndex == TRACE_SIN)
    {
        comboVarType->setCurrentIndex(VAR_TYPE_FLOAT);
    }
    else
    {
        comboVarType->setCurrentIndex(VAR_TYPE_SHORT);
    }
    emit msgTraceOptionChanged_VarColor(this);
}

void LMC_Widget_Trace_Option::onTraceVarColorChanged(int)
{
    updateTraceOption();
    emit msgTraceOptionChanged_VarColor(this);
}
void LMC_Widget_Trace_Option::onComment_Changed()
{
    updateTraceOption();
    emit msgTraceOptionChanged_Variable_VarType(this);
}

void LMC_Widget_Trace_Option::onTraceVarTypeChanged(int /*nIndex*/)
{
    int nCurrent = comboVarType->currentIndex();
    if( comboVarType->itemData(nCurrent) != traceOption.ucTraceVarType ){
        updateTraceOption();
        emit msgTraceOptionChanged_Variable_VarType(this);
    }
}

TRACE_OPTION LMC_Widget_Trace_Option::updateTraceOption()
{
    traceOption.ucTraceID = comboVariable->currentData().toInt();
    traceOption.ucTraceVarType = comboVarType->currentData().toInt();
    traceOption.bView = checkView->isChecked();
    traceOption.dAmplitude = spinAmplitude->value();
    traceOption.ucTraceColor = comboVarColor->currentIndex();
    traceOption.dOffset = spinOffset->value();
    traceOption.strComment = editComment->text();
    return traceOption;
}

void LMC_Widget_Trace_Option::updateOption()
{
    onTraceVariableChanged(comboVariable->currentIndex());
}

