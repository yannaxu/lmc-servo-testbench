#ifndef LMC_SERVO_TESTBENCH_DEFINES_C
#define LMC_SERVO_TESTBENCH_DEFINES_C
#endif

#include "lmc_servo_testbench_defines.h"

const unsigned long Table_BaudRate[5] =
{
    9600,19200,38400,57600,115200,
};

short make_Double_Short(double dPara,unsigned char *pResult){
    short sRet;
    if(dPara>0x7FFF){
        sRet  = 0x7FFF;
        *pResult=1;
    }
    else if(dPara<=-32768){
        sRet =-32768;
        *pResult=2;
    }
    else{
        sRet = dPara;
        *pResult = 0;
    }
    return sRet;
}

unsigned char sizeOfVarType(unsigned char ucVariableType)
{
    unsigned char ucRet = 0;
    switch(ucVariableType){
    case VAR_TYPE_SChar:
        ucRet = 1;
        break;
    case VAR_TYPE_UChar:
        ucRet = 1;
        break;
    case VAR_TYPE_SHORT:
        ucRet = 2;
        break;
    case VAR_TYPE_USHORT:
        ucRet = 2;
        break;
    case VAR_TYPE_LONG:
        ucRet = 4;
        break;
    case VAR_TYPE_ULONG:
        ucRet = 4;
        break;
    case VAR_TYPE_FLOAT:
        ucRet = 4;
        break;
    case VAR_TYPE_DOUBLE:
        ucRet = 8;
        break;
    default:
        ucRet = 0;
    }
    return ucRet;
    /*
    switch(ucVariableType){
    case VAR_TYPE_SChar:
        return sizeof(signed char);
        break;
    case VAR_TYPE_UChar:
        return sizeof(unsigned char);
        break;
    case VAR_TYPE_SHORT:
        return sizeof(short);
        break;
    case VAR_TYPE_USHORT:
        return sizeof(unsigned short);
        break;
    case VAR_TYPE_LONG:
        return sizeof(long);
        break;
    case VAR_TYPE_ULONG:
        return sizeof(unsigned long);
        break;
    case VAR_TYPE_FLOAT:
        return sizeof(float);
        break;
    case VAR_TYPE_DOUBLE:
        return sizeof(double);
        break;
    default:
        return 0;
    }
    */
}


QString LMC_Var2String(const void *ptrSource, unsigned char ucVarType)
{
    QString strRet;
    if(ucVarType == VAR_TYPE_SChar){
        signed char cValue = *((signed char *)ptrSource);
        int nTemp = cValue;
        strRet = QString("%1").arg(nTemp);
    }
    else if(ucVarType == VAR_TYPE_UChar){
        unsigned char ucValue = *((unsigned char *)ptrSource);
        int nTemp = ucValue;
        strRet = QString("%1").arg(nTemp);
    }
    else if(ucVarType == VAR_TYPE_SHORT){
        signed short sValue = *((signed short *)ptrSource);
        int nTemp = sValue;
        strRet = QString("%1").arg(nTemp);
    }
    else if(ucVarType == VAR_TYPE_USHORT){
        unsigned short usValue = *((unsigned short *)ptrSource);
        int nTemp = usValue;
        strRet = QString("%1").arg(nTemp);
    }
    else if(ucVarType == VAR_TYPE_LONG){
        signed long lValue = *((signed long *)ptrSource);
        strRet = QString("%1").arg(lValue);
    }
    else if(ucVarType == VAR_TYPE_ULONG){
        unsigned long ulValue = *((unsigned long*)ptrSource);
        strRet = QString("%1").arg(ulValue);
    }
    else if(ucVarType == VAR_TYPE_FLOAT){
        float fValue = *((float *)ptrSource);
        strRet = QString("%1").arg((double)fValue);
    }
    else if(ucVarType == VAR_TYPE_DOUBLE){
        double dValue = *((double *)ptrSource);
        strRet = QString("%1").arg(dValue);
    }
    else if(ucVarType == VAR_TYPE_LONGLONG){
        signed long long llValue = *((signed long long *)ptrSource);
        if(llValue < 0)
        {
           strRet = "-";
           llValue = -llValue;
        }
        strRet.append(QString("%1").arg((unsigned long long)llValue));
    }
    else if(ucVarType == VAR_TYPE_ULONGLONG){
        unsigned long long ullValue = *((unsigned long long *)ptrSource);
        strRet = QString("%1").arg(ullValue);
    }
    return strRet;
}

