# Microsoft Developer Studio Project File - Name="DelpSecondLib" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Static Library" 0x0104

CFG=DelpSecondLib - Win32 Debug
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "DelpSecondLib.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "DelpSecondLib.mak" CFG="DelpSecondLib - Win32 Debug"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "DelpSecondLib - Win32 Release" (based on "Win32 (x86) Static Library")
!MESSAGE "DelpSecondLib - Win32 Debug" (based on "Win32 (x86) Static Library")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
# PROP Scc_ProjName ""$/DF6203_ARM9/DelpSecondLib", NFPAAAAA"
# PROP Scc_LocalPath "."
CPP=cl.exe
RSC=rc.exe

!IF  "$(CFG)" == "DelpSecondLib - Win32 Release"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "Release"
# PROP BASE Intermediate_Dir "Release"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "Release"
# PROP Intermediate_Dir "Release"
# PROP Target_Dir ""
# ADD BASE CPP /nologo /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_MBCS" /D "_LIB" /YX /FD /c
# ADD CPP /nologo /W3 /GX /O2 /I "." /I "../" /I "../include" /I "../Develop" /I "../Develop/include" /I "../Develop/include/Flats" /I "../Develop/include/OS" /D "WIN32" /D "NDEBUG" /D "_MBCS" /D "_LIB" /YX /FD /c
# ADD BASE RSC /l 0x804 /d "NDEBUG"
# ADD RSC /l 0x804 /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo
# ADD LIB32 /nologo

!ELSEIF  "$(CFG)" == "DelpSecondLib - Win32 Debug"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "Debug"
# PROP BASE Intermediate_Dir "Debug"
# PROP BASE Target_Dir ""
# PROP Use_MFC 1
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "..\output\obj"
# PROP Intermediate_Dir "..\output\obj"
# PROP Target_Dir ""
# ADD BASE CPP /nologo /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_MBCS" /D "_LIB" /YX /FD /GZ /c
# ADD CPP /nologo /MTd /W3 /Gm /GX /ZI /Od /I "../VCLib/VLinux/" /I "." /I "../" /I "../include" /I "../Develop" /I "../Develop/include" /I "../Develop/include/Configs" /I "../Develop/include/Flats" /I "../Develop/include/OS" /I "../develop/lcd" /D "WIN32" /D "_DEBUG" /D "_MBCS" /D "_LIB" /FD /GZ /c
# SUBTRACT CPP /YX
# ADD BASE RSC /l 0x804 /d "_DEBUG"
# ADD RSC /l 0x804 /d "_DEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo
# ADD LIB32 /nologo /out:"..\libs\DelpSecondLib.lib"

!ENDIF 

# Begin Target

# Name "DelpSecondLib - Win32 Release"
# Name "DelpSecondLib - Win32 Debug"
# Begin Group "Include"

# PROP Default_Filter ""
# Begin Group "Flats"

# PROP Default_Filter ""
# Begin Source File

SOURCE="..\Develop\include\Flats\cgy.h"
# End Source File
# Begin Source File

SOURCE="..\Develop\include\Flats\DbFlat.h"
# End Source File
# Begin Source File

SOURCE="..\Develop\include\Flats\dosflat.h"
# End Source File
# Begin Source File

SOURCE=..\Develop\include\Flats\ESAMFuns.h
# End Source File
# Begin Source File

SOURCE="..\Develop\include\Flats\fkflat.h"
# End Source File
# Begin Source File

SOURCE="..\Develop\include\Flats\funFlat.h"
# End Source File
# Begin Source File

SOURCE="..\Develop\include\Flats\grp.h"
# End Source File
# Begin Source File

SOURCE="..\Develop\include\Flats\grpPara.h"
# End Source File
# Begin Source File

SOURCE="..\Develop\include\Flats\hwflat.h"
# End Source File
# Begin Source File

SOURCE="..\Develop\include\Flats\jlFuns.h"
# End Source File
# Begin Source File

SOURCE="..\Develop\include\Flats\lcdflat.h"
# End Source File
# Begin Source File

SOURCE="..\Develop\include\Flats\mp.h"
# End Source File
# Begin Source File

SOURCE="..\Develop\include\Flats\mpPara.h"
# End Source File
# Begin Source File

