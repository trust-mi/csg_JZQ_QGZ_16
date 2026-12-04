#
# (C) Copyright 2010-2016
#

include $(TOPDIR)/config.mk

COBJS	= appbsp.o flats.o InitSystem.o InitGRPs.o InitMPs.o root.o SysDog.o

SRCS	:= $(COBJS:.o=.c)
OBJS	:= $(addprefix $(obj),$(COBJS))

CFLAGS += -I..

all:	$(obj).depend $(OBJS)

#########################################################################

# defines $(obj).depend target
include $(SRCTREE)/rules.mk

sinclude $(obj).depend

#########################################################################