QString LMC_Var2StringHEX(const void *ptrSource, unsigned char ucVarType)
{
    QString strRet;
    if(ucVarType == VAR_TYPE_SChar || ucVarType == VAR_TYPE_UChar){
        unsigned char ucValue = *((unsigned char *)ptrSource);
        int nTemp = ucValue;
        strRet = QString("%1").arg(nTemp,2,16,QChar('0'));
    }
    else if(ucVarType == VAR_TYPE_SHORT || ucVarType == VAR_TYPE_USHORT){
        unsigned short usValue = *((unsigned short *)ptrSource);
        int nTemp = usValue;
        strRet = QString("%1").arg(nTemp,4,16,QChar('0'));
    }
    else if(ucVarType == VAR_TYPE_FLOAT || ucVarType == VAR_TYPE_LONG || ucVarType == VAR_TYPE_ULONG){
        unsigned long ulValue = *((unsigned long*)ptrSource);
        strRet = QString("%1").arg(ulValue,8,16,QChar('0'));
    }
    else if(ucVarType == VAR_TYPE_DOUBLE || ucVarType == VAR_TYPE_LONGLONG || ucVarType == VAR_TYPE_ULONGLONG){
        unsigned long long ullValue = *((unsigned long long *)ptrSource);
        strRet = QString("%1").arg(ullValue,16,16,QChar('0'));
    }
    return strRet.toUpper();
}

float LMC_Var2Float(const void *ptrSource, unsigned char ucVarType)
{
    if(ucVarType == VAR_TYPE_SChar){
        signed char cValue = *((signed char *)ptrSource);
        int nTemp = cValue;
        return (float)nTemp;
    }
    else if(ucVarType == VAR_TYPE_UChar){
        unsigned char ucValue = *((unsigned char *)ptrSource);
        int nTemp = ucValue;
        return (float)nTemp;
    }
    else if(ucVarType == VAR_TYPE_SHORT){
        signed short sValue = *((signed short *)ptrSource);
        int nTemp = sValue;
        return (float)nTemp;
    }
    else if(ucVarType == VAR_TYPE_USHORT){
        unsigned short usValue = *((unsigned short *)ptrSource);
        int nTemp = usValue;
        return (float)nTemp;
    }
    else if(ucVarType == VAR_TYPE_LONG){
        signed long lValue = *((signed long *)ptrSource);
        return (float)lValue;
    }
    else if(ucVarType == VAR_TYPE_ULONG){
        unsigned long ulValue = *((unsigned long *)ptrSource);
        return (float)ulValue;
    }
    else if(ucVarType == VAR_TYPE_FLOAT){
        float fValue = *((float *)ptrSource);
        return fValue;
    }
    else if(ucVarType == VAR_TYPE_DOUBLE){
        double dValue = *((double *)ptrSource);
        return (float)dValue;
    }
    else if(ucVarType == VAR_TYPE_LONGLONG){
        signed long long llValue = *((signed long long *)ptrSource);
        return (float)llValue;
    }
    else if(ucVarType == VAR_TYPE_ULONGLONG){
        unsigned long long ullValue = *((unsigned long long *)ptrSource);
        return (float)ullValue;
    }
    return 0.0f;
}

QString LMC_VarType2String(unsigned char ucVarType)
{
    QString strRet;
    if(ucVarType == VAR_TYPE_SChar){
        strRet = QString("Char");
    }
    else if(ucVarType == VAR_TYPE_UChar){
        strRet = QString("UChar");
    }
    else if(ucVarType == VAR_TYPE_SHORT){
        strRet = QString("Short");
    }
    else if(ucVarType == VAR_TYPE_USHORT){
        strRet = QString("UShort");
    }
    else if(ucVarType == VAR_TYPE_LONG){
        strRet = QString("Long");
    }
    else if(ucVarType == VAR_TYPE_ULONG){
        strRet = QString("ULong");
    }
    else if(ucVarType == VAR_TYPE_FLOAT){
        strRet = QString("Float32");
    }
    else if(ucVarType == VAR_TYPE_DOUBLE){
        strRet = QString("Double64");
    }
    else if(ucVarType == VAR_TYPE_LONGLONG){
        strRet = QString("Int64");
    }
    else if(ucVarType == VAR_TYPE_ULONGLONG){
        strRet = QString("Uint64");
    }
    return strRet;
}

