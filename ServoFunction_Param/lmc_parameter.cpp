#include "lmc_parameter.h"
#include "lmc_servo_testbench_defines.h"

LMC_Parameter::LMC_Parameter()
{
    ucType = PARAM_TYPE_CP;
    usNo = 000;
    ucVarType = VAR_TYPE_USHORT;
    usVarNo = 0;
    ucLevel = 0;

    strName = QString("Unnamed");
    strDescription = QString("");
    strUnit = QString("");
    strClass = QString("");

    strUserComment = QString("");
    strLog = QString("");
}

LMC_Parameter::LMC_Parameter(const LMC_Parameter &clone):LMC_Parameter()
{
    ucType = clone.ucType;
    usNo = clone.usNo;
    ucVarType = clone.ucVarType;
    usVarNo = clone.usVarNo;
    ucLevel = clone.ucLevel;

    strName = clone.strName;
    strDescription = clone.strDescription;
    strUnit = clone.strUnit;
    strClass = clone.strClass;

    strUserComment = clone.strUserComment;
    strLog = clone.strLog;

    strValue = clone.strValue;
    strValueDefault = clone.strValueDefault;
    strValueMax = clone.strValueMax;
    strValueMin = clone.strValueMin;
}

void LMC_Parameter::operator=(const LMC_Parameter &clone)
{
    ucType = clone.ucType;
    usNo = clone.usNo;
    ucVarType = clone.ucVarType;
    usVarNo = clone.usVarNo;
    ucLevel = clone.ucLevel;

    strName = clone.strName;
    strDescription = clone.strDescription;
    strUnit = clone.strUnit;
    strClass = clone.strClass;

    strUserComment = clone.strUserComment;
    strLog = clone.strLog;

    strValue = clone.strValue;
    strValueDefault = clone.strValueDefault;
    strValueMax = clone.strValueMax;
    strValueMin = clone.strValueMin;
}

LMC_Parameter::~LMC_Parameter()
{

}

bool LMC_Parameter::setFieldData(PARAMETER_FIELD fieldID, const QVariant &value, int role)
{
    bool bResult = false;
    if(fieldID == PARAM_FIELD_TYPE){
        if(role == Qt::EditRole){
             int unResult = value.toInt(&bResult);
            if(bResult == true
                    && (
                        unResult== PARAM_TYPE_CP
                        || unResult== PARAM_TYPE_PA
                        || unResult== PARAM_TYPE_ST
                        || unResult== PARAM_TYPE_DP
                        || unResult== PARAM_TYPE_USER
                        )
                    ){
                ucType = unResult;
                bResult = true;
            }
            else{
                ucType = PARAM_TYPE_INVALID;
                bResult = false;
            }
            return bResult;
        }
        else if(role == Qt::DisplayRole){
            int nResult = getFieldContents(fieldID).indexOf(value.toString());
            if(nResult < 0) ucType = PARAM_TYPE_INVALID;
            else ucType = nResult;
            return true;
        }
    }
    else if(fieldID == PARAM_FIELD_VAR_TYPE){
        if(role == Qt::EditRole){
            int nResult = value.toInt(&bResult);
            if(bResult == true && (nResult >= VAR_TYPE_SChar && nResult <=VAR_TYPE_DOUBLE)){
                ucVarType = nResult;
                bResult = true;
            }
            else{
                ucVarType = VAR_TYPE_INVALID;
                bResult = false;
            }
            return bResult;
        }
        else if(role == Qt::DisplayRole){
            int nResult = getFieldContents(fieldID).indexOf(value.toString());
            if(nResult < 0) ucVarType = VAR_TYPE_INVALID;
            else ucVarType = nResult;
            return true;
        }
    }
    else if(fieldID == PARAM_FIELD_NO ){
        unsigned int unResult = value.toUInt(&bResult);
        if(bResult == true && unResult <=1000){
            usNo = unResult;
            bResult = true;
        }
        else{
            usNo = 0;
            bResult = false;
        }
        return bResult;
    }
    else if(fieldID == PARAM_FIELD_NAME ){
        strName  = value.toString();
        return true;
    }
    else if(fieldID == PARAM_FIELD_VAR_NO ){
        unsigned int unResult = value.toUInt(&bResult);
        if(bResult == true && unResult <=1000){
            usVarNo = unResult;
            bResult = true;
        }
        else{
            usVarNo = 0;
            bResult = false;
        }
        return bResult;
    }
    else if(fieldID == PARAM_FIELD_LEVEL ){
        int unResult = value.toUInt(&bResult);
        if(bResult == true && (unResult >= 0 && unResult <=255)){
            ucLevel = unResult;
            bResult = true;
        }
        else{
            ucLevel = 0;
            bResult = false;
        }
        return bResult;
    }
    else if(fieldID == PARAM_FIELD_UNIT ){
        strUnit  = value.toString();
        return true;
    }
    else if(fieldID == PARAM_FIELD_CLASS ){
        strClass  = value.toString();
        return true;
    }
    else if(fieldID == PARAM_FIELD_DESCRIPTION ){
        strDescription  = value.toString();
        return true;
    }
    else if(fieldID == PARAM_FIELD_USER_COMMENT ){
        strUserComment  = value.toString();
        return true;
    }
    else if(fieldID == PARAM_FIELD_Log){
        strLog  = value.toString();
        return true;
    }
    else if(fieldID == PARAM_FIELD_VALUE ){
        strValue  = value.toString();
        return true;
    }
    else if(fieldID == PARAM_FIELD_VALUE_DEFAULT ){
        strValueDefault  = value.toString();
        return true;
    }
    else if(fieldID == PARAM_FIELD_VALUE_MAX ){
        strValueMax  = value.toString();
        return true;
    }
    else if(fieldID == PARAM_FIELD_VALUE_MIN ){
        strValueMin  = value.toString();
        return true;
    }
    else return false;
    return bResult;
}

