#
# (C) Copyright 2010-2016
#

include $(TOPDIR)/config.mk

COBJS	= GB2008.o GB2008AFN00.o GB2008AFN0A.o GB2008AFN0B.o GB2008AFN0C.o GB2008AFN0D.o \
	GB2008AFN01.o GB2008AFN03.o GB2008AFN04.o GB2008AFN05.o GB2008AFN02.o\
	GB2008AFN06.o GB2008AFN08.o GB2008AFN09.o GB2008AFN0E.o GB2008AFNF0.o\
	GB2008AFN0F.o GB2008AFN10.o GB2008AFN12.o GB2008Alm.o GB2008Base.o GB2008Funs.o ESAMFuns.o

SRCS	:= $(COBJS:.o=.c)
OBJS	:= $(addprefix $(obj),$(COBJS))

CFLAGS += -I..

all:	$(obj).depend $(OBJS)

#########################################################################

# defines $(obj).depend target
include $(SRCTREE)/rules.mk

sinclude $(obj).depend

#########################################################################
