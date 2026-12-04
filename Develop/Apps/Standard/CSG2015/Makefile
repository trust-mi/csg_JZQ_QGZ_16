#
# (C) Copyright 2010-2016
#

include $(TOPDIR)/config.mk

COBJS	= CSG2015.o CSG2015AFN00.o CSG2015AFN04.o CSG2015AFN0A.o CSG2015AFN0C.o CSG2015AFN0D.o \
	CSG2015AFN0E.o CSG2015AFN0F.o CSG2015AFN10.o CSG2015AFN12.o CSG2015AFN13.o CSG2015AFN14.o CSG2015AFN15.o CSG2015Alm.o CSG2015Event.o \
	CSG2015Func.o CSG2015Jl.o CSG2015TaskFunc.o

SRCS	:= $(COBJS:.o=.c)
OBJS	:= $(addprefix $(obj),$(COBJS))

CFLAGS += -I..

all:	$(obj).depend $(OBJS)

#########################################################################

# defines $(obj).depend target
include $(SRCTREE)/rules.mk

sinclude $(obj).depend

#########################################################################
