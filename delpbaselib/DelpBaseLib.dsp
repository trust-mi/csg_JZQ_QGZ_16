# Microsoft Developer Studio Project File - Name="DelpBaseLib" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Static Library" 0x0104

CFG=DelpBaseLib - Win32 Debug
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "DelpBaseLib.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "DelpBaseLib.mak" CFG="DelpBaseLib - Win32 Debug"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "DelpBaseLib - Win32 Release" (based on "Win32 (x86) Static Library")
!MESSAGE "DelpBaseLib - Win32 Debug" (based on "Win32 (x86) Static Library")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
# PROP Scc_ProjName ""$/DF6203_ARM9/DelpBaseLib", HDQAAAAA"
# PROP Scc_LocalPath "."
CPP=cl.exe
RSC=rc.exe

!IF  "$(CFG)" == "DelpBaseLib - Win32 Release"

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
# ADD CPP /nologo /W3 /GX /O2 /I "./" /I "../Develop/include" /I "../Develop/include/Flats" /I "../Develop/include/OS" /I "../Develop" /I "../include" /I "../" /D "WIN32" /D "NDEBUG" /D "_MBCS" /D "_LIB" /YX /FD /c
# ADD BASE RSC /l 0x804 /d "NDEBUG"
# ADD RSC /l 0x804 /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo
# ADD LIB32 /nologo

!ELSEIF  "$(CFG)" == "DelpBaseLib - Win32 Debug"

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
# ADD CPP /nologo /MTd /W3 /Gm /GX /ZI /Od /I "../VCLib/VLinux/" /I "./" /I "../Develop/include" /I "../Develop/include/Flats" /I "../Develop/include/OS" /I "../Develop/include/Configs" /I "../Develop" /I "../include" /I "../" /D "WIN32" /D "_DEBUG" /D "_MBCS" /D "_LIB" /FD /GZ /c
# SUBTRACT CPP /X /YX
# ADD BASE RSC /l 0x804 /d "_DEBUG"
# ADD RSC /l 0x804 /d "_DEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo
# ADD LIB32 /nologo /out:"..\Libs\DelpBaseLib.lib"

!ENDIF 

# Begin Target

# Name "DelpBaseLib - Win32 Release"
# Name "DelpBaseLib - Win32 Debug"
# Begin Group "LibSource"

# PROP Default_Filter ""
# Begin Group "sys"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\Develop\LibSource\sys\crc16.c
# End Source File
# Begin Source File

SOURCE=..\Develop\LibSource\sys\df_sprintf.c
# End Source File
# Begin Source File

SOURCE=..\Develop\LibSource\sys\file.c
# End Source File
# Begin Source File

SOURCE=..\Develop\LibSource\sys\func.c
# End Source File
# Begin Source File

SOURCE=..\Develop\LibSource\sys\jlFuns.c
# End Source File
# Begin Source File

SOURCE=..\Develop\LibSource\sys\Makefile
# End Source File
# Begin Source File

SOURCE=..\Develop\LibSource\sys\memdrv.c
# End Source File
# Begin Source File

SOURCE=..\Develop\LibSource\sys\Message.c
# End Source File
# Begin Source File

SOURCE=..\Develop\LibSource\sys\os.c
# End Source File
# Begin Source File

SOURCE=..\Develop\LibSource\sys\stream.c
# End Source File
# Begin Source File

SOURCE=..\Develop\LibSource\sys\task.c
# End Source File
# Begin Source File

SOURCE=..\Develop\LibSource\sys\time.c
# End Source File
# Begin Source File

SOURCE=..\Develop\LibSource\sys\tmf.c
# End Source File
# Begin Source File

SOURCE=..\Develop\LibSource\sys\trace.c
# End Source File
# Begin Source File

SOURCE=..\Develop\LibSource\sys\watch.c
# End Source File
# End Group
# Begin Group "driver"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\Develop\LibSource\driver\DF6203Lcd.c
# End Source File
# Begin Source File