QVariant LMC_Parameter::getFieldData(PARAMETER_FIELD fieldID, int role) const
{
    if(role == Qt::DisplayRole){
        if(fieldID == PARAM_FIELD_TYPE){
            return getFieldContents(fieldID).at(ucType);
        }
        else if(fieldID == PARAM_FIELD_NO){
            return QString(tr("%1")).arg(usNo);
        }
        else if(fieldID == PARAM_FIELD_VAR_TYPE){
            return getFieldContents(fieldID).at(ucVarType);
        }
        else if(fieldID == PARAM_FIELD_VAR_NO){
            return QString(tr("%1")).arg(usVarNo);
        }
        else if(fieldID == PARAM_FIELD_NAME){
            return strName;
        }
        else if(fieldID == PARAM_FIELD_UNIT){
            return strUnit;
        }
        else if(fieldID == PARAM_FIELD_CLASS){
            return strClass;
        }
        else if(fieldID == PARAM_FIELD_LEVEL){
            return QString(tr("%1")).arg(ucLevel);
        }
        else if(fieldID == PARAM_FIELD_DESCRIPTION){
            return strDescription;
        }
        else if(fieldID == PARAM_FIELD_VALUE_MIN){
            return strValueMin;
        }
        else if(fieldID == PARAM_FIELD_VALUE_MAX){
            return strValueMax;
        }
        else if(fieldID == PARAM_FIELD_VALUE_DEFAULT){
            return strValueDefault;
        }
        else if(fieldID == PARAM_FIELD_VALUE){
            return strValue;
        }
        else if(fieldID == PARAM_FIELD_USER_COMMENT){
            return strUserComment;
        }
        else if(fieldID == PARAM_FIELD_Log){
            return strLog;
        }
        else{
            return QString(tr("Undefined: Error"));
        }
    }
    else if(role == Qt::EditRole){
        if(fieldID == PARAM_FIELD_TYPE){
            return ((uint)ucType);
        }
        else if(fieldID == PARAM_FIELD_NO){
            return (uint)usNo;
        }
        else if(fieldID == PARAM_FIELD_VAR_TYPE){
            return ((uint)ucVarType);
        }
        else if(fieldID == PARAM_FIELD_VAR_NO){
            return (uint)usVarNo;
        }
        else if(fieldID == PARAM_FIELD_NAME){
            return strName;
        }
        else if(fieldID == PARAM_FIELD_UNIT){
            return strUnit;
        }
        else if(fieldID == PARAM_FIELD_CLASS){
            return strClass;
        }
        else if(fieldID == PARAM_FIELD_LEVEL){
            return ((int)ucLevel);
        }
        else if(fieldID == PARAM_FIELD_DESCRIPTION){
            return strDescription;
        }
        else if(fieldID == PARAM_FIELD_VALUE_MIN){
            return strValueMin;
        }
        else if(fieldID == PARAM_FIELD_VALUE_MAX){
            return strValueMax;
        }
        else if(fieldID == PARAM_FIELD_VALUE_DEFAULT){
            return strValueDefault;
        }
        else if(fieldID == PARAM_FIELD_VALUE){
            return strValue;
        }
        else if(fieldID == PARAM_FIELD_USER_COMMENT){
            return strUserComment;
        }
        else if(fieldID == PARAM_FIELD_Log){
            return strLog;
        }
        else{
            return QString(tr("Undefined: Error"));
        }
    }
    return QVariant();
}