QString LMC_MonitorVar2String(uchar traceVariable)
{
    QString strRet;
    if(traceVariable == TRACE_I_Alpha){
        strRet = QString("I_Alpha");
    }
    else if(traceVariable == TRACE_I_Beta){
        strRet = QString("I_Beta");
    }
    else if(traceVariable == TRACE_I_D){
        strRet = QString("I_D");
    }
    else if(traceVariable == TRACE_I_Q){
        strRet = QString("I_Q");
    }
    else if(traceVariable == TRACE_I_U){
        strRet = QString("I_U");
    }
    else if(traceVariable == TRACE_I_V){
        strRet = QString("I_V");
    }
    else if(traceVariable == TRACE_I_W){
        strRet = QString("I_W");
    }

    else if(traceVariable == TRACE_V_Alpha){
        strRet = QString("V_Alpha");
    }
    else if(traceVariable == TRACE_V_Beta){
        strRet = QString("V_Beta");
    }
    else if(traceVariable == TRACE_V_D){
        strRet = QString("V_D");
    }
    else if(traceVariable == TRACE_V_Q){
        strRet = QString("V_Q");
    }
    else if(traceVariable == TRACE_V_U){
        strRet = QString("V_U");
    }
    else if(traceVariable == TRACE_V_V){
        strRet = QString("V_V");
    }
    else if(traceVariable == TRACE_V_W){
        strRet = QString("V_W");
    }

    else if(traceVariable == TRACE_Position){
        strRet = QString("Pos");
    }
    else if(traceVariable == TRACE_Position_Target){
        strRet = QString("Pos*");
    }
    else if(traceVariable == TRACE_Speed){
        strRet = QString("Speed");
    }
    else if(traceVariable == TRACE_Speed_Target){
        strRet = QString("Speed*");
    }
    else if(traceVariable == TRACE_Torque){
        strRet = QString("Torque");
    }
    else if(traceVariable == TRACE_Torque_Target){
        strRet = QString("Torque*");
    }
    else if(traceVariable == TRACE_DCLink){
        strRet = QString("DC_Link");
    }
    else if(traceVariable == TRACE_Slip){
        strRet = QString("Slip");
    }
    else if(traceVariable == TRACE_SIN){
        strRet = QString("SIN(x)");
    }
    else if(traceVariable == TRACE_0123){
        strRet = QString("0123...");
    }
    else if(traceVariable == TRACE_0123_Online){
        strRet = QString("0123_Online");
    }
    else if(traceVariable == TRACE_0123_Offline){
        strRet = QString("0123_Offline");
    }
    else if(traceVariable == TRACE_Online_Count){
        strRet = QString("Online_Count");
    }
    else if(traceVariable == TRACE_Offline_Count){
        strRet = QString("Offline_Count");
    }
    else if(traceVariable == TRACE_User00){
        strRet = QString("User00");
    }
    else if(traceVariable == TRACE_User01){
        strRet = QString("User01");
    }
    else if(traceVariable == TRACE_User02){
        strRet = QString("User02");
    }
    else if(traceVariable == TRACE_User03){
        strRet = QString("User03");
    }
    else if(traceVariable == TRACE_User04){
        strRet = QString("User04");
    }
    else if(traceVariable == TRACE_User05){
        strRet = QString("User05");
    }
    else if(traceVariable == TRACE_User06){
        strRet = QString("User06");
    }
    else if(traceVariable == TRACE_User07){
        strRet = QString("User07");
    }
    else if(traceVariable == TRACE_User08){
        strRet = QString("User08");
    }
    else if(traceVariable == TRACE_User09){
        strRet = QString("User09");
    }
    return  strRet;
}