SOURCE=..\Develop\LibSource\driver\Ethernet.c
# End Source File
# Begin Source File

SOURCE=..\Develop\LibSource\driver\hwdev.c
# End Source File
# Begin Source File

SOURCE=..\Develop\LibSource\driver\Makefile
# End Source File
# Begin Source File

SOURCE=..\Develop\LibSource\driver\ModuleDrv.c
# End Source File
# Begin Source File

SOURCE=..\Develop\LibSource\driver\ModuleDrv.h
# End Source File
# Begin Source File

SOURCE=..\Develop\LibSource\driver\ptf.c
# End Source File
# Begin Source File

SOURCE=..\Develop\LibSource\driver\serial.c
# End Source File
# Begin Source File

SOURCE=..\Develop\LibSource\driver\Uart9260.c
# End Source File
# End Group
# Begin Group "lcdCtrl"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\Develop\LibSource\lcdCtrl\AckMsgBox.c
# End Source File
# Begin Source File

SOURCE=..\Develop\LibSource\lcdCtrl\button.c
# End Source File
# Begin Source File

SOURCE=..\Develop\LibSource\lcdCtrl\checkbox.c
# End Source File
# Begin Source File

SOURCE=..\Develop\LibSource\lcdCtrl\edit.c
# End Source File
# Begin Source File

SOURCE=..\Develop\LibSource\lcdCtrl\keyboard.c
# End Source File
# Begin Source File

SOURCE=..\Develop\LibSource\lcdCtrl\lcd_base.c
# End Source File
# Begin Source File

SOURCE=..\Develop\LibSource\lcdCtrl\lcd_txt.c
# End Source File
# Begin Source File

SOURCE=..\Develop\LibSource\lcdCtrl\LcdDrv.h
# End Source File
# Begin Source File

SOURCE=..\Develop\LibSource\lcdCtrl\lcdflat.c
# End Source File
# Begin Source File

SOURCE=..\Develop\LibSource\lcdCtrl\lcdsdk.c
# End Source File
# Begin Source File

SOURCE=..\Develop\LibSource\lcdCtrl\list.c
# End Source File
# Begin Source File

SOURCE=..\Develop\LibSource\lcdCtrl\Makefile
# End Source File
# Begin Source File

SOURCE=..\Develop\LibSource\lcdCtrl\menu.c
# End Source File
# Begin Source File

SOURCE=..\Develop\LibSource\lcdCtrl\msgbox.c
# End Source File
# Begin Source File

SOURCE=..\Develop\LibSource\lcdCtrl\screen.c
# End Source File
# Begin Source File

SOURCE=..\Develop\LibSource\lcdCtrl\selectbox.c
# End Source File
# Begin Source File

SOURCE=..\Develop\LibSource\lcdCtrl\win.c
# End Source File
# Begin Source File

SOURCE=..\Develop\LibSource\lcdCtrl\win.h
# End Source File
# End Group
# Begin Group "guiyue"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\Develop\LibSource\guiyue\cgy.c
# End Source File
# Begin Source File

SOURCE=..\Develop\LibSource\guiyue\flags.c
# End Source File
# Begin Source File

SOURCE=..\Develop\LibSource\guiyue\gydbase.c
# End Source File
# Begin Source File

SOURCE=..\Develop\LibSource\guiyue\gyswitch.c
# End Source File
# Begin Source File

SOURCE=..\Develop\LibSource\guiyue\m645fun.c
# End Source File
# Begin Source File

SOURCE=..\Develop\LibSource\guiyue\Makefile
# End Source File
# Begin Source File

SOURCE=..\Develop\LibSource\guiyue\ondriver.c
# End Source File
# Begin Source File

SOURCE=..\Develop\LibSource\guiyue\rxmonitor.c
# End Source File
# End Group
# End Group
# End Target
# End Project