SOURCE="..\Develop\include\Flats\os.h"
# End Source File
# Begin Source File

SOURCE="..\Develop\include\Flats\osflat.h"
# End Source File
# Begin Source File

SOURCE="..\Develop\include\Flats\portflat.h"
# End Source File
# Begin Source File

SOURCE="..\Develop\include\Flats\riflat.h"
# End Source File
# Begin Source File

SOURCE="..\Develop\include\Flats\sysData.h"
# End Source File
# Begin Source File

SOURCE="..\Develop\include\Flats\sysEvent.h"
# End Source File
# Begin Source File

SOURCE="..\Develop\include\Flats\sysPara.h"
# End Source File
# Begin Source File

SOURCE="..\Develop\include\Flats\taskPara.h"
# End Source File
# Begin Source File

SOURCE="..\Develop\include\Flats\tk.h"
# End Source File
# End Group
# Begin Group "Configs"

# PROP Default_Filter ""
# Begin Source File

SOURCE="..\Develop\include\Configs\ABC_DF6203.h"
# End Source File
# Begin Source File

SOURCE="..\Develop\include\Configs\CFG_DF6203.h"
# End Source File
# Begin Source File

SOURCE="..\Develop\include\Configs\DF6203Cfg.h"
# End Source File
# Begin Source File

SOURCE="..\Develop\include\Configs\UsrCustomCfg.h"
# End Source File
# End Group
# Begin Source File

SOURCE="..\Develop\include\appbsp.h"
# End Source File
# Begin Source File

SOURCE="..\Develop\include\appcfg.h"
# End Source File
# Begin Source File

SOURCE="..\Develop\include\Flats.h"
# End Source File
# Begin Source File

SOURCE="..\Develop\include\SysDef.h"
# End Source File
# End Group
# Begin Group "Dbase"

# PROP Default_Filter ""
# Begin Group "Func"

# PROP Default_Filter ""
# Begin Group "CSG2015 No. 2"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\Develop\dbase\fun\CSG2015\Makefile
# End Source File
# Begin Source File

SOURCE=..\Develop\dbase\fun\CSG2015\mpCSGEvent.c
# End Source File
# Begin Source File

SOURCE=..\Develop\dbase\fun\CSG2015\mpCSGhis.c
# End Source File
# Begin Source File

SOURCE=..\Develop\dbase\fun\CSG2015\mpCSGReal.c
# End Source File
# Begin Source File

SOURCE=..\Develop\dbase\fun\CSG2015\sysCSGFuncs.c
# End Source File
# Begin Source File

SOURCE=..\Develop\dbase\fun\CSG2015\taskCSGReal.c
# End Source File
# Begin Source File

SOURCE="..\Develop\dbase\fun\CSG2015\直流模拟量通信协议及采集原理图 - V1.0.doc"
# End Source File
# End Group
# Begin Group "GB2008 No. 2"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\Develop\dbase\fun\GB2008\mpGDWDBEx.c
# End Source File
# Begin Source File

SOURCE=..\Develop\dbase\fun\GB2008\mpGDWEvent.c
# End Source File
# Begin Source File

SOURCE=..\Develop\dbase\fun\GB2008\sysGDWFuncs.c
# End Source File
# End Group
# Begin Source File

SOURCE="..\Develop\dbase\fun\grpHis.c"
# End Source File
# Begin Source File

SOURCE="..\Develop\dbase\fun\grpReal.c"
# End Source File
# Begin Source File

SOURCE=..\Develop\dbase\fun\Makefile
# End Source File
# Begin Source File

SOURCE="..\Develop\dbase\fun\mphis.c"
# End Source File
# Begin Source File

SOURCE="..\Develop\dbase\fun\mpReal.c"
# End Source File
# Begin Source File

SOURCE="..\Develop\dbase\fun\sysai.c"
# End Source File
# Begin Source File

SOURCE="..\Develop\dbase\fun\sysaihis.c"
# End Source File
# End Group
# Begin Group "Para"

# PROP Default_Filter ""
# Begin Group "CSG2015"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\Develop\dbase\Para\CSG2015\Makefile
# End Source File
# Begin Source File

