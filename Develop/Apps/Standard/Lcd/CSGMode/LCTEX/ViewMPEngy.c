///////////////////////////////////////////////////////////////
//	文 件 名 : ViewMPEngy.c 
//	文件功能 : 查看当前电量
//	作    者 : 孙宏伟
//	创建时间 : 
//	项目名称 ：版本管理
//	操作系统 : 
//	备    注 : 
//	历史记录 : 
///////////////////////////////////////////////////////////////
#include "Flats.h"
#if(LCD_SHOW_MODE==LSM_CSG_LCT)
extern WORD g_LCDMPNo;
extern DWORD g_dwLcdMins;
extern void OnCycleKey(HPARA hPara,DWORD dwkey);
extern BOOL mp_CSGGetMPPara(WORD wMPNo,DWORD dwFlag,DWORD *pPara);
static void OnPaint(HPARA hPara,int nPage);
static void OnDestroy(HPARA hPara);
static const char *FVDec[] = {"总","尖","峰","平","谷"};
static void DispPara();
static void DispImpActive();
static void DispExpActive();
static void DispImpReactive();
static void DispExpReactive();
static void DispDayEngy();
static void DispMonEngy();
extern WIN_STRUCT g_wsTxt[WS_TXT_SIZE+8];
extern BYTE byLineShow;
///////////////////////////////////////////////////////////////
void ViewMpEngy(void)
{
TWin *pWin=WinOpenOnDesk();
TDCCfg *p;
TMP *pMP=pGetMP(g_LCDMPNo);

	CHECKPTR0(pWin);
	CHECKPTR0(pMP);
	p = &(pWin->iCfg);
	p->fOnPaint  = OnPaint;
	p->hObj = (HPARA)g_LCDMPNo;
	p->fOnDestroy = OnDestroy;
	p->fOnKey = OnCycleKey;

	SetWinStruct(p, g_wsTxt, WS_TXT_SIZE, 16|MASK_PAGE_SHOW);

	WinOnActive(pWin);
}

void OnDestroy(HPARA hPara)
{
	byLineShow = 0;
}

void OnPaint(HPARA hPara,int nPage)
{
int nInd = 0;
DWORD dwValue=0,dwTime=0,dwFlag = BIT0;
WORD wMPNo = g_LCDMPNo;
TMP *pMP = pGetMP(g_LCDMPNo);
TXL xl={0};
TSysCfg *pSys = &gSysCfg;
char szLAddr[17]={0};

	byLineShow = 0;
	DF_sprintf( szLAddr, "%06x-%06x" ,pSys->dwCityCode,pSys->dwFKAddr);
	SetPageMax(7);
	switch(nPage)
	{
	case 0:	DispPara();			break;
	case 1:	DispImpActive();	break;
	case 2:	DispExpActive();	break;
	case 3:	DispImpReactive();	break;
	case 4:	DispExpReactive();	break;
	case 5:	DispDayEngy();		break;
	case 6:	DispMonEngy();		break;
	}
}

