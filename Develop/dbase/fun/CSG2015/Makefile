#
# (C) Copyright 2010-2016
#

include $(TOPDIR)/config.mk

COBJS	= mpCSGEvent.o mpCSGReal.o mpCSGhis.o sysCSGFuncs.o taskCSGReal.o

SRCS	:= $(AOBJS:.o=.S) $(COBJS:.o=.c)
OBJS	:= $(addprefix $(obj),$(AOBJS) $(COBJS))

CFLAGS += -I..

all:	$(obj).depend $(OBJS)

#########################################################################

# defines $(obj).depend target
include $(SRCTREE)/rules.mk

sinclude $(obj).depend

#########################################################################