SOURCE=..\Develop\dbase\Para\CSG2015\mpCSGPara.c
# End Source File
# Begin Source File

SOURCE=..\Develop\dbase\Para\CSG2015\sysCSG.c
# End Source File
# Begin Source File

SOURCE=..\Develop\dbase\Para\CSG2015\taskCSGPara.c
# End Source File
# End Group
# Begin Group "GB2008 No. 1"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\Develop\dbase\Para\GB2008\mpGDWPara.c
# End Source File
# Begin Source File

SOURCE=..\Develop\dbase\Para\GB2008\sysGDW.c
# End Source File
# End Group
# Begin Source File

SOURCE="..\Develop\dbase\Para\grpPara.c"
# End Source File
# Begin Source File

SOURCE=..\Develop\dbase\Para\Makefile
# End Source File
# Begin Source File

SOURCE="..\Develop\dbase\Para\mpPara.c"
# End Source File
# Begin Source File

SOURCE="..\Develop\dbase\Para\sysPara.c"
# End Source File
# End Group
# Begin Source File

SOURCE=..\Develop\dbase\dbf.c
# End Source File
# Begin Source File

SOURCE=..\Develop\dbase\Makefile
# End Source File
# End Group
# Begin Group "WeiHu"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\Develop\Apps\Standard\weihu\Makefile
# End Source File
# Begin Source File

SOURCE="..\Develop\Apps\Standard\weihu\weihu.c"
# End Source File
# Begin Source File

SOURCE="..\Develop\Apps\Standard\weihu\weihu.h"
# End Source File
# Begin Source File

SOURCE="..\Develop\Apps\Standard\weihu\weihur.c"
# End Source File
# Begin Source File

SOURCE="..\Develop\Apps\Standard\weihu\weihut.c"
# End Source File
# Begin Source File

SOURCE="..\Develop\Apps\Standard\weihu\whcode.h"
# End Source File
# End Group
# Begin Group "Lcd"

# PROP Default_Filter ""
# Begin Group "TraceMode"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\TraceMode\Makefile
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\TraceMode\TraceDirectData.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\TraceMode\TraceLcdAIInfo.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\TraceMode\TraceNetView.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\TraceMode\TracePopView.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\TraceMode\TraceSystem.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\TraceMode\TraceViewMp.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\TraceMode\TraceViewYX.c
# End Source File
# End Group
# Begin Group "StandardMode"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\StandardMode\Makefile
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\StandardMode\Std_AddMeterPara160X160.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\StandardMode\Std_CheckPass.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\StandardMode\Std_Console.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\StandardMode\Std_CycleDisplay_160x160.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\StandardMode\Std_DeleteMeterPara_wMNo160X160.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\StandardMode\Std_DeskTop_160X160.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\StandardMode\Std_Lcd_160X160.C
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\StandardMode\Std_MainMenu_160X160.C
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\StandardMode\Std_MaintainMeterPara160X160.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\StandardMode\Std_Manager.C
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\StandardMode\Std_ManageWireless.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\StandardMode\Std_MeterDayDate.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\StandardMode\Std_MeterMonDate.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\StandardMode\Std_MeterReadInfo160X160.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\StandardMode\Std_MeterRealDate60X160.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\StandardMode\Std_MeterSelectMp.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\StandardMode\Std_ModeView_Set.C
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\StandardMode\Std_ModifyMeterPara_wMNo160X160.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\StandardMode\Std_OnBtn.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\StandardMode\Std_PageSet.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\StandardMode\Std_ParaView_Set.C
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\StandardMode\Std_RealDataMenu60X160.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\StandardMode\Std_Run_Maintain.C
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\StandardMode\Std_SelectTime.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\StandardMode\Std_SetCertify.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\StandardMode\Std_SetCommPara.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\StandardMode\Std_SetIpPara.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\StandardMode\Std_SetMessagePara.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\StandardMode\Std_SetNetPara.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\StandardMode\Std_SetPass.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\StandardMode\Std_SetPositionInfo.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\StandardMode\Std_SetSysMenu.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\StandardMode\Std_SetTime.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\StandardMode\Std_SpecialOperate160X160.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\StandardMode\Std_SubNodeInfo.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\StandardMode\Std_SysMenu160X160.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\StandardMode\Std_TerminalData.C
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\StandardMode\Std_TerminalNo.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\StandardMode\Std_USBFunc.C
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\StandardMode\Std_ViewAlamInfo.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\StandardMode\Std_ViewCommPara.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\StandardMode\Std_ViewDirectData160X160.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\StandardMode\Std_ViewIPPara.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\StandardMode\Std_ViewMessagePara.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\StandardMode\Std_ViewMeterPara_wMno160x160.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\StandardMode\Std_ViewNetPara.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\StandardMode\Std_ViewNetStatus_160x160.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\StandardMode\Std_ViewPositionInfo.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\StandardMode\Std_ViewRouter160X160.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\StandardMode\Std_ViewSysInfo_160x160.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\StandardMode\Std_ViewSysPara_160x160.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\StandardMode\Std_ViewYx160x160.c
# End Source File
# End Group
# Begin Group "CSGMode"

