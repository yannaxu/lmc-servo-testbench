#ifndef LMC_SERVO_TESTBENCH_DEFINES_H
#define LMC_SERVO_TESTBENCH_DEFINES_H

#include "qglobal.h"
#include <QString>

#define RESULT_FAIL			0
#define RESULT_OK			1

////////  Packet ID Defines  /////

/// PID for Project and Link ///


#define PACKET_ID_NONE      0x00
#define PACKET_ID_HANDSHAKE 0x01
#define PACKET_ID_GOODBYE   0x02
#define PACKET_ID_LINK_TEST 0x03

/// PID for Servo Order ///

#define PACKET_ID_ORDER_SERVO_RESET 0x07
#define PACKET_ID_ORDER_SERVO_INIT 0x08

#define PACKET_ID_ORDER_SERVO_ON 0x09
#define PACKET_ID_ORDER_SERVO_OFF 0x0A
#define PACKET_ID_ORDER_SERVO_ENABLE 0x0B
#define PACKET_ID_ORDER_SERVO_DISABLE 0x0C

/// PID for Parameter ///

#define PACKET_ID_PARAM_READ 0x11
#define PACKET_ID_PARAM_COMPARE 0x12
#define PACKET_ID_PARAM_WRITE 0x14

#define PACKET_ID_PARAM_RAM2ROM 0x15
#define PACKET_ID_PARAM_ROM2RAM 0x16
#define PACKET_ID_PARAM_DEFAULT 0x17

/// PID for Profile ///

#define PACKET_ID_PROFILE_CONFIGURE   0x20
#define PACKET_ID_PROFILE_UNCONFIGURE 0x21
#define PACKET_ID_PROFILE_DATA        0x22
#define PACKET_ID_PROFILE_BEGIN       0x24
#define PACKET_ID_PROFILE_END         0x25

/// PID for Monitor Online ///

#define PACKET_ID_MONITOR_ONLINE_CONFIGURE      0x30
#define PACKET_ID_MONITOR_ONLINE_UNCONFIGURE    0x31

#define PACKET_ID_MONITOR_ONLINE_BEGIN          0x32
#define PACKET_ID_MONITOR_ONLINE_END            0x33

#define PACKET_ID_MONITOR_ONLINE_PAUSE          0x34
#define PACKET_ID_MONITOR_ONLINE_RESUME         0x35

#define PACKET_ID_MONITOR_ONLINE_DATA           0x36
#define PACKET_ID_MONITOR_ONLINE_DATA_END       0x37

/// PID for Monitor Offline///

#define PACKET_ID_MONITOR_OFFLINE_CONFIGURE      0x40
#define PACKET_ID_MONITOR_OFFLINE_UNCONFIGURE    0x41

#define PACKET_ID_MONITOR_OFFLINE_BEGIN          0x42
#define PACKET_ID_MONITOR_OFFLINE_END            0x43

#define PACKET_ID_MONITOR_OFFLINE_PAUSE          0x44
#define PACKET_ID_MONITOR_OFFLINE_RESUME         0x45

#define PACKET_ID_MONITOR_OFFLINE_DATA           0x46
#define PACKET_ID_MONITOR_OFFLINE_DATA_END       0x47
#define PACKET_ID_MONITOR_OFFLINE_DATA_LOAD      0x48

#define PACKET_ID_MONITOR_OFFLINE_CAPTURED_COUNT 0x49

/////  LMC Secondary Defines ////

//////  Other Defines  ////

#define LMC_COMM_ASK_SUCCESS               0
#define LMC_COMM_ASK_FAIL_FRAME            1
#define LMC_COMM_ASK_FAIL_LINK_TRANSMIT    2
#define LMC_COMM_ASK_FAIL_LINK_RECEIVE     3
#define LMC_COMM_ASK_FAIL_LINK             4
#define LMC_COMM_ASK_FAIL_INVALID          5
#define LMC_COMM_ASK_FAIL_BUSY             6
#define LMC_COMM_ASK_FAIL_UNKNOWN          7
#define LMC_COMM_ASK_USER                  8


#define SERVO_ID_INVALID      0x00
#define SERVO_ID_MIN          0x01
#define SERVO_ID_MAX          0x20
#define SERVO_ID_DEFAULT      0x01
#define SERVO_ID_BROADCAST    0x7F


#define SERVO_Tin_ms_DEFAULT    (0.1f)

#define COMM_RX_TIMEOUT  5000
#define COMM_TX_TIMEOUT  2000

////// Parameter Defines /////

////

#define PARAM_TYPE_CP       0x00
#define PARAM_TYPE_PA       0x01
#define PARAM_TYPE_ST       0x02
#define PARAM_TYPE_DP       0x03
#define PARAM_TYPE_USER     0x04
#define PARAM_TYPE_INVALID  0x05

/////

#define VAR_TYPE_SChar  0x00
#define VAR_TYPE_UChar  0x01
#define VAR_TYPE_SHORT  0x02
#define VAR_TYPE_USHORT 0x03
#define VAR_TYPE_LONG   0x04
#define VAR_TYPE_ULONG  0x05
#define VAR_TYPE_FLOAT  0x06
#define VAR_TYPE_DOUBLE 0x07
#define VAR_TYPE_LONGLONG 0x08
#define VAR_TYPE_ULONGLONG 0x09
#define VAR_TYPE_INVALID 0x0A

