#ifndef LMC_PARAMETER_H
#define LMC_PARAMETER_H

#include <QObject>
#include <qglobal.h>
#include <QString>
#include <QVariant>


#define PARAM_ALARM_NO            0x00
#define PARAM_ALARM_ERROR         0x04

////
enum PARAMETER_FIELD{
    PARAM_FIELD_TYPE = 0,
    PARAM_FIELD_NO,
    PARAM_FIELD_VAR_TYPE,
    PARAM_FIELD_VAR_NO,
    PARAM_FIELD_NAME,
    PARAM_FIELD_DESCRIPTION,
    PARAM_FIELD_UNIT,
    PARAM_FIELD_CLASS,
    PARAM_FIELD_LEVEL,
    PARAM_FIELD_VALUE_MIN,
    PARAM_FIELD_VALUE_MAX,
    PARAM_FIELD_VALUE_DEFAULT,
    PARAM_FIELD_VALUE,
    PARAM_FIELD_USER_COMMENT,
    PARAM_FIELD_Log,
    PARAM_FIELD_UNKNOWN
};

class LMC_Parameter:public QObject
{
    Q_OBJECT
public:
    LMC_Parameter();
    LMC_Parameter(const LMC_Parameter& clone);
    void operator=(const LMC_Parameter& clone);
    ~LMC_Parameter();
    bool setFieldData(PARAMETER_FIELD fieldID, const QVariant &value, int role = Qt::DisplayRole);
    QVariant getFieldData(PARAMETER_FIELD fieldID,int role = Qt::DisplayRole) const;

    uchar ucType;
    ushort usNo;
    uchar ucVarType;
    ushort usVarNo;
    uchar ucLevel;

    QString strName;
    QString strUnit;
    QString strDescription;
    QString strClass;


    QString strUserComment;
    QString strLog;

    QString strValue;
    QString strValueDefault;
    QString strValueMax;
    QString strValueMin;
public:
    static QStringList getFieldContents(PARAMETER_FIELD fieldID);
    static uchar getFieldCount();
    static PARAMETER_FIELD getFieldID_ByName(const QString& strField);
    static QString getFieldName(PARAMETER_FIELD fieldID);
};

#endif // LMC_PARAMETER_H