# PROP Default_Filter "南网液晶模式"
# Begin Group "Menu"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\CSGMode\Menu\MainMenu.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\CSGMode\Menu\Makefile
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\CSGMode\Menu\MenuDataQuery.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\CSGMode\Menu\MeterPointMaintain.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\CSGMode\Menu\ParaViewSet.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\CSGMode\Menu\RealDataView.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\CSGMode\Menu\Reboot.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\CSGMode\Menu\RunMaintain.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\CSGMode\Menu\SearchMeter.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\CSGMode\Menu\View_Set.c
# End Source File
# End Group
# Begin Group "Setting"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\CSGMode\Setting\Makefile
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\CSGMode\Setting\ModifyMeterPoint.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\CSGMode\Setting\SelectTestChannel.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\CSGMode\Setting\SetAlarmNo.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\CSGMode\Setting\SetCommPara.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\CSGMode\Setting\SetCTSet.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\CSGMode\Setting\SetDataFormat.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\CSGMode\Setting\SetDMDataMode.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\CSGMode\Setting\SetJLPara.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\CSGMode\Setting\SetLCD.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\CSGMode\Setting\SetLimit.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\CSGMode\Setting\SetMacAddr.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\CSGMode\Setting\SetPassword.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\CSGMode\Setting\SetTerminalNo.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\CSGMode\Setting\SetTestChannel.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\CSGMode\Setting\SetTime.c
# End Source File
# End Group
# Begin Group "View"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\CSGMode\View\Makefile
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\CSGMode\View\ViewAlarmInfo.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\CSGMode\View\ViewControl.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\CSGMode\View\ViewCTStatus.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\CSGMode\View\ViewModule.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\CSGMode\View\ViewMPDayData.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\CSGMode\View\ViewMPDirData.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\CSGMode\View\ViewMPHisData.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\CSGMode\View\ViewMPMonData.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\CSGMode\View\ViewMPRealData.c
# End Source File
# End Group
# Begin Group "CollectorEX"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\CSGMode\CollectorEX\Makefile
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\CSGMode\CollectorEX\ViewReadingStat.c
# End Source File
# End Group
# Begin Group "LCTEX"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\CSGMode\LCTEX\Makefile
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\CSGMode\LCTEX\MenuControl.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\CSGMode\LCTEX\MenuCT.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\CSGMode\LCTEX\MenuEngyMonitor.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\CSGMode\LCTEX\MenuEventRecord.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\CSGMode\LCTEX\MenuLosCurERC.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\CSGMode\LCTEX\MenuMpStatus.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\CSGMode\LCTEX\MenuOutPhrERC.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\CSGMode\LCTEX\MenuPowerCutStat.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\CSGMode\LCTEX\MenuVolERC.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\CSGMode\LCTEX\ViewDljxStat.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\CSGMode\LCTEX\ViewDydxStat.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\CSGMode\LCTEX\ViewDyxxStat.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\CSGMode\LCTEX\ViewEngyMonitor.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\CSGMode\LCTEX\ViewEvent.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\CSGMode\LCTEX\ViewExcesses.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\CSGMode\LCTEX\ViewMPEngy.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\CSGMode\LCTEX\ViewPowerCutStat.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\CSGMode\LCTEX\ViewSample.c
# End Source File
# End Group
# End Group
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\CheckPassword.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\DateSelect.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\DeskTop.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\LCDcfg.h
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\LcdTask.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\Makefile
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\MeterFunction.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\MeterSelect.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\OnBtn.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Lcd\USBFunc.C
# End Source File
# End Group
# Begin Group "ProtocolOK"

