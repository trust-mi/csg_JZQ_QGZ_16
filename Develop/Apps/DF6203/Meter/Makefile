#
# (C) Copyright 2010-2016
#

include $(TOPDIR)/config.mk

COBJS	= meter.o meterEnergy.o meterEvent.o meterFuns.o meterPara.o SDlt645.o SDlt2007.o

SRCS	:= $(COBJS:.o=.c)
OBJS	:= $(addprefix $(obj),$(COBJS))

CFLAGS += -I..

all:	$(obj).depend $(OBJS)

#########################################################################

# defines $(obj).depend target
include $(SRCTREE)/rules.mk

sinclude $(obj).depend

#########################################################################
