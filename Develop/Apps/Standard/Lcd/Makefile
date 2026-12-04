#
# (C) Copyright 2010-2016
#

include $(TOPDIR)/config.mk

COBJS	= LcdTask.o DeskTop.o CheckPassword.o DateSelect.o MeterFunction.o MeterSelect.o OnBtn.o USBFunc.o
SRCS	:= $(COBJS:.o=.c)
OBJS	:= $(addprefix $(obj),$(COBJS))

CFLAGS += -I..

all:	$(obj).depend $(OBJS)

#########################################################################

# defines $(obj).depend target
include $(SRCTREE)/rules.mk

sinclude $(obj).depend

#########################################################################