# PROP Default_Filter ""
# Begin Group "MWS645"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\Protocol\mws645\Makefile
# End Source File
# Begin Source File

SOURCE="..\Protocol\mws645\mws645.c"
# End Source File
# Begin Source File

SOURCE="..\Protocol\mws645\mws645.h"
# End Source File
# Begin Source File

SOURCE="..\Protocol\mws645\mwscode.h"
# End Source File
# Begin Source File

SOURCE="..\Protocol\mws645\多功能电能表通信规约DLT-645.doc"
# End Source File
# End Group
# Begin Group "MWS30"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\Protocol\mws30\Makefile
# End Source File
# Begin Source File

SOURCE="..\Protocol\mws30\mws30.c"
# End Source File
# Begin Source File

SOURCE="..\Protocol\mws30\mws30.h"
# End Source File
# Begin Source File

SOURCE="..\Protocol\mws30\mws30Code.h"
# End Source File
# End Group
# Begin Group "MZFB446"

# PROP Default_Filter ""
# Begin Source File

SOURCE="..\Protocol\mzfb446\mzfb446.c"
# End Source File
# Begin Source File

SOURCE="..\Protocol\mzfb446\mzfb446.h"
# End Source File
# Begin Source File

SOURCE="..\Protocol\mzfb446\MZFxx.ini"
# End Source File
# End Group
# Begin Group "M645_2007"

# PROP Default_Filter ""
# Begin Source File

SOURCE="..\Protocol\m645_2007\m645_2007.c"
# End Source File
# Begin Source File

SOURCE="..\Protocol\m645_2007\m645_2007.h"
# End Source File
# Begin Source File

SOURCE="..\Protocol\m645_2007\m645_2007code.h"
# End Source File
# Begin Source File

SOURCE=..\Protocol\m645_2007\m645_Search.c
# End Source File
# Begin Source File

SOURCE=..\Protocol\m645_2007\Makefile
# End Source File
# End Group
# Begin Group "MBJ645S"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\Protocol\MBJ645S\MBJ645S.c
# End Source File
# Begin Source File

SOURCE=..\Protocol\MBJ645S\MBJ645S.h
# End Source File
# Begin Source File

SOURCE=..\Protocol\MBJ645S\MBJ645Scode.h
# End Source File
# End Group
# Begin Group "mhb645"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\Protocol\mhb645\MHB645.c
# End Source File
# Begin Source File

SOURCE=..\Protocol\mhb645\MHB645.h
# End Source File
# End Group
# Begin Group "mLPK101"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\Protocol\mLPK101\lpk101.c
# End Source File
# Begin Source File

SOURCE=..\Protocol\mLPK101\lpk101.h
# End Source File
# Begin Source File

SOURCE=..\Protocol\mLPK101\Makefile
# End Source File
# End Group
# Begin Group "MMODBUS"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\Protocol\MMODBUS\Makefile
# End Source File
# Begin Source File

SOURCE=..\Protocol\MMODBUS\MODBUS.c
# End Source File
# Begin Source File

SOURCE=..\Protocol\MMODBUS\MODBUS.h
# End Source File
# End Group
# End Group
# Begin Group "Bsps"

# PROP Default_Filter ""
# Begin Group "DF6203"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\Develop\Bsps\DF6203\boarddrv_DF6203.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Bsps\DF6203\Makefile
# End Source File
# End Group
# End Group
# Begin Group "Apps"

# PROP Default_Filter ""
# Begin Group "DF6203 No. 1"

