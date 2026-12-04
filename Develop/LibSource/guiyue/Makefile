#
# (C) Copyright 2010-2016
#

include $(TOPDIR)/config.mk

LIB	= $(obj)libguiyue.a

AOBJS	=

COBJS	= cgy.o flags.o gydbase.o gyswitch.o m645fun.o ondriver.o rxmonitor.o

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
