#
# (C) Copyright 2010-2016
#

include $(TOPDIR)/config.mk

COBJS	= MenuControl.o MenuCT.o MenuEngyMonitor.o MenuEventRecord.o MenuLosCurERC.o	\
		  MenuMpStatus.o MenuOutPhrERC.o MenuPowerCutStat.o MenuVolERC.o 				\
		  ViewEvent.o ViewExcesses.o ViewSample.o ViewMPEngy.o 	ViewPowerCutStat.o		\
		  ViewDljxStat.o ViewDydxStat.o ViewDyxxStat.o ViewEngyMonitor.o

SRCS	:= $(COBJS:.o=.c)
OBJS	:= $(addprefix $(obj),$(COBJS))

CFLAGS += -I..

all:	$(obj).depend $(OBJS)

#########################################################################

# defines $(obj).depend target
include $(SRCTREE)/rules.mk

sinclude $(obj).depend

#########################################################################