# PROP Default_Filter ""
# Begin Group "Sample"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\Develop\Apps\DF6203\Sample\HarmonyTask.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\DF6203\Sample\Harmonytask.h
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\DF6203\Sample\Makefile
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\DF6203\Sample\Sample.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\DF6203\Sample\Sample.h
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\DF6203\Sample\SampleFuns.c
# End Source File
# End Group
# Begin Group "Meter"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\Develop\Apps\DF6203\Meter\Makefile
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\DF6203\Meter\meter.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\DF6203\Meter\meter.h
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\DF6203\Meter\meterEnergy.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\DF6203\Meter\meterEvent.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\DF6203\Meter\meterEvent.h
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\DF6203\Meter\meterFuns.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\DF6203\Meter\meterFuns.h
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\DF6203\Meter\meterPara.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\DF6203\Meter\meterPara.h
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\DF6203\Meter\SDlt2007.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\DF6203\Meter\SDlt2007.h
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\DF6203\Meter\SDlt645.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\DF6203\Meter\SDlt645.h
# End Source File
# End Group
# Begin Source File

SOURCE=..\Develop\Apps\DF6203\App_DF6203.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\DF6203\appbsp_DF6203.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\DF6203\appbspcfg_DF6203.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\DF6203\key_DF6203.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\DF6203\Makefile
# End Source File
# End Group
# Begin Group "Standard"

# PROP Default_Filter ""
# Begin Group "GB2008"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\Develop\Apps\Standard\GB2008\ESAMFuns.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\GB2008\GB2008.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\GB2008\GB2008.h
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\GB2008\GB2008AFN00.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\GB2008\GB2008AFN00.h
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\GB2008\GB2008AFN01.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\GB2008\GB2008AFN01.h
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\GB2008\GB2008AFN02.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\GB2008\GB2008AFN02.h
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\GB2008\GB2008AFN03.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\GB2008\GB2008AFN03.h
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\GB2008\GB2008AFN04.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\GB2008\GB2008AFN04.h
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\GB2008\GB2008AFN05.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\GB2008\GB2008AFN05.h
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\GB2008\GB2008AFN06.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\GB2008\GB2008AFN06.h
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\GB2008\GB2008AFN08.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\GB2008\GB2008AFN08.h
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\GB2008\GB2008AFN09.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\GB2008\GB2008AFN09.h
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\GB2008\GB2008AFN0A.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\GB2008\GB2008AFN0A.h
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\GB2008\GB2008AFN0B.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\GB2008\GB2008AFN0B.h
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\GB2008\GB2008AFN0C.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\GB2008\GB2008AFN0C.h
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\GB2008\GB2008AFN0D.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\GB2008\GB2008AFN0D.h
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\GB2008\GB2008AFN0E.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\GB2008\GB2008AFN0E.h
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\GB2008\GB2008AFN0F.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\GB2008\GB2008AFN0F.h
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\GB2008\GB2008AFN10.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\GB2008\GB2008AFN10.h
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\GB2008\GB2008AFN12.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\GB2008\GB2008AFN12.h
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\GB2008\GB2008AFNF0.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\GB2008\GB2008AFNF0.h
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\GB2008\GB2008Alm.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\GB2008\GB2008Base.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\GB2008\GB2008Base.h
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\GB2008\GB2008DataDef.h
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\GB2008\GB2008Funs.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\GB2008\GB2008Funs.h
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\GB2008\GB2008Include.h
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\GB2008\Makefile
# End Source File
# End Group
# Begin Group "AppBsp"

# PROP Default_Filter ""
# Begin Group "CSG"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\Develop\Apps\Standard\AppBsp\CSG\InitCSGMPs.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\AppBsp\CSG\InitCSGSystem.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\AppBsp\CSG\InitCSGTasks.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\AppBsp\CSG\Makefile
# End Source File
# End Group
# Begin Group "GDW"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\Develop\Apps\Standard\AppBsp\GDW\InitGDWMPs.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\AppBsp\GDW\InitGDWSystem.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\AppBsp\GDW\InitGDWTasks.c
# End Source File
# End Group
# Begin Source File

SOURCE=..\Develop\Apps\Standard\AppBsp\appbsp.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\AppBsp\flats.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\AppBsp\InitGRPs.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\AppBsp\InitMPs.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\AppBsp\InitSystem.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\AppBsp\Makefile
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\AppBsp\root.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\AppBsp\SysDog.c
# End Source File
# End Group
# Begin Group "StdTask"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\Develop\Apps\Standard\StdTask\CtrlDaemon.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\StdTask\Makefile
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\StdTask\save.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\StdTask\watchdog.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\StdTask\YXDaemon.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\StdTask\YXDaemon.h
# End Source File
# End Group
# Begin Group "Router"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Router\376_2.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Router\376_2.h
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Router\Makefile
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Router\RouterDrv.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Router\RouterDrv.h
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Router\Zb645Fun.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Router\ZbBase.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Router\ZbDef.h
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Router\ZbFlags.c
# End Source File
# End Group
# Begin Group "CSG2015 No. 1"