void DispPara()
{
int nIndex=0;
const char *MPValid[] = {"无效","有效"};
#if(MD_LPK101)
const char *MPProp[] = {"485表","模拟量","脉冲量","计算值","交流采样","故障指示"};
#else
const char *MPProp[] = {"485表","模拟量","脉冲量","计算值","交流采样"};
#endif
const char *MPRule[] = {"97规约","07规约","广东97规约","广东07规约","威胜规约","兰吉尔B表","兰吉尔D表","EDMI表规约"};
const char *MPChk[] = {"1位","1.5位","2位"};
DWORD dwFlag = BIT0|BIT1|BIT2|BIT3|BIT4|BIT12|BIT13;
DWORD dwValue[7] = {0};
WORD wMPNo = g_LCDMPNo;
	
//	mp_CSGGetMPPara(g_LCDMPNo,dwFlag,&dwValue);
	SetLineInfo( FONT16, 0 );
	SetTxtStyle( 0, PS_WIN_LEFT );
	
	mp_CSGGetMPPara(wMPNo,dwFlag,&dwValue[0]);
	DF_sprintf(g_wsTxt[nIndex++].szBuf, "状  态: %s",MPValid[dwValue[0]]);
#if(MD_LPK101)
	if (dwValue[1] == 0x1f)
	{
		dwValue[1] = 6;
	}
#endif
	DF_sprintf(g_wsTxt[nIndex++].szBuf, "性  质: %s",MPProp[dwValue[1]-1]);
	DF_sprintf(g_wsTxt[nIndex++].szBuf, "表地址: %04x%08x",dwValue[3],dwValue[2]);
	if((dwValue[1] == 5)
		||(dwValue[1] == 6))
	{
		DF_sprintf(g_wsTxt[nIndex++].szBuf, "规约号: ");
		DF_sprintf(g_wsTxt[nIndex++].szBuf, "端口号: ");
		DF_sprintf(g_wsTxt[nIndex++].szBuf, "波特率: ");
		DF_sprintf(g_wsTxt[nIndex++].szBuf, "校验位: ");
	}
	else
	{
		DF_sprintf(g_wsTxt[nIndex++].szBuf, "规约号: %s",MPRule[dwValue[4]]);
		DF_sprintf(g_wsTxt[nIndex++].szBuf, "端口号: RS485_%d",dwValue[5]+1);
		DF_sprintf(g_wsTxt[nIndex++].szBuf, "波特率: %d",HHBYTE(dwValue[6])*300);
		DF_sprintf(g_wsTxt[nIndex++].szBuf, "校验位: %s",MPChk[LLBYTE(dwValue[6])]);
	}
}

//正向有功
void DispImpActive()
{
int nInd=0,w;
DWORD dwValue=0,dwTime=0;
WORD wMPNo = g_LCDMPNo;
TTime time;
	SetLineInfo(FONT16,1);
	SetTxtStyle( 0, PS_WIN_LEFT );		
	DF_sprintf( g_wsTxt[nInd++].szBuf, "正向有功电能示值 KWh" );
	for(w=0;w<5;w++)
	{
		if(mpReadCI(wMPNo,w,&dwValue))
		{
			DF_sprintf( g_wsTxt[nInd++].szBuf, "    %s: %6d.%02d", FVDec[w],dwValue/1000, (dwValue/10)%100 );
		}
		else
		{
			DF_sprintf( g_wsTxt[nInd++].szBuf, "    %s: ------.--" ,FVDec[w]);
		}
	}
	
	if (mpReadCJTime(wMPNo,0,&dwTime))
	{
		Sec2Time(dwTime,&time);
		if(dwTime == 0)
			DF_sprintf( g_wsTxt[nInd++].szBuf, " 时间xx/xx/xx xx:xx" );
		else
			DF_sprintf( g_wsTxt[nInd++].szBuf, " 时间%02d/%02d/%02d %02d:%02d", time.wYear%100,time.Mon, time.Day, time.Hour, time.Min );
	}
	else
		DF_sprintf( g_wsTxt[nInd++].szBuf, " 时间xx/xx/xx xx:xx" );
}
//反向有功
void DispExpActive()
{
int nInd=0,w;
DWORD dwValue=0,dwTime=0;
WORD wMPNo = g_LCDMPNo;
TTime time;
	SetLineInfo(FONT16,1);
	SetTxtStyle( 0, PS_WIN_LEFT );
	DF_sprintf( g_wsTxt[nInd++].szBuf, "反向有功电能示值 KWh" );
	for(w=0;w<5;w++)
	{
		if(mpReadCI(wMPNo,w+5,&dwValue))
		{
			DF_sprintf( g_wsTxt[nInd++].szBuf, "    %s: %6d.%02d", FVDec[w],dwValue/1000, (dwValue/10)%100 );
		}
		else
		{
			DF_sprintf( g_wsTxt[nInd++].szBuf, "    %s: ------.--" ,FVDec[w]);
		}
	}
	if (mpReadCJTime(wMPNo,1,&dwTime))
	{
		Sec2Time(dwTime,&time);
		if(dwTime == 0)
			DF_sprintf( g_wsTxt[nInd++].szBuf, " 时间xx/xx/xx xx:xx" );
		else
			DF_sprintf( g_wsTxt[nInd++].szBuf, " 时间%02d/%02d/%02d %02d:%02d", time.wYear%100,time.Mon, time.Day, time.Hour, time.Min );
	}
	else
		DF_sprintf( g_wsTxt[nInd++].szBuf, " 时间xx/xx/xx xx:xx" );
}

