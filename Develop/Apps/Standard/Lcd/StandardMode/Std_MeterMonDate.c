#include "Flats.h"
#if(LCD_SHOW_MODE==LSM_STD)
extern WORD g_LCDMPNo;
extern void OnCycleKey(HPARA hPara,DWORD dwkey);
void OnMonDataPaint(HPARA hPara,int nPage);
static void OnDestroy(HPARA hPara);
/*--------考核表数据--------
0-正有功
1-反有功
2-正有需量
3-反有需量
---------------------------*/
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
int nInd = 0,nCnt=GetAllMeterSum();
DWORD dwValue=0;
TTime time;
WORD wMPNo = g_LCDMPNo,/*(WORD)(DWORD)hPara,*/ w;
//TMP *pMP = pGetMP(g_LCDMPNo);
const char *FVDec[] = {"总","尖","峰","平","谷",};
TXL xl={0};
TSysCfg *pSys = &gSysCfg;

    if(nCnt == 0)
	{
		SetPageMax(1);
        DF_sprintf( g_wsTxt[nInd++].szBuf, "月数据 " );
        DF_sprintf( g_wsTxt[nInd++].szBuf, "未配置电能表" );
		return;
	}
	SetPageMax(4);
	byLineShow = 0;
	Min2Time(g_dwLcdMins,&time);
	if (0 == nPage)
	{
		SetLineInfo(FONT16,1);
        DF_sprintf( g_wsTxt[nInd++].szBuf, "月数据 (KWh)" );
		for(w=0;w<5;w++)
		{
			if(ReadMPMHCI(wMPNo,&time,0,1<<w,&dwValue))
			{
				DF_sprintf( g_wsTxt[nInd++].szBuf, "正有功%s %06d.%02d", FVDec[w],dwValue/1000, (dwValue/10)%100 );
			}
			else
			{
				DF_sprintf( g_wsTxt[nInd++].szBuf, "正有功%s ------.--" ,FVDec[w]);
			}
		}

		if(mpReadHMonTimeData( wMPNo,MTP_CI,&time,0, &dwValue ))
		{
			Sec2Time(dwValue,&time);
			if(dwValue == 0)
				DF_sprintf( g_wsTxt[nInd++].szBuf, "时间xx/xx/xx xx:xx" );
			else
				DF_sprintf( g_wsTxt[nInd++].szBuf, "时间%02d/%02d/%02d %02d:%02d", time.wYear%100,time.Mon, time.Day, time.Hour, time.Min );
		}
		else
			DF_sprintf( g_wsTxt[nInd++].szBuf, "时间xx/xx/xx xx:xx" );			
	}
	else if (1 == nPage)
	{
		SetLineInfo(FONT16,1);
        DF_sprintf( g_wsTxt[nInd++].szBuf, "月数据 (KWh)" );
		for(w=0;w<5;w++)
		{
			if(ReadMPMHCI(wMPNo,&time,5,1<<w,&dwValue))
			{
				DF_sprintf( g_wsTxt[nInd++].szBuf, "反有功%s %06d.%02d", FVDec[w],dwValue/1000, (dwValue/10)%100 );
			}
			else
			{
				DF_sprintf( g_wsTxt[nInd++].szBuf, "反有功%s ------.--" ,FVDec[w]);
			}
		}
 
		if(mpReadHMonTimeData( wMPNo,MTP_CI,&time,5, &dwValue ))
		{
			Sec2Time(dwValue,&time);
			if(dwValue == 0)
				DF_sprintf( g_wsTxt[nInd++].szBuf, "时间xx/xx/xx xx:xx" );
			else
				DF_sprintf( g_wsTxt[nInd++].szBuf, "时间%02d/%02d/%02d %02d:%02d", time.wYear%100,time.Mon, time.Day, time.Hour, time.Min );
		}
		else
			DF_sprintf( g_wsTxt[nInd++].szBuf, "时间xx/xx/xx xx:xx" );			

	}
	else if (2==nPage)
	{
		SetLineInfo(FONT16,1);

        DF_sprintf( g_wsTxt[nInd++].szBuf, "月数据 (KW)" );

		for ( w=0; w<5; ++w )
		{
			if(ReadMPMHXL( wMPNo, &time, 0, 1<<w, &xl ))
			{
				DF_sprintf(g_wsTxt[nInd++].szBuf,"正向需量%s %02d.%04d", FVDec[w], xl.dwValue/10000,xl.dwValue%10000);
			}
			else
				DF_sprintf(g_wsTxt[nInd++].szBuf,"正向需量%s --.----", FVDec[w]);
		}
 
		if(mpReadHMonTimeData( wMPNo,MTP_XL,&time,0, &dwValue ))
		{
			Sec2Time(dwValue,&time);
			if(dwValue == 0)
				DF_sprintf( g_wsTxt[nInd++].szBuf, "时间xx/xx/xx xx:xx" );
			else
				DF_sprintf( g_wsTxt[nInd++].szBuf, "时间%02d/%02d/%02d %02d:%02d", time.wYear%100,time.Mon, time.Day, time.Hour, time.Min );
		}
		else
			DF_sprintf( g_wsTxt[nInd++].szBuf, "时间xx/xx/xx xx:xx" );			
		
	}
	else if (3 == nPage)
	{
		SetLineInfo(FONT16,1);

        DF_sprintf( g_wsTxt[nInd++].szBuf, "月数据 (KW)" );

		for ( w=0; w<5; ++w )
		{
			if(ReadMPMHXL( wMPNo, &time, 5, 1<<w, &xl ))
			{
				DF_sprintf(g_wsTxt[nInd++].szBuf,"反向需量%s %02d.%04d", FVDec[w], xl.dwValue/10000,xl.dwValue%10000);
			}
			else
				DF_sprintf(g_wsTxt[nInd++].szBuf,"反向需量%s --.----", FVDec[w]);
		}

		if(mpReadHMonTimeData( wMPNo,MTP_XL,&time,5, &dwValue ))
		{
			Sec2Time(dwValue,&time);
			if(dwValue == 0)
				DF_sprintf( g_wsTxt[nInd++].szBuf, "时间xx/xx/xx xx:xx" );
			else
				DF_sprintf( g_wsTxt[nInd++].szBuf, "时间%02d/%02d/%02d %02d:%02d", time.wYear%100,time.Mon, time.Day, time.Hour, time.Min );
		}
		else
			DF_sprintf( g_wsTxt[nInd++].szBuf, "时间xx/xx/xx xx:xx" );			
		
	}	
}
#endif
