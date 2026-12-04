#
# (C) Copyright 2010-2016
# yantai dong fang WSD

BUILD_DATE= $(shell date +%F)

VERSION = 10
PATCHLEVEL = 0
SUBLEVEL = 0
EXTRAVERSION =
DF6203_VERSION = $(VERSION).$(PATCHLEVEL).$(SUBLEVEL)$(EXTRAVERSION)

# Deal with colliding definitions from tcsh etc.
VENDOR=

ifneq ($(BUILD_DIR),)
saved-output := $(BUILD_DIR)

# Attempt to create a output directory.
$(shell [ -d ${BUILD_DIR} ] || mkdir -p ${BUILD_DIR})

# Verify if it was successful.
BUILD_DIR := $(shell cd $(BUILD_DIR) && /bin/pwd)
$(if $(BUILD_DIR),,$(error output directory "$(saved-output)" does not exist))
endif # ifneq ($(BUILD_DIR),)

OBJTREE		:= $(if $(BUILD_DIR),$(BUILD_DIR),$(CURDIR))
SRCTREE		:= $(CURDIR)
TOPDIR		:= $(SRCTREE)
LNDIR		:= $(OBJTREE)
export	TOPDIR SRCTREE OBJTREE

ifneq ($(OBJTREE),$(SRCTREE))
REMOTE_BUILD	:= 1
export REMOTE_BUILD
endif

# $(obj) and (src) are defined in config.mk but here in main Makefile
# we also need them before config.mk is included which is the case for
# some targets like unconfig, clean, distclean, etc.
ifneq ($(OBJTREE),$(SRCTREE))
obj := $(OBJTREE)/
src := $(SRCTREE)/
else
obj :=
src :=
endif
export obj src


ARCH := arm
CROSS_COMPILE = arm-linux-

export	ARCH VENDOR CROSS_COMPILE

# load other configuration
include $(TOPDIR)/config.mk

OBJS := $(addprefix Develop/dbase/,dbf.o) 
OBJS += $(addprefix Develop/dbase/fun/,grpHis.o grpReal.o mphis.o mpReal.o sysai.o sysaihis.o)
OBJS += $(addprefix Develop/dbase/fun/CSG2015/,mpCSGEvent.o mpCSGReal.o mpCSGhis.o sysCSGFuncs.o taskCSGReal.o)
OBJS += $(addprefix Develop/dbase/Para/,grpPara.o mpPara.o sysPara.o)
OBJS += $(addprefix Develop/dbase/Para/CSG2015/,mpCSGPara.o sysCSG.o taskCSGPara.o)
OBJS += $(addprefix Develop/Bsps/DF6203/,boarddrv_DF6203.o)
OBJS += $(addprefix Develop/Apps/DF6203/,App_DF6203.o appbsp_DF6203.o appbspcfg_DF6203.o key_DF6203.o) 
OBJS += $(addprefix Develop/Apps/Standard/weihu/,weihu.o weihur.o weihut.o)
OBJS += $(addprefix Develop/Apps/Standard/GB2008/,GB2008.o GB2008AFN00.o GB2008AFN0A.o GB2008AFN0B.o \
	GB2008AFN0C.o GB2008AFN0D.o GB2008AFN01.o GB2008AFN03.o GB2008AFN04.o GB2008AFN05.o \
	GB2008AFN06.o GB2008AFN08.o GB2008AFN09.o GB2008AFN0E.o GB2008AFN02.o GB2008AFNF0.o \
	GB2008AFN0F.o GB2008AFN10.o GB2008AFN12.o GB2008Alm.o GB2008Base.o GB2008Funs.o ESAMFuns.o)
OBJS += $(addprefix Develop/Apps/Standard/CSG2015/,CSG2015.o CSG2015AFN00.o CSG2015AFN04.o \
	CSG2015AFN0A.o CSG2015AFN0C.o CSG2015AFN0D.o CSG2015AFN0E.o CSG2015AFN0F.o CSG2015AFN10.o \
	CSG2015AFN12.o CSG2015AFN13.o CSG2015AFN14.o CSG2015AFN15.o CSG2015Alm.o CSG2015Event.o CSG2015Func.o CSG2015Jl.o CSG2015TaskFunc.o)
OBJS += $(addprefix Develop/Apps/Standard/AppBsp/,appbsp.o flats.o InitSystem.o \
	InitGRPs.o InitMPs.o root.o SysDog.o)
OBJS += $(addprefix Develop/Apps/Standard/AppBsp/CSG/,InitCSGMPs.o InitCSGSystem.o InitCSGTasks.o)