QStringList LMC_Parameter::getFieldContents(PARAMETER_FIELD fieldID)
{
    if(fieldID == PARAM_FIELD_TYPE){
        return QStringList()
                <<QString(tr("CP"))
               <<QString(tr("PA"))
              <<QString(tr("ST"))
             <<QString(tr("DP"))
            <<QString(tr("XX"));
    }
    else if(fieldID == PARAM_FIELD_VAR_TYPE){
        return QStringList()
            <<QString(tr("Signed Char"))
            <<QString(tr("Unsigned Char"))
            <<QString(tr("Signed Short"))
            <<QString(tr("Unsigned Short"))
            <<QString(tr("Signed Long"))
            <<QString(tr("Unsigned Long"))
            <<QString(tr("Float32"))
            <<QString(tr("Double64"));
    }
    else{
        return QStringList();
    }
}

uchar LMC_Parameter::getFieldCount()
{
    return (unsigned char)PARAMETER_FIELD::PARAM_FIELD_UNKNOWN;
}

PARAMETER_FIELD LMC_Parameter::getFieldID_ByName(const QString &strField)
{
    for(int nField = 0;nField<getFieldCount();nField++){
        if(getFieldName((PARAMETER_FIELD)nField) == strField) return (PARAMETER_FIELD)nField;
    }
    return PARAM_FIELD_UNKNOWN;
}

QString LMC_Parameter::getFieldName(PARAMETER_FIELD fieldID)
{
    if(fieldID == PARAM_FIELD_TYPE){
        return QString(tr("Type"));
    }
    else if(fieldID == PARAM_FIELD_NO){
        return QString(tr("No"));
    }
    else if(fieldID == PARAM_FIELD_VAR_TYPE){
        return QString(tr("Var_Type"));
    }
    else if(fieldID == PARAM_FIELD_VAR_NO){
        return QString(tr("Var_No"));
    }
    else if(fieldID == PARAM_FIELD_NAME){
        return QString(tr("Name"));
    }
    else if(fieldID == PARAM_FIELD_UNIT){
        return QString(tr("Unit"));
    }
    else if(fieldID == PARAM_FIELD_CLASS){
        return QString(tr("Class"));
    }
    else if(fieldID == PARAM_FIELD_LEVEL){
        return QString(tr("Level"));
    }
    else if(fieldID == PARAM_FIELD_DESCRIPTION){
        return QString(tr("Description"));
    }
    else if(fieldID == PARAM_FIELD_VALUE_MIN){
        return QString(tr("Min"));
    }
    else if(fieldID == PARAM_FIELD_VALUE_MAX){
        return QString(tr("Max"));
    }
    else if(fieldID == PARAM_FIELD_VALUE_DEFAULT){
        return QString(tr("Default"));
    }
    else if(fieldID == PARAM_FIELD_VALUE){
        return QString(tr("Value"));
    }
    else if(fieldID == PARAM_FIELD_USER_COMMENT){
        return QString(tr("Comment"));
    }
    else if(fieldID == PARAM_FIELD_Log){
        return QString(tr("Log"));
    }
    else{
        return QString(tr("Undefined"));
    }    
}

