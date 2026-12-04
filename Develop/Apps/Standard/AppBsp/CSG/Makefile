#
# (C) Copyright 2010-2016
#

include $(TOPDIR)/config.mk

COBJS	= InitCSGMPs.o InitCSGSystem.o InitCSGTasks.o

SRCS	:= $(COBJS:.o=.c)
OBJS	:= $(addprefix $(obj),$(COBJS))

CFLAGS += -I..

all:	$(obj).depend $(OBJS)

#########################################################################

# defines $(obj).depend target
include $(SRCTREE)/rules.mk

sinclude $(obj).depend

#########################################################################
