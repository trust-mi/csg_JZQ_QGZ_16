#if(0)///////////////////////////////////////////////////////////////
//	文 件 名 : ViewMPDayData.c 
//	文件功能 : 查看计量点日数据
//	作    者 : 孙宏伟
//	创建时间 : 2015年3月01日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 :
/*	历史记录 : 
zd  2015年9月30日 增加液晶显示组合I、II日冻结数据显示
*/
#endif///////////////////////////////////////////////////////////////
#include "Flats.h"
#if(MD_CSG2015)
extern WORD g_LCDMPNo;
extern void OnCycleKey(HPARA hPara,DWORD dwkey);
void OnDayDataPaint(HPARA hPara,int nPage);
static void OnDestroy(HPARA hPara);

extern WIN_STRUCT g_wsTxt[WS_TXT_SIZE+8];
extern BYTE byLineShow;
extern DWORD g_dwLcdMins;
extern BOOL mp_CSGGetMPPara(WORD wMPNo,DWORD dwFlag,DWORD *pPara);
extern BOOL mpReadStepDCI(WORD wMPNo,TTime *pTime,DWORD dwNo,DWORD *pCI);
///////////////////////////////////////////////////////////////
void MeterDayData(void)
{
TWin *pWin=WinOpenOnDesk();
TDCCfg *p;
TMP *pMP=pGetMP(g_LCDMPNo);

	CHECKPTR0(pWin);
	CHECKPTR0(pMP);
	p = &(pWin->iCfg);
	p->fOnPaint  = OnDayDataPaint;
	p->hObj = (HPARA)g_LCDMPNo;
	p->fOnDestroy = OnDestroy;
	p->fOnKey = OnCycleKey;
	SetWinStruct(p, g_wsTxt, WS_TXT_SIZE, 1);
	WinOnActive(pWin);
}

void OnDestroy(HPARA hPara)
{
	byLineShow = 0;
}

void OnDayDataPaint(HPARA hPara,int nPage)
{
int nInd = 0,nCnt=GetAllMeterSum();
DWORD dwValue=0,dwFlag = BIT0;
BYTE byI;
TTime time;
WORD wMPNo = g_LCDMPNo;
const char *FVDec[] = {"总","尖","峰","平","谷"};
const char *PQDec[] = {"Ⅰ","Ⅱ"};
TSysCfg *pSys = &gSysCfg;

	SetPageMax(3);
	mp_CSGGetMPPara(g_LCDMPNo,dwFlag,&dwValue);
    if(dwValue == 0)
	{
		DF_sprintf( g_wsTxt[nInd++].szBuf, "" );
		DF_sprintf( g_wsTxt[nInd++].szBuf, "" );
        DF_sprintf( g_wsTxt[nInd++].szBuf, "   日数据 " );
		DF_sprintf( g_wsTxt[nInd++].szBuf, "" );
        DF_sprintf( g_wsTxt[nInd++].szBuf, "该计量点无效!" );
		return; 
	}

	dwValue = 0;
	byLineShow = 0;
	Min2Time(g_dwLcdMins,&time);
	SetLineInfo(FONT16,1);
//	DF_sprintf( g_wsTxt[nInd++].szBuf, "日用电数据 (KWh)" );
//	DF_sprintf( g_wsTxt[nInd++].szBuf, "" );	
	if(nPage == 0)
	{
		DF_sprintf( g_wsTxt[nInd++].szBuf, "正向有功总电量 KWh" );
		for(byI=0;byI<=4;byI++)
		{
			if(mpReadStepDCI(wMPNo,&time,byI,&dwValue))
			{
				DF_sprintf( g_wsTxt[nInd++].szBuf, "%s: %6d.%02d",FVDec[byI],dwValue/1000, (dwValue/10)%100 );
			}
			else
			{
				DF_sprintf( g_wsTxt[nInd++].szBuf, "%s: ------.--",FVDec[byI]);
			}	
		}
		DF_sprintf( g_wsTxt[nInd++].szBuf, "时间%02d/%02d/%02d %02d:%02d", time.wYear%100,time.Mon, time.Day, time.Hour, time.Min );
	}
	if(nPage == 1)
	{
		DF_sprintf( g_wsTxt[nInd++].szBuf, "反向有功总电量 KWh" );
		for(byI=0;byI<=4;byI++)
		{
			if(mpReadStepDCI(wMPNo,&time,byI+5,&dwValue))
			{
				DF_sprintf( g_wsTxt[nInd++].szBuf, "%s: %6d.%02d",FVDec[byI],dwValue/1000, (dwValue/10)%100 );
			}
			else
			{
				DF_sprintf( g_wsTxt[nInd++].szBuf, "%s: ------.--",FVDec[byI]);
			}
		}
		DF_sprintf( g_wsTxt[nInd++].szBuf, "时间%02d/%02d/%02d %02d:%02d", time.wYear%100,time.Mon, time.Day, time.Hour, time.Min );
	}
	if(nPage == 2)
	{
		for(byI=0;byI<=1;byI++)
		{
			DF_sprintf( g_wsTxt[nInd++].szBuf, "组合无功%s电量 KWh",PQDec[byI]);
			if(mpReadStepDCI(wMPNo,&time,10+byI*5,&dwValue))
			{
					DF_sprintf( g_wsTxt[nInd++].szBuf, "总: %6d.%02d",dwValue/1000, (dwValue/10)%100 );
			}
			else
			{
					DF_sprintf( g_wsTxt[nInd++].szBuf, "总: ------.--");
			}
			nInd++;
		}
		DF_sprintf( g_wsTxt[nInd++].szBuf, "时间%02d/%02d/%02d %02d:%02d", time.wYear%100,time.Mon, time.Day, time.Hour, time.Min );
	}
}
#endif
