#
# (C) Copyright 2010-2016
#

include $(TOPDIR)/config.mk

LIB	= $(obj)liblcdCtrl.a

AOBJS	=

COBJS	= AckMsgBox.o button.o checkbox.o edit.o keyboard.o \
	lcdflat.o lcdsdk.o list.o menu.o msgbox.o screen.o selectbox.o \
	win.o lcd_base.o lcd_txt.o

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
