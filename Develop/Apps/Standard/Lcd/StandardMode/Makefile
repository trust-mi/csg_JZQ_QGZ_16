#
# (C) Copyright 2010-2016
#

include $(TOPDIR)/config.mk

COBJS	= Std_AddMeterPara160X160.o Std_CheckPass.o Std_CycleDisplay_160x160.o Std_DeleteMeterPara_wMNo160X160.o Std_DeskTop_160X160.o \
	Std_MainMenu_160X160.o Std_MaintainMeterPara160X160.o Std_Manager.o Std_MeterDayDate.o Std_MeterMonDate.o Std_MeterReadInfo160X160.o  \
	Std_MeterSelectMp.o Std_ModeView_Set.o Std_ModifyMeterPara_wMNo160X160.o Std_OnBtn.o Std_PageSet.o Std_ParaView_Set.o Std_RealDataMenu60X160.o Std_Run_Maintain.o\
	Std_SelectTime.o Std_SetCertify.o Std_SetCommPara.o Std_SetIpPara.o Std_SetMessagePara.o Std_SetNetPara.o Std_MeterRealDate60X160.o\
	Std_SetPass.o Std_SetSysMenu.o Std_SetTime.o Std_SpecialOperate160X160.o Std_SysMenu160X160.o Std_TerminalData.o Std_TerminalNo.o\
	Std_USBFunc.o Std_ViewAlamInfo.o Std_ViewCommPara.o Std_ViewDirectData160X160.o Std_ViewIPPara.o Std_ViewMessagePara.o\
	Std_ViewMeterPara_wMno160x160.o Std_ViewNetPara.o Std_ViewNetStatus_160x160.o Std_Lcd_160X160.o Std_ViewPositionInfo.o Std_SetPositionInfo.o \
	Std_ViewRouter160X160.o  Std_ViewSysPara_160x160.o Std_ViewYx160x160.o Std_ViewSysInfo_160x160.o Std_Console.o Std_ManageWireless.o Std_SubNodeInfo.o
SRCS	:= $(COBJS:.o=.c)
OBJS	:= $(addprefix $(obj),$(COBJS))

CFLAGS += -I..

all:	$(obj).depend $(OBJS)

#########################################################################

# defines $(obj).depend target
include $(SRCTREE)/rules.mk

sinclude $(obj).depend

#########################################################################