//正向无功
void DispImpReactive()
{
int nInd=0,w;
DWORD dwValue=0,dwTime=0;
WORD wMPNo = g_LCDMPNo;
TTime time;
	SetLineInfo(FONT16,1);
	SetTxtStyle( 0, PS_WIN_LEFT );
	DF_sprintf( g_wsTxt[nInd++].szBuf, "正向无功电能示值KVarh" );
	for(w=0;w<5;w++)
	{
		if(mpReadCI(wMPNo,w+10,&dwValue))
		{
			DF_sprintf( g_wsTxt[nInd++].szBuf, "    %s: %6d.%02d", FVDec[w],dwValue/1000, (dwValue/10)%100 );
		}
		else
		{
			DF_sprintf( g_wsTxt[nInd++].szBuf, "    %s: ------.--" ,FVDec[w]);
		}
	}
	if (mpReadCJTime(wMPNo,2,&dwTime))
	{
		Sec2Time(dwTime,&time);
		if(dwTime == 0)
			DF_sprintf( g_wsTxt[nInd++].szBuf, " 时间xx/xx/xx xx:xx" );
		else
			DF_sprintf( g_wsTxt[nInd++].szBuf, " 时间%02d/%02d/%02d %02d:%02d", time.wYear%100,time.Mon, time.Day, time.Hour, time.Min );
	}
	else
		DF_sprintf( g_wsTxt[nInd++].szBuf, " 时间xx/xx/xx xx:xx" );
}

