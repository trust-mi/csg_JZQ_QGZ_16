# Microsoft Developer Studio Project File - Name="Project" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Static Library" 0x0104

CFG=Project - Win32 Debug
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "Project.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "Project.mak" CFG="Project - Win32 Debug"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "Project - Win32 Release" (based on "Win32 (x86) Static Library")
!MESSAGE "Project - Win32 Debug" (based on "Win32 (x86) Static Library")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
# PROP Scc_ProjName ""$/DF6203_ARM9/Project", PFPAAAAA"
# PROP Scc_LocalPath "."
CPP=cl.exe
RSC=rc.exe

!IF  "$(CFG)" == "Project - Win32 Release"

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
# ADD CPP /nologo /W3 /GX /O2 /I "." /I "../include" /I "../Project/include" /I "../研发/include" /I "../研发/Flats" /I "../研发" /D "WIN32" /D "NDEBUG" /D "_MBCS" /D "_LIB" /YX /FD /c
# ADD BASE RSC /l 0x804 /d "NDEBUG"
# ADD RSC /l 0x804 /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo
# ADD LIB32 /nologo

!ELSEIF  "$(CFG)" == "Project - Win32 Debug"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "Debug"
# PROP BASE Intermediate_Dir "Debug"
# PROP BASE Target_Dir ""
# PROP Use_MFC 1
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "Debug"
# PROP Intermediate_Dir "Debug"
# PROP Target_Dir ""
# ADD BASE CPP /nologo /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_MBCS" /D "_LIB" /YX /FD /GZ /c
# ADD CPP /nologo /MTd /W3 /Gm /GX /ZI /Od /I "../VCLib/VLinux/" /I "../include" /I "../Develop/include" /I "../Develop/include/Configs" /I "../Develop/include/flats" /I "../Develop/include/os" /D "WIN32" /D "_DEBUG" /D "_MBCS" /D "_LIB" /FD /GZ /c
# SUBTRACT CPP /YX
# ADD BASE RSC /l 0x804 /d "_DEBUG"
# ADD RSC /l 0x804 /d "_DEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo
# ADD LIB32 /nologo /out:"..\libs\Project.lib"

!ENDIF 

# Begin Target

# Name "Project - Win32 Release"
# Name "Project - Win32 Debug"
# Begin Group "Include"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\include\_def.h
# End Source File
# Begin Source File

SOURCE=..\include\errid.h
# End Source File
# Begin Source File

SOURCE=..\include\gy.h
# End Source File
# Begin Source File

SOURCE=..\include\gyentry.h
# End Source File
# Begin Source File

SOURCE=..\include\m645fun.h
# End Source File
# Begin Source File

SOURCE=..\include\memid.h
# End Source File
# Begin Source File

SOURCE=..\include\module.h
# End Source File
# Begin Source File

SOURCE=..\include\ostype.h
# End Source File
# Begin Source File

SOURCE=..\include\paradef.h
# End Source File
# Begin Source File

SOURCE=..\include\undef.h
# End Source File
# Begin Source File

SOURCE=..\include\user.h
# End Source File
# Begin Source File

SOURCE=..\include\UserCfg.h
# End Source File
# Begin Source File

SOURCE=..\include\userdos.h
# End Source File
# Begin Source File

SOURCE=..\include\userfuns.h
# End Source File
# Begin Source File

SOURCE=..\include\usertime.h
# End Source File
# End Group
# Begin Group "Res"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\df6200.rc2
# End Source File
# End Group
# Begin Group "project"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\Makefile
# End Source File
# Begin Source File

SOURCE=.\protab.c
# End Source File
# End Group
# Begin Source File

SOURCE=..\config.mk
# End Source File
# Begin Source File

SOURCE=..\Makefile
# End Source File
# Begin Source File

SOURCE=..\rules.mk
# End Source File
# End Target
# End Project