OBJS += $(addprefix Develop/Apps/Standard/StdTask/,save.o watchdog.o YXDaemon.o CtrlDaemon.o)
OBJS += $(addprefix Develop/Apps/Standard/Router/,376_2.o RouterDrv.o Zb645Fun.o ZbBase.o ZbFlags.o)
OBJS += $(addprefix Develop/Apps/Standard/Router_CSG/,RouterBase_CSG.o RouterDriver_CSG.o RouterTask_CSG.o)
OBJS += $(addprefix Develop/Apps/Standard/Lcd/StandardMode/, Std_AddMeterPara160X160.o Std_CheckPass.o Std_CycleDisplay_160x160.o Std_DeleteMeterPara_wMNo160X160.o Std_DeskTop_160X160.o \
	Std_MainMenu_160X160.o Std_MaintainMeterPara160X160.o Std_Manager.o Std_MeterDayDate.o Std_MeterMonDate.o Std_MeterReadInfo160X160.o  \
	Std_MeterSelectMp.o Std_ModeView_Set.o Std_ModifyMeterPara_wMNo160X160.o Std_OnBtn.o Std_PageSet.o Std_ParaView_Set.o Std_RealDataMenu60X160.o Std_Run_Maintain.o\
	Std_SelectTime.o Std_SetCertify.o Std_SetCommPara.o Std_SetIpPara.o Std_SetMessagePara.o Std_SetNetPara.o Std_MeterRealDate60X160.o\
	Std_SetPass.o Std_SetSysMenu.o Std_SetTime.o Std_SpecialOperate160X160.o Std_SysMenu160X160.o Std_TerminalData.o Std_TerminalNo.o\
	Std_USBFunc.o Std_ViewAlamInfo.o Std_ViewCommPara.o Std_ViewDirectData160X160.o Std_ViewIPPara.o Std_ViewMessagePara.o\
	Std_ViewMeterPara_wMno160x160.o Std_ViewNetPara.o Std_ViewNetStatus_160x160.o Std_Lcd_160X160.o  Std_ViewPositionInfo.o Std_SetPositionInfo.o\
	Std_ViewRouter160X160.o  Std_ViewSysPara_160x160.o Std_ViewYx160x160.o Std_ViewSysInfo_160x160.o Std_Console.o Std_ManageWireless.o Std_SubNodeInfo.o)
OBJS += $(addprefix Develop/Apps/Standard/Lcd/, LcdTask.o DeskTop.o CheckPassword.o DateSelect.o MeterFunction.o MeterSelect.o OnBtn.o USBFunc.o)
OBJS += $(addprefix Develop/Apps/Standard/Lcd/CSGMode/Menu/, MainMenu.o MenuDataQuery.o MeterPointMaintain.o ParaViewSet.o RealDataView.o Reboot.o RunMaintain.o \
	View_Set.o SearchMeter.o)
OBJS += $(addprefix Develop/Apps/Standard/Lcd/CSGMode/Setting/, ModifyMeterPoint.o SetAlarmNo.o SetCommPara.o SetJLPara.o SetLCD.o SetLimit.o \
	SelectTestChannel.o SetPassword.o SetTerminalNo.o SetTestChannel.o SetTime.o SetMacAddr.o SetCTSet.o SetDataFormat.o SetDMDataMode.o)
OBJS += $(addprefix Develop/Apps/Standard/Lcd/CSGMode/View/, ViewAlarmInfo.o ViewModule.o ViewMPDayData.o ViewMPHisData.o ViewMPMonData.o ViewMPRealData.o ViewCTStatus.o ViewControl.o ViewMPDirData.o)
OBJS += $(addprefix Develop/Apps/Standard/Lcd/CSGMode/CollectorEX/, ViewReadingStat.o)
OBJS += $(addprefix Develop/Apps/Standard/Lcd/CSGMode/LCTEX/,  MenuEngyMonitor.o MenuEventRecord.o MenuLosCurERC.o MenuOutPhrERC.o MenuPowerCutStat.o\
		  MenuVolERC.o MenuControl.o MenuCT.o MenuMpStatus.o \
		  ViewEngyMonitor.o\
		  ViewEvent.o ViewExcesses.o \
		  ViewSample.o \
		  ViewMPEngy.o ViewPowerCutStat.o \
		  ViewDljxStat.o ViewDydxStat.o ViewDyxxStat.o )
OBJS += project/protab.o Protocol/m645_2007/m645_2007.o \
		Protocol/mws645/mws645.o Protocol/mws30/mws30.o \
		Protocol/m645_2007/m645_Search.o	\
		Protocol/mLPK101/lpk101.o	