# PROP Default_Filter ""
# Begin Group "文档"

# PROP Default_Filter ""
# Begin Source File

SOURCE="..\Develop\Apps\Standard\CSG2015\文档\南网AFN与信息点标志和数据标志关系.docx"
# End Source File
# Begin Source File

SOURCE="..\Develop\Apps\Standard\CSG2015\文档\南网规约设计文档.docx"
# End Source File
# Begin Source File

SOURCE="..\Develop\Apps\Standard\CSG2015\文档\中国南方电网有限责任公司低压电力用户集中抄表系统集中器技术规范.doc"
# End Source File
# Begin Source File

SOURCE="..\Develop\Apps\Standard\CSG2015\文档\中国南方电网有限责任公司计量自动化终端上行通信规约.doc"
# End Source File
# End Group
# Begin Source File

SOURCE=..\Develop\Apps\Standard\CSG2015\CSG2015.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\CSG2015\CSG2015.h
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\CSG2015\CSG2015AFN00.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\CSG2015\CSG2015AFN00.h
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\CSG2015\CSG2015AFN02.h
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\CSG2015\CSG2015AFN04.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\CSG2015\CSG2015AFN04.h
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\CSG2015\CSG2015AFN0A.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\CSG2015\CSG2015AFN0A.h
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\CSG2015\CSG2015AFN0C.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\CSG2015\CSG2015AFN0C.h
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\CSG2015\CSG2015AFN0D.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\CSG2015\CSG2015AFN0D.h
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\CSG2015\CSG2015AFN0E.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\CSG2015\CSG2015AFN0E.h
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\CSG2015\CSG2015AFN0F.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\CSG2015\CSG2015AFN0F.h
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\CSG2015\CSG2015AFN10.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\CSG2015\CSG2015AFN10.h
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\CSG2015\CSG2015AFN12.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\CSG2015\CSG2015AFN12.h
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\CSG2015\CSG2015AFN13.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\CSG2015\CSG2015AFN13.h
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\CSG2015\CSG2015AFN14.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\CSG2015\CSG2015AFN14.h
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\CSG2015\CSG2015AFN15.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\CSG2015\CSG2015AFN15.h
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\CSG2015\CSG2015Alm.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\CSG2015\CSG2015DDef.h
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\CSG2015\CSG2015DSDef.h
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\CSG2015\CSG2015Event.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\CSG2015\CSG2015Func.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\CSG2015\CSG2015Func.h
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\CSG2015\CSG2015Jl.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\CSG2015\CSG2015TaskFunc.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\CSG2015\CSG2015TDef.h
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\CSG2015\Makefile
# End Source File
# End Group
# Begin Group "Router_CSG"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Router_CSG\Makefile
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Router_CSG\RouterBase_CSG.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Router_CSG\RouterDriver_CSG.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Router_CSG\RouterDriver_CSG.h
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Router_CSG\RouterTask_CSG.c
# End Source File
# Begin Source File

SOURCE=..\Develop\Apps\Standard\Router_CSG\RouterTask_CSG.h
# End Source File
# End Group
# End Group
# End Group
# Begin Group "CSGWorkPlaceDebug"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\Develop\CSGWorkPlaceDebug\DProgram.c
# End Source File
# Begin Source File

SOURCE=..\Develop\CSGWorkPlaceDebug\DTasks.c
# End Source File
# Begin Source File

SOURCE=..\Develop\CSGWorkPlaceDebug\Makefile
# End Source File
# Begin Source File

SOURCE=..\Develop\CSGWorkPlaceDebug\SerailConfer.c
# End Source File
# Begin Source File

SOURCE=..\Develop\CSGWorkPlaceDebug\WDebug.h
# End Source File
# End Group
# End Target
# End Project
