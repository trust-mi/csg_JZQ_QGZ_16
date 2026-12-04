#
# (C) Copyright 2010-2016
#

include $(TOPDIR)/config.mk

COBJS	= App_DF6203.o appbsp_DF6203.o appbspcfg_DF6203.o key_DF6203.o 

SRCS	:= $(AOBJS:.o=.S) $(COBJS:.o=.c)
OBJS	:= $(addprefix $(obj),$(AOBJS) $(COBJS))

CFLAGS += -I..

all:	$(obj).depend $(OBJS)

#########################################################################

# defines $(obj).depend target
include $(SRCTREE)/rules.mk

sinclude $(obj).depend

#########################################################################
