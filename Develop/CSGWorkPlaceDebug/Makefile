#
# (C) Copyright 2010-2016
#

include $(TOPDIR)/config.mk

COBJS	= DTasks.o DProgram.o SerailConfer.o

SRCS	:= $(COBJS:.o=.c)
OBJS	:= $(addprefix $(obj),$(COBJS))

CFLAGS += -I..

all:	$(obj).depend $(OBJS)

#########################################################################

# defines $(obj).depend target
include $(SRCTREE)/rules.mk

sinclude $(obj).depend

#########################################################################
