#if(0)///////////////////////////////////////////////////////////////
//	文 件 名 : LcdTask.c 
//	文件功能 : LCD启动任务
//	作    者 : 孙宏伟
//	创建时间 : 2015年02月05日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 :
/*	历史记录 :
zd  2015年9月30日 增加告警界面的调用
*/ 
#endif///////////////////////////////////////////////////////////////
#include "Flats.h" 
#if(MD_CSG2015)
static void OnTimeOut(HPARA hNULL,DWORD dwTimeID);
extern BOOL Open_DeskTop(void);
extern void OpenBackLight(void);
extern void CloseBackLight(void);
extern DWORD GetKeyIdleTm(void);
extern void ReadKey(void);
extern BOOL GetCanAutoClose(void);
extern void CloseAllWin(void);
extern void TraceLcdSysInfo();
extern void TraceMeterSelectMp();
extern void TraceLcdYX();
extern void TraceLcdNetInfo();
extern void TraceLcdAIInfo();
extern BYTE gbyLcdTrace;
extern BOOL bTraceShow;
extern WORD	BackLightOpenCnt;

void TK_LCD(void)
{
	OS_OnCommand(MCMD_ONTIMEOUT,(HPARA)OnTimeOut);
	OS_SetTimer(MTID_USER,100);//设置定时器,100ms
	OpenBackLight();	//开背光灯
	Open_DeskTop();
	OS_Run();
}
//出场检测用
void OpenTraceLcd(void)
{
	if (bTraceShow)
		return;
#if(MT_MODULE == MT_DF6203_JZQ)
	if (gbyLcdTrace==BIT2)
	{
		TraceLcdSysInfo();
		bTraceShow=TRUE;
	}
#endif
#if(MAX_YX_INPUT)	
	if (gbyLcdTrace==BIT3)
	{
		TraceLcdYX();
		bTraceShow=TRUE;
	}
#endif
#if(MT_MODULE == MT_DF6203_JZQ)	
	if (gbyLcdTrace==BIT4)
	{
		TraceMeterSelectMp();
		bTraceShow=TRUE;
	}
#endif
	if (gbyLcdTrace==BIT5)
	{
		Open_DeskTop();
		bTraceShow=TRUE;
	}
	if (gbyLcdTrace==BIT6)
	{
		TraceLcdNetInfo();
		bTraceShow=TRUE;
	}
	if (gbyLcdTrace==BIT7)
	{
		TraceLcdAIInfo();
		bTraceShow=TRUE;
	}
}

void OnTimeOut(HPARA hNULL,DWORD dwTimeID)
{
static BYTE Cnt=0;
DWORD dwIdle=0;

	OpenTraceLcd();
	ReadKey();
	dwIdle = GetKeyIdleTm();
	if (dwIdle>=60000 && GetCanAutoClose())
	{
		CloseAllWin();
	}
	if( ((++Cnt)%5) == 0 )
	{
#if((MD_CSG2015)&&(MT_MODULE == MT_DF6203_FK))
		if((Cnt & BIT0)/*&&((DWORD)(gdwRunCount-dwLastKeyTime) > 60000)*/)
			almAlarmDaemon();
#endif
		WinOnTimeOut();
		if(!BackLightIsOn())
		{
			return;
		}
		if(++BackLightOpenCnt>120)	
		{		
			CloseBackLight();
			return;
		}
	}
}
#endif