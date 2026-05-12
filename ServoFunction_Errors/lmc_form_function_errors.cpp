#include "lmc_form_function_errors.h"

#include "lmc_servo_testbench_defines.h"

#include "Servo_Unit/lmc_servo_unit.h"

#include <QtWidgets>

#include "Project_App_Manage/lmc_projecttree_item.h"

LMC_Form_Function_Errors::LMC_Form_Function_Errors(LMC_Servo_Unit *paraServoUnit)
    :LMC_Form_Function(paraServoUnit,FUNCTION_ERRORS)
{
}