//////

#define PARAM_EXCHANGE_SUCCESS      LMC_COMM_ASK_SUCCESS
#define PARAM_EXCHANGE_FAIL_NO      (LMC_COMM_ASK_USER + 1)
#define PARAM_EXCHANGE_FAIL_MAX     (LMC_COMM_ASK_USER + 2)
#define PARAM_EXCHANGE_FAIL_MIN     (LMC_COMM_ASK_USER + 3)
#define PARAM_EXCHANGE_FAIL_VARTYPE (LMC_COMM_ASK_USER + 4)
#define PARAM_EXCHANGE_FAIL_LEVEL   (LMC_COMM_ASK_USER + 5)
#define PARAM_EXCHANGE_FAIL_UNKNOWN  LMC_COMM_ASK_FAIL_UNKNOWN

//// Profile Defines /////

#define PROFILE_TYPE_SPEED          0x00
#define PROFILE_TYPE_MOMENT         0x01
#define PROFILE_TYPE_POSITION       0x02
#define PROFILE_TYPE_CUSTOM0        0x03
#define PROFILE_TYPE_CUSTOM1        0x04
#define PROFILE_TYPE_CUSTOM2        0x05
#define PROFILE_TYPE_CUSTOM3        0x06
#define PROFILE_TYPE_CUSTOM4        0x07

#define PROFILE_CONFIGURE_SUCCESS             	LMC_COMM_ASK_SUCCESS
#define PROFILE_CONFIGURE_FAIL_UNKNOWN   		LMC_COMM_ASK_FAIL_UNKNOWN
#define PROFILE_CONFIGURE_FAIL_INVALID_STATE   			(LMC_COMM_ASK_USER+0)
#define PROFILE_CONFIGURE_FAIL_INVALID_ID		   		(LMC_COMM_ASK_USER+1)
#define PROFILE_CONFIGURE_FAIL_CONFIGURED_ID   	(LMC_COMM_ASK_USER+2)
#define PROFILE_CONFIGURE_FAIL_INVALID_VARTYPE   		(LMC_COMM_ASK_USER+3)

//// Monitor Defines  /////

#define MONITOR_TRACE_COUNT_MAX   16
#define MONITOR_SRAM_SIZE  0x100000

#define MONITOR_MODE_ONLINE   0x00
#define MONITOR_MODE_OFFLINE  0x01

#define MONITOR_CONFIGURE_SUCCESS        LMC_COMM_ASK_SUCCESS
#define MONITOR_CONFIGURE_FAIL_UNKNOWN   LMC_COMM_ASK_FAIL_UNKNOWN
#define MONITOR_CONFIGURE_FAIL_Tsample   (LMC_COMM_ASK_USER+1)
#define MONITOR_CONFIGURE_FAIL_Nsample   (LMC_COMM_ASK_USER+2)
#define MONITOR_CONFIGURE_FAIL_TraceVariable    (LMC_COMM_ASK_USER+3)
#define MONITOR_CONFIGURE_FAIL_TooManyTrace    (LMC_COMM_ASK_USER+4)

enum MONITOR_TRACE_Variable{
    TRACE_I_Alpha,
    TRACE_I_Beta,
    TRACE_I_D,
    TRACE_I_Q,
    TRACE_I_U,
    TRACE_I_V,
    TRACE_I_W,

    TRACE_V_Alpha,
    TRACE_V_Beta,
    TRACE_V_D,
    TRACE_V_Q,
    TRACE_V_U,
    TRACE_V_V,
    TRACE_V_W,

    TRACE_Position,
    TRACE_Position_Target,

    TRACE_Speed,
    TRACE_Speed_Target,

    TRACE_Torque,
    TRACE_Torque_Target,

    TRACE_DCLink,
    TRACE_Slip,

    TRACE_User00,
    TRACE_User01,
    TRACE_User02,
    TRACE_User03,
    TRACE_User04,
    TRACE_User05,
    TRACE_User06,
    TRACE_User07,
    TRACE_User08,
    TRACE_User09,

    TRACE_SIN,    
    TRACE_0123,
    TRACE_0123_Online,
    TRACE_0123_Offline,
    TRACE_Online_Count,
    TRACE_Offline_Count,
    TRACE_COUNT
};

extern const unsigned long Table_BaudRate[];
short make_Double_Short(double dPara,unsigned char *pResult);
unsigned char sizeOfVarType(unsigned char ucVariableType);

QString LMC_Var2StringHEX(const void *ptrSource,unsigned char ucVarType);
QString LMC_Var2String(const void *ptrSource,unsigned char ucVarType);
float LMC_Var2Float(const void *ptrSource, unsigned char ucVarType);

QString LMC_VarType2String(unsigned char ucVarType);

QString LMC_MonitorVar2String(uchar traceVariable);
float LMC_VarPtr2_Float(const void *ptrSource,unsigned char ucVarType);

int make_XXX_From_PUChars(void *pXXX,const unsigned char *pucSource,unsigned char ucVarType);
int make_PUChars_From_XXX(unsigned char *pucTarget,const void *pXXX,unsigned char ucVarType);

#ifdef LMC_SERVO_TESTBENCH_DEFINES_C

#else

#endif

#endif // LMC_SERVO_TESTBENCH_DEFINES_H