float LMC_VarPtr2_Float(const void *ptrSource, unsigned char ucVarType)
{
    float fRet = 0;
    if(ucVarType == VAR_TYPE_SChar){
        signed char cValue = *((signed char *)ptrSource);
        fRet = cValue;
    }
    else if(ucVarType == VAR_TYPE_UChar){
        unsigned char ucValue = *((unsigned char *)ptrSource);
        fRet = ucValue;
    }
    else if(ucVarType == VAR_TYPE_SHORT){
        signed short sValue = *((signed short *)ptrSource);
        fRet = sValue;
    }
    else if(ucVarType == VAR_TYPE_USHORT){
        unsigned short usValue = *((unsigned short *)ptrSource);
        fRet = usValue;
    }
    else if(ucVarType == VAR_TYPE_LONG){
        signed long lValue = *((signed long *)ptrSource);
        fRet = lValue;
    }
    else if(ucVarType == VAR_TYPE_ULONG){
        unsigned long ulValue = *((unsigned long *)ptrSource);
        fRet = ulValue;
    }
    else if(ucVarType == VAR_TYPE_FLOAT){
        fRet = *((float *)ptrSource);
    }
    else if(ucVarType == VAR_TYPE_DOUBLE){
        double dValue = *((double *)ptrSource);
        fRet = dValue;
    }
    return fRet;
}

int make_XXX_From_PUChars(void *pXXX,const unsigned char *pucSource,unsigned char ucVarType)
{
#ifdef MCU_TYPE_DSP_TMS320F28xx
    if(ucVarType == VAR_TYPE_SChar
    || ucVarType == VAR_TYPE_UChar)
    {
        memcpy(pXXX,pucSource,1);
    }
    else if( ucVarType == VAR_TYPE_SHORT
    || ucVarType == VAR_TYPE_USHORT)
    {
        unsigned short usTemp = 0;
        usTemp = pucSource[1];
        usTemp <<= 8;
        usTemp  += pucSource[0] & 0x00FF;
        memcpy(pXXX,&usTemp,1);
    }
    else if(ucVarType == VAR_TYPE_LONG
    || ucVarType == VAR_TYPE_ULONG
    || ucVarType == VAR_TYPE_FLOAT
    || ucVarType == VAR_TYPE_DOUBLE)
    {
        unsigned long ulTemp = 0;
        ulTemp = pucSource[3];
        ulTemp <<= 8; ulTemp  += pucSource[2] & 0x00FF;
        ulTemp <<= 8; ulTemp  += pucSource[1] & 0x00FF;
        ulTemp <<= 8; ulTemp  += pucSource[0] & 0x00FF;
        memcpy(pXXX,&ulTemp,2);
    }
#else
    memcpy(pXXX,pucSource,sizeOfVarType(ucVarType));
#endif
    return RESULT_OK;
}


//#pragma CODE_SECTION(make_PUChars_From_XXX, "RTfunctions")
int make_PUChars_From_XXX(unsigned char *pucTarget,const void *pXXX,unsigned char ucVarType)
{
#ifdef MCU_TYPE_DSP_TMS320F28xx
    if(ucVarType == VAR_TYPE_SChar
    || ucVarType == VAR_TYPE_UChar)
    {
        memcpy(pucTarget,pXXX,1);
        return 1;
    }
    else if(ucVarType == VAR_TYPE_SHORT
    || ucVarType == VAR_TYPE_USHORT)
    {
        unsigned short usTemp = 0;
        memcpy(&usTemp,pXXX,1);
        pucTarget[0] = usTemp&0x00FF;
        pucTarget[1] = usTemp>>8;
        return 2;
    }
    else if(
    ucVarType == VAR_TYPE_LONG
    || ucVarType == VAR_TYPE_ULONG
    || ucVarType == VAR_TYPE_FLOAT
    || ucVarType == VAR_TYPE_DOUBLE)
    {
        unsigned long ulTemp = 0;
        memcpy(&ulTemp,pXXX,2);
        pucTarget[0] = ulTemp&0x000000FF;
        pucTarget[1] = (ulTemp>>8)&0x000000FF;
        pucTarget[2] = (ulTemp>>16)&0x000000FF;
        pucTarget[3] = (ulTemp>>24)&0x000000FF;
        return 4;
    }
#else
    int nRet = sizeOfVarType(ucVarType);
    memcpy(pucTarget,pXXX,sizeOfVarType(ucVarType));
    return nRet;
#endif
    return 0;
}

