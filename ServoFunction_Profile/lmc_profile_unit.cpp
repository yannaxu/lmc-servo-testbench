#include "lmc_profile_unit.h"

LMC_Profile_Unit::LMC_Profile_Unit()
{
}

QString LMC_Profile_Unit::getFieldContent(int nCol) const
{
   if(nCol == 0) return strTimeStart;
   else if(nCol == 1) return strTimeSpan;
   else if(nCol == 2) return strValue;
   else if(nCol == 3) return strComment;
   else return QString("");
}

bool LMC_Profile_Unit::setFieldContent(int nCol, const QString &strContent)
{
    if(nCol >= PROFILE_UNIT_FIELD_TIMESTART && nCol <= PROFILE_UNIT_FIELD_COMMENT){
        if(getFieldContent(nCol) == strContent) return false;
    }
    if(nCol == 0) strTimeStart = strContent;
    else if(nCol == 1) strTimeSpan = strContent;
    else if(nCol == 2) strValue = strContent;
    else if(nCol == 3) strComment = strContent;
    else return false;
    return true;
}

void LMC_Profile_Unit::operator=(const LMC_Profile_Unit &other)
{
    strTimeStart = other.getFieldContent(PROFILE_UNIT_FIELD_TIMESTART);
    strTimeSpan = other.getFieldContent(PROFILE_UNIT_FIELD_TIMESPAN);
    strValue = other.getFieldContent(PROFILE_UNIT_FIELD_VALUE);
    strComment = other.getFieldContent(PROFILE_UNIT_FIELD_COMMENT);
}

QString LMC_Profile_Unit::getFieldName(int nField)
{
   if(nField == 0) return QString("T start");
   else if(nField == 1) return QString("T span");
   else if(nField == 2) return QString("Value");
   else if(nField == 3) return QString("Comment");
   else return QString("");
}
