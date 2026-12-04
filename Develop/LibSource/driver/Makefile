#
# (C) Copyright 2010-2016
#

include $(TOPDIR)/config.mk

LIB	= $(obj)libdriver.a

AOBJS	=

COBJS	= DF6203Lcd.o Ethernet.o hwdev.o ModuleDrv.o \
	ptf.o serial.o Uart9260.o  

SRCS	:= $(AOBJS:.o=.S) $(COBJS:.o=.c)
OBJS	:= $(addprefix $(obj),$(AOBJS) $(COBJS))

CFLAGS += -I..

all:	$(LIB) $(AOBJS)

$(LIB): $(obj).depend $(OBJS)
	$(AR) $(ARFLAGS) $@ $(OBJS)

#########################################################################

# defines $(obj).depend target
include $(SRCTREE)/rules.mk

sinclude $(obj).depend

#########################################################################
