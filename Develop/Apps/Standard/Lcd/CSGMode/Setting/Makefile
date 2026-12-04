#
# (C) Copyright 2010-2016
#

include $(TOPDIR)/config.mk

COBJS	= ModifyMeterPoint.o SetAlarmNo.o SetCommPara.o SetJLPara.o SetLCD.o SetLimit.o \
	SelectTestChannel.o SetPassword.o SetTerminalNo.o SetTestChannel.o SetTime.o SetMacAddr.o \
	SetCTSet.o SetDataFormat.o SetDMDataMode.o
SRCS	:= $(COBJS:.o=.c)
OBJS	:= $(addprefix $(obj),$(COBJS))

CFLAGS += -I..

all:	$(obj).depend $(OBJS)

#########################################################################

# defines $(obj).depend target
include $(SRCTREE)/rules.mk

sinclude $(obj).depend

#########################################################################

