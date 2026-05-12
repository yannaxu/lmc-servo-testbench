#-------------------------------------------------
#
# Project created by QtCreator 2020-11-12T17:06:58
#
#-------------------------------------------------

QT       += core gui charts

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets serialport

TARGET = LMC_Servo_TestBench
TEMPLATE = app
RC_ICONS = Images/ExeIcon.ico
# The following define makes your compiler emit warnings if you use
# any feature of Qt which has been marked as deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if you use deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0


SOURCES += \
        main.cpp \
        LMC_Servo_TestBench.cpp \
    lmc_form_function.cpp \
    Form_Console/lmc_console.cpp \
    lmc_form_project_aux.cpp \
    Form_Flexible/lmc_form_flexible.cpp \
    Project_Base/lmc_form_project_option.cpp \
    Project_Base/lmc_project_base.cpp \
    Servo_Unit/lmc_form_servo_unit_option.cpp \
    Servo_Unit/lmc_servo_unit.cpp \
    Project_Uart/lmc_project_uart.cpp \
    Project_Uart/UartSettingsDialog.cpp \
    Project_Uart/lmc_form_commandline_uart.cpp \
    Project_Uart/lmc_uart_comm_thread.cpp \
    Project_Modbus_RTU/lmc_project_modbus_rtu.cpp \
    lmc_servo_testbench_defines.cpp \
    LMC_Common_Class/lmc_chartview.cpp \
    LMC_Common_Class/lmc_valueaxis_assister.cpp \
    LMC_Common_Class/lmc_widget_chartview_tv.cpp \
    ServoFunction_Orders/lmc_form_function_orders.cpp \
    ServoFunction_Param/lmc_comboboxdelegate.cpp \
    ServoFunction_Param/lmc_form_function_param.cpp \
    ServoFunction_Param/lmc_param_treeitem_base.cpp \
    ServoFunction_Param/lmc_param_treeitem_parameter.cpp \
    ServoFunction_Param/lmc_param_treeitem_root.cpp \
    ServoFunction_Param/lmc_parameditor_treemodel.cpp \
    ServoFunction_Param/lmc_parameter.cpp \
    ServoFunction_Param/lmc_treeitem_parameter.cpp \
    ServoFunction_Param/lmc_treeitem_parametergroup.cpp \
    ServoFunction_Param/lmc_treeparametermanage.cpp \
    ServoFunction_Profile/lmc_xml_writer_profile.cpp \
    ServoFunction_Profile/lmc_xml_reader_profile.cpp \
    ServoFunction_Profile/lmc_tableview_profile.cpp \
    ServoFunction_Profile/lmc_tablemodel_profile.cpp \
    ServoFunction_Profile/lmc_profile_unit.cpp \
    ServoFunction_Profile/lmc_form_profile_editor.cpp \
    ServoFunction_Profile/lmc_form_function_profile.cpp \
    ServoFunction_Monitor/lmc_form_monitor_viewer.cpp \
    ServoFunction_Monitor/lmc_widget_trace_option.cpp \
    ServoFunction_Monitor/lmc_table_monitor.cpp \
    ServoFunction_Monitor/lmc_form_function_monitor.cpp \
    ServoFunction_Monitor/combo_colorselect.cpp \
    Comm_Packet_Related/lmc_comm_packet.cpp \
    Comm_Packet_Related/lmc_sync_packet_exchange.cpp \
    Project_App_Manage/lmc_form_projecttree.cpp \
    Project_App_Manage/lmc_projecttree_item.cpp \
    Project_App_Manage/lmc_tree_project.cpp \
    ServoFunction_Errors/lmc_form_function_errors.cpp \
    ServoFunction_DevCheck/lmc_form_function_devcheck.cpp

HEADERS += \
        LMC_Servo_TestBench.h \
    lmc_form_function.h \
    Form_Console/lmc_console.h \
    Form_Flexible/lmc_form_flexible.h \
    Project_Base/lmc_form_project_option.h \
    Project_Base/lmc_project_base.h \
    Servo_Unit/lmc_form_servo_unit_option.h \
    Servo_Unit/lmc_servo_unit.h \
    Project_Uart/UartSettingsDialog.h \
    Project_Uart/lmc_form_commandline_uart.h \
    Project_Uart/lmc_project_uart.h \
    Project_Uart/lmc_uart_comm_thread.h \
    Project_Modbus_RTU/lmc_project_modbus_rtu.h \
    lmc_servo_testbench_defines.h \
    LMC_Common_Class/lmc_chartview.h \
    LMC_Common_Class/lmc_valueaxis_assister.h \
    LMC_Common_Class/lmc_widget_chartview_tv.h \
    ServoFunction_Orders/lmc_form_function_orders.h \
    ServoFunction_Param/lmc_comboboxdelegate.h \
    ServoFunction_Param/lmc_form_function_param.h \
    ServoFunction_Param/lmc_param_treeitem_base.h \
    ServoFunction_Param/lmc_param_treeitem_parameter.h \
    ServoFunction_Param/lmc_param_treeitem_root.h \
    ServoFunction_Param/lmc_parameditor_treemodel.h \
    ServoFunction_Param/lmc_parameter.h \
    ServoFunction_Param/lmc_treeitem_parameter.h \
    ServoFunction_Param/lmc_treeitem_parametergroup.h \
    ServoFunction_Param/lmc_treeparametermanage.h \
    ServoFunction_Profile/lmc_xml_writer_profile.h \
    ServoFunction_Profile/lmc_xml_reader_profile.h \
    ServoFunction_Profile/lmc_tableview_profile.h \
    ServoFunction_Profile/lmc_tablemodel_profile.h \
    ServoFunction_Profile/lmc_profile_unit.h \
    ServoFunction_Profile/lmc_form_profile_editor.h \
    ServoFunction_Profile/lmc_form_function_profile.h \
    ServoFunction_Monitor/lmc_form_monitor_viewer.h \
    ServoFunction_Monitor/lmc_widget_trace_option.h \
    ServoFunction_Monitor/lmc_table_monitor.h \
    ServoFunction_Monitor/lmc_form_function_monitor.h \
    ServoFunction_Monitor/combo_colorselect.h \
    Comm_Packet_Related/lmc_comm_packet.h \
    Comm_Packet_Related/lmc_sync_packet_exchange.h \
    Project_App_Manage/lmc_form_projecttree.h \
    Project_App_Manage/lmc_projecttree_item.h \
    Project_App_Manage/lmc_tree_project.h \
    lmc_form_project_aux.h \
    ServoFunction_Errors/lmc_form_function_errors.h \
    ServoFunction_DevCheck/lmc_form_function_devcheck.h

FORMS += \
    Project_Uart/UartSettingsDialog.ui