OBJS += $(addprefix Develop/Apps/DF6203/Sample/,HarmonyTask.o Sample.o SampleFuns.o)
OBJS += $(addprefix Develop/Apps/DF6203/Meter/,meter.o meterEnergy.o meterEvent.o meterFuns.o meterPara.o SDlt645.o SDlt2007.o)
OBJS += $(addprefix Develop/Apps/Standard/Lcd/TraceMode/,TraceDirectData.o TraceNetView.o TraceSystem.o TraceViewMp.o TraceViewYX.o TraceLcdAIInfo.o TracePopView.o)
OBJS += $(addprefix Develop/CSGWorkPlaceDebug/,DTasks.o DProgram.o SerailConfer.o)

OBJS := $(addprefix $(obj),$(OBJS))
SRCS := $(OBJS:.o=.c)

LIBS := Develop/LibSource/sys/libsys.a
LIBS += Develop/LibSource/driver/libdriver.a
LIBS += Develop/LibSource/lcdCtrl/liblcdCtrl.a
LIBS += Develop/LibSource/guiyue/libguiyue.a

LIBS := $(addprefix $(obj),$(LIBS))

SUBDIRS = Develop/dbase \
	Develop/dbase/fun \
	Develop/dbase/fun/CSG2015 \
	Develop/dbase/Para \
	Develop/dbase/Para/CSG2015 \
	Develop/Bsps/DF6203 \
	Develop/Apps/DF6203 \
	Develop/Apps/DF6203/Meter \
	Develop/Apps/DF6203/Sample \
	Develop/Apps/Standard/weihu \
	Develop/Apps/Standard/GB2008 \
	Develop/Apps/Standard/CSG2015 \
	Develop/Apps/Standard/AppBsp \
	Develop/Apps/Standard/AppBsp/CSG \
	Develop/Apps/Standard/StdTask \
	Develop/Apps/Standard/Router \
	Develop/Apps/Standard/Router_CSG \
	Develop/Apps/Standard/Lcd/StandardMode \
	Develop/Apps/Standard/Lcd \
	Develop/Apps/Standard/Lcd/CSGMode/Menu \
	Develop/Apps/Standard/Lcd/CSGMode/Setting \
	Develop/Apps/Standard/Lcd/CSGMode/View \
	Develop/Apps/Standard/Lcd/CSGMode/CollectorEX \
	Develop/Apps/Standard/Lcd/CSGMode/LCTEX \
	Develop/Apps/Standard/Lcd/TraceMode \
	Protocol/m645_2007 Protocol/mws645  \
	Protocol/mws30				\
	Protocol/mLPK101			\
	Project/					\
	Develop/CSGWorkPlaceDebug   \

.PHONY : $(LIBS) $(SUBDIRS)

LIBFLAGS := $(foreach lib,$(LIBS),$(addprefix -L,$(dir $(lib))) $(addprefix -l,$(notdir $(lib))))
LIBFLAGS := $(subst lib,,$(LIBFLAGS))
LIBFLAGS := $(subst .a,,$(LIBFLAGS))
LIBFLAGS += -lm 	

__OBJS := $(subst $(obj),,$(OBJS))
__LIBS := $(subst $(obj),,$(LIBS))

#########################################################################
#########################################################################
ALL = $(obj)df6203 

all:		$(ALL) 

$(obj)df6203:	$(OBJS) $(LIBS) $(SUBDIRS)
	$(CC) $(CFLAGS) -o df6203c $(OBJS) $(LIBFLAGS)


$(OBJS): 
		$(MAKE) -C $(subst $(obj),,$(dir $@)) $(if $(REMOTE_BUILD),$@,$(notdir $@))

$(LIBS):
		$(MAKE) -C $(dir $(subst $(obj),,$@))

$(SUBDIRS):
		$(MAKE) -C $@ all

#########################################################################
#########################################################################
#########################################################################

clean:
	find $(OBJTREE) -type f \
		\( -name 'core' -o -name '*.bak' -o -name '*~' \
		-o -name '*.o'  -o -name '*.a'  \) -print \
		| xargs rm -f

distclean:	clean
	find $(OBJTREE) -type f \( -name .depend \
		-o -name '*.srec' -o -name '*.bin' -o -name u-boot.img \) \
		-print0 \
		| xargs -0 rm -f
	rm -f $(OBJS) $(obj)*.bak 
	rm -fr $(obj)*.*~
	rm -f $(obj)df6203c 

tarball:	clean
	F=`basename $(TOPDIR)` ; cd .. ; \
	tar --force-local -cvf $$F.tar $$F; \
	rm -f $$F.tar.bz2 ; \
	bzip2 $$F.tar ; \
	mv -f $$F.tar.bz2 /usr/local/install/downloads
	

backup:
	F=`basename $(TOPDIR)` ; cd .. ; \
	gtar --force-local -zcvf `date "+$$F-%Y-%m-%d-%T.tar.gz"` $$F

#########################################################################

#########################################################################
