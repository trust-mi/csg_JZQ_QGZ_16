///////////////////////////////////////////////////////////////
//	文 件 名 :appbsp.c
//	文件功能 :
//	作    者 : 吴成谱
//	创建时间 : 2004年4月22日
//	项目名称 ：vcLib
//	操作系统 : 
//	备    注 :
//	历史记录： : 
///////////////////////////////////////////////////////////////
#include "Flats.h"
extern void TK_SysDog(void);

///////////////////////////////////////////////////////////////
//	函 数 名 : CreateSysTask
//	函数功能 : 创建APP系统级任务
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月3日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void CreateSysTask2(void)
{
TTKI TKI;

	TKI.ihPort = NULLP;
	//加载系统监控任务
	TKI.idwStackSize= 4096;
	TKI.ifTaskEntry	= TK_SysDog;
	TKI.iPri	= MTPRI_SYSDOG;
	TKI.iszName = "SysDog";
	InstallTask(&TKI);
	//先加载系统必需要加的任务，如LCD
	InstallUserTask();
}

///////////////////////////////////////////////////////////////
//	函 数 名 : SystemReset
//	函数功能 : 系统复位
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月3日
//	返 回 值 : void
//	参数说明 : char *Msg  复位原因
///////////////////////////////////////////////////////////////
void SystemReset(char *Msg)
{
	ReqRebootSystem();
	Trace(Msg);
	RstDogOn();
}
