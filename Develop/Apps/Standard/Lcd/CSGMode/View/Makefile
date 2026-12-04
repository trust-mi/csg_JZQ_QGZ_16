#
# (C) Copyright 2010-2016
#

include $(TOPDIR)/config.mk

COBJS	= ViewAlarmInfo.o ViewModule.o ViewMPDayData.o ViewMPHisData.o ViewMPMonData.o ViewMPRealData.o ViewCTStatus.o ViewControl.o ViewMPDirData.o

SRCS	:= $(COBJS:.o=.c)
OBJS	:= $(addprefix $(obj),$(COBJS))

CFLAGS += -I..

all:	$(obj).depend $(OBJS)

#########################################################################

# defines $(obj).depend target
include $(SRCTREE)/rules.mk

sinclude $(obj).depend

#########################################################################

