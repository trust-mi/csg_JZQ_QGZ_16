#include "Flats.h"
#if(LCD_SHOW_MODE==LSM_STD)
extern void OpenLCD(void);
extern BOOL Open_DeskTop(void);
extern void OpenBackLight(void);
extern void CloseBackLight(void);
extern DWORD GetKeyIdleTm(void);
extern void ReadKey(void);
#if (CYCLE_DISP==YES)
extern void CycleDisp(BOOL bDisp);
#endif
extern WORD	BackLightOpenCnt;
extern BYTE gbyKey;
static void OnTimeOut(HPARA hNULL,DWORD dwTimeID);
extern BOOL GetCanAutoClose(void);
extern void CloseAllWin(void);
BOOL EnablePopWin = FALSE;	//是否允许弹出信息窗口标志
extern void TraceLcdSysInfo();
extern void TraceMeterSelectMp();
extern void TraceLcdYX();
extern void TraceLcdNetInfo();
extern void TraceLcdAIInfo();
extern BYTE gbyLcdTrace;
extern BOOL bTraceShow;

void TK_LCD(void)
{
	OS_OnCommand(MCMD_ONTIMEOUT,(HPARA)OnTimeOut);
	OS_SetTimer(MTID_USER,100);//设置定时器,100ms
	OpenBackLight();	//开背光灯
	Open_DeskTop();
	OS_Run();
}

void OpenTraceLcd(void)
{
	if (bTraceShow)
		return;
	if (gbyLcdTrace==BIT2)
	{
		TraceLcdSysInfo();
		bTraceShow=TRUE;
	}
	if (gbyLcdTrace==BIT3)
	{
		TraceLcdYX();
		bTraceShow=TRUE;
	}
	if (gbyLcdTrace==BIT4)
	{
		TraceMeterSelectMp();
		bTraceShow=TRUE;
	}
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
#if(CYCLE_DISP)	
		if (!bTraceShow)
			CycleDisp(TRUE);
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
#else
		if(!BackLightIsOn())
		{
			return;
		}
		if(++BackLightOpenCnt>120)	
		{		
			CloseBackLight();
			return;
		}
		WinOnTimeOut();
#endif
	}
}
#endif
