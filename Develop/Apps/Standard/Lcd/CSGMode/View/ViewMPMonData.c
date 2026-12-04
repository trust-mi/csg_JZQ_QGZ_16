#if(0)///////////////////////////////////////////////////////////////
//	文 件 名 : ViewMPMonData.c 
//	文件功能 : 查看计量点月数据
//	作    者 : 孙宏伟
//	创建时间 : 2015年3月01日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 : 暂时未用
/*	历史记录 :
zd  2015年9月30日 增加液晶显示组合I、II月冻结数据 
*/
#endif///////////////////////////////////////////////////////////////
#include "Flats.h"
#if(MD_CSG2015)
extern WORD g_LCDMPNo;
extern void OnCycleKey(HPARA hPara,DWORD dwkey);
extern BOOL mp_CSGGetMPPara(WORD wMPNo,DWORD dwFlag,DWORD *pPara);
extern BOOL mpReadStepMCI(WORD wMPNo,TTime *pTime,DWORD dwNo,DWORD *pCI);
static void OnMonDataPaint(HPARA hPara,int nPage);
static void OnDestroy(HPARA hPara);
extern WIN_STRUCT g_wsTxt[WS_TXT_SIZE+8];
extern BYTE byLineShow;
extern DWORD g_dwLcdMins;
///////////////////////////////////////////////////////////////
void MeterMonData(void)
{
TWin *pWin=WinOpenOnDesk();
TDCCfg *p;
TMP *pMP=pGetMP(g_LCDMPNo);

	CHECKPTR0(pWin);
	CHECKPTR0(pMP);
	p = &(pWin->iCfg);
	p->fOnPaint  = OnMonDataPaint;
	p->hObj = (HPARA)g_LCDMPNo;
	p->fOnDestroy = OnDestroy;
	p->fOnKey = OnCycleKey;
	SetWinStruct(p, g_wsTxt, WS_TXT_SIZE, 1/*16|MASK_PAGE_SHOW*/);
	WinOnActive(pWin);
}

void OnDestroy(HPARA hPara)
{
	byLineShow = 0;
}

void OnMonDataPaint(HPARA hPara,int nPage)
{
TSysCfg *pSys = &gSysCfg;
int nInd = 0,nCnt=GetAllMeterSum();
DWORD dwValue=0 ,dwFlag = BIT0;
TTime time;
BYTE byI;
WORD wMPNo = g_LCDMPNo;
const char *FVDec[] = {"总","尖","峰","平","谷"};
const char *PQDec[] = {"Ⅰ","Ⅱ"};

	SetPageMax(3);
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
	Min2Time(g_dwLcdMins,&time);

//	DF_sprintf( g_wsTxt[nInd++].szBuf, "月数据 (KWh)" );
//	DF_sprintf( g_wsTxt[nInd++].szBuf, " " );
	if(nPage == 0)
	{
		DF_sprintf( g_wsTxt[nInd++].szBuf, "正向有功总电量 KWh" );
		for(byI=0;byI<=4;byI++)
		{
			if(mpReadStepMCI(wMPNo,&time,byI,&dwValue))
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
			if(mpReadStepMCI(wMPNo,&time,byI+5,&dwValue))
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
			if(mpReadStepMCI(wMPNo,&time,10+byI*5,&dwValue))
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
