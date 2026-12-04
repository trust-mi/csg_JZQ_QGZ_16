#
# (C) Copyright 2010-2016
#

include $(TOPDIR)/config.mk

COBJS	= MainMenu.o MeterPointMaintain.o ParaViewSet.o RealDataView.o Reboot.o RunMaintain.o View_Set.o \
		MenuDataQuery.o SearchMeter.o
SRCS	:= $(COBJS:.o=.c)
OBJS	:= $(addprefix $(obj),$(COBJS))

CFLAGS += -I..

all:	$(obj).depend $(OBJS)

#########################################################################

# defines $(obj).depend target
include $(SRCTREE)/rules.mk

sinclude $(obj).depend

#########################################################################

