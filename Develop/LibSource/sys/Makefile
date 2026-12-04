#
# (C) Copyright 2010-2016
#

include $(TOPDIR)/config.mk

LIB	= $(obj)libsys.a

AOBJS	=

COBJS	= crc16.o df_sprintf.o file.o func.o jlFuns.o memdrv.o \
	Message.o os.o stream.o task.o time.o tmf.o trace.o watch.o 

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
