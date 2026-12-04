#
# (C) Copyright 2010-2016
#

include $(TOPDIR)/config.mk

COBJS	= TraceDirectData.o TraceNetView.o TraceSystem.o TraceViewMp.o TraceViewYX.o TraceLcdAIInfo.o TracePopView.o
SRCS	:= $(COBJS:.o=.c)
OBJS	:= $(addprefix $(obj),$(COBJS))

CFLAGS += -I..

all:	$(obj).depend $(OBJS)

#########################################################################

# defines $(obj).depend target
include $(SRCTREE)/rules.mk

sinclude $(obj).depend

#########################################################################

