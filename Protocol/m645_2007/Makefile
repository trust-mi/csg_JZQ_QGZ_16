#
# (C) Copyright 2010-2016
#

include $(TOPDIR)/config.mk

COBJS	= m645_2007.o m645_Search.o

SRCS	:= $(COBJS:.o=.c)
OBJS	:= $(addprefix $(obj),$(COBJS))

CFLAGS += -I..

all:	$(obj).depend $(OBJS)

#########################################################################

# defines $(obj).depend target
include $(SRCTREE)/rules.mk

sinclude $(obj).depend

#########################################################################
