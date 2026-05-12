#ifndef LMC_PROFILE_UNIT_H
#define LMC_PROFILE_UNIT_H

#include <QString>

#define PROFILE_UNIT_FIELD_TIMESTART    0
#define PROFILE_UNIT_FIELD_TIMESPAN     1
#define PROFILE_UNIT_FIELD_VALUE        2
#define PROFILE_UNIT_FIELD_COMMENT      3

class LMC_Profile_Unit
{
public:
    LMC_Profile_Unit();
public:
    QString strTimeStart;
    QString strTimeSpan;
    QString strValue;
    QString strComment;

    QString getFieldContent(int nCol) const;
    bool setFieldContent(int nCol,const QString& strContent);
    void operator=(const LMC_Profile_Unit &other);
    static int getFieldCount(){return 4;}
    static QString getFieldName(int nField);
};

#endif // LMC_PROFILE_UNIT_H
