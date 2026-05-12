#ifndef LMC_PROJECT_MODBUS_RTU_H
#define LMC_PROJECT_MODBUS_RTU_H

#include "Project_Base/lmc_project_base.h"
class LMC_Servo_TestBench;
class LMC_Project_Modbus_RTU : public LMC_Project_Base
{
public:
    LMC_Project_Modbus_RTU(LMC_Servo_TestBench *paraServo_TestBench);
};

#endif // LMC_PROJECT_MODBUS_RTU_H