//反向无功
void DispExpReactive()
{
int nInd=0,w;
DWORD dwValue=0,dwTime=0;
WORD wMPNo = g_LCDMPNo;
TTime time;

	SetLineInfo(FONT16,1);
	SetTxtStyle( 0, PS_WIN_LEFT );
	DF_sprintf( g_wsTxt[nInd++].szBuf,"反向无功电能示值KVarh");
	for(w=0;w<5;w++)
	{
		if(mpReadCI(wMPNo,w+15,&dwValue))
		{
			DF_sprintf( g_wsTxt[nInd++].szBuf, "    %s: %6d.%02d", FVDec[w],dwValue/1000, (dwValue/10)%100 );
		}
		else
		{
			DF_sprintf( g_wsTxt[nInd++].szBuf, "    %s: ------.--" ,FVDec[w]);
		}
	}
	if (mpReadCJTime(wMPNo,3,&dwTime))
	{
		Sec2Time(dwTime,&time);
		if(dwTime == 0)
			DF_sprintf( g_wsTxt[nInd++].szBuf, " 时间xx/xx/xx xx:xx" );
		else
			DF_sprintf( g_wsTxt[nInd++].szBuf, " 时间%02d/%02d/%02d %02d:%02d", time.wYear%100,time.Mon, time.Day, time.Hour, time.Min );
	}
	else
		DF_sprintf( g_wsTxt[nInd++].szBuf, " 时间xx/xx/xx xx:xx" );
}
void DispDayEngy()
{
int nInd = 0,nCnt=GetAllMeterSum();
DWORD dwValue=0,dwFlag = BIT0;
TTime time;
WORD wMPNo = g_LCDMPNo;
const char *FVDec[] = {"总","尖","峰","平","谷",};
TSysCfg *pSys = &gSysCfg;
	
//	SetPageMax(1);//zd
	SetLineInfo(FONT16,1);
	SetTxtStyle( 0, PS_WIN_LEFT );

	mp_CSGGetMPPara(g_LCDMPNo,dwFlag,&dwValue);
    if(dwValue == 0)
	{
		DF_sprintf( g_wsTxt[nInd++].szBuf, "" );
		DF_sprintf( g_wsTxt[nInd++].szBuf, "" );
        DF_sprintf( g_wsTxt[nInd++].szBuf, "   日数据" );
		DF_sprintf( g_wsTxt[nInd++].szBuf, "" );
        DF_sprintf( g_wsTxt[nInd++].szBuf, "该计量点无效!" );
		return; 
	}
	
	dwValue = 0;
	byLineShow = 0;
	GetTime(&time);
	SetLineInfo(FONT16,1);
	DF_sprintf( g_wsTxt[nInd++].szBuf, "  日用电数据 (KWh)" );
	DF_sprintf( g_wsTxt[nInd++].szBuf, "" );	
	DF_sprintf( g_wsTxt[nInd++].szBuf, "   正向有功总电量" );
	
	if(mpReadStepDCI(wMPNo,&time,0,&dwValue))
	{
		DF_sprintf( g_wsTxt[nInd++].szBuf, "     %6d.%02d",dwValue/1000, (dwValue/10)%100 );
	}
	else
	{
		DF_sprintf( g_wsTxt[nInd++].szBuf, "     ------.--");
	}
	DF_sprintf( g_wsTxt[nInd++].szBuf, "   反向有功总电量" );
	if(mpReadStepDCI(wMPNo,&time,5,&dwValue))
	{
		DF_sprintf( g_wsTxt[nInd++].szBuf, "     %6d.%02d",dwValue/1000, (dwValue/10)%100 );
	}
	else
	{
		DF_sprintf( g_wsTxt[nInd++].szBuf, "     ------.--");
	}
	DF_sprintf( g_wsTxt[nInd++].szBuf, " 时间%02d/%02d/%02d %02d:%02d", time.wYear%100,time.Mon, time.Day,time.Hour,time.Min);

}
void DispMonEngy()
{
TSysCfg *pSys = &gSysCfg;
int nInd = 0,nCnt=GetAllMeterSum();
DWORD dwValue=0 ,dwFlag = BIT0;
TTime time;
WORD wMPNo = g_LCDMPNo;
const char *FVDec[] = {"总","尖","峰","平","谷",};
	
//	SetPageMax(1);
	SetLineInfo(FONT16,1);
	SetTxtStyle( 0, PS_WIN_LEFT );
	mp_CSGGetMPPara(g_LCDMPNo,dwFlag,&dwValue);
	if(dwValue == 0)
	{
		DF_sprintf( g_wsTxt[nInd++].szBuf, "" );
		DF_sprintf( g_wsTxt[nInd++].szBuf, "" );
		DF_sprintf( g_wsTxt[nInd++].szBuf, "   月数据 " );
		DF_sprintf( g_wsTxt[nInd++].szBuf, "" );
		DF_sprintf( g_wsTxt[nInd++].szBuf, "该计量点无效!" );
		return; 
	}
	dwValue = 0;
	byLineShow = 0;
//	Min2Time(g_dwLcdMins,&time);
	GetTime(&time);
	DF_sprintf( g_wsTxt[nInd++].szBuf, "  月用电数据 (KWh)" );
	DF_sprintf( g_wsTxt[nInd++].szBuf, " " );
	DF_sprintf( g_wsTxt[nInd++].szBuf, "   正向有功总电量" );
	
	if(mpReadStepMCI(wMPNo,&time,0,&dwValue))
	{
		DF_sprintf( g_wsTxt[nInd++].szBuf, "     %6d.%02d",dwValue/1000, (dwValue/10)%100 );
	}
	else
	{
		DF_sprintf( g_wsTxt[nInd++].szBuf, "     ------.--");
	}
	DF_sprintf( g_wsTxt[nInd++].szBuf, "   反向有功总电量" );
	if(mpReadStepMCI(wMPNo,&time,5,&dwValue))
	{
		DF_sprintf( g_wsTxt[nInd++].szBuf, "     %6d.%02d",dwValue/1000, (dwValue/10)%100 );
	}
	else
	{
		DF_sprintf( g_wsTxt[nInd++].szBuf, "     ------.--");
	}	//	
	DF_sprintf( g_wsTxt[nInd++].szBuf, " 时间%02d/%02d/%02d %02d:%02d", time.wYear%100,time.Mon, time.Day,time.Hour,time.Min);

}
#endif
