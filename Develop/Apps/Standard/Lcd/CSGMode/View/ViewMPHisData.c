///////////////////////////////////////////////////////////////
//	文 件 名 : ViewMPHisData.c 
//	文件功能 : 查看计量点历史数据
//	作    者 : 孙宏伟
//	创建时间 : 2015年3月01日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 :
//	历史记录 : 
///////////////////////////////////////////////////////////////
#include "Flats.h"
#if(LCD_SHOW_MODE==LSM_CSG_CON)
extern WORD g_LCDMPNo;
extern void OnCycleKey(HPARA hPara,DWORD dwkey);
extern BOOL mp_CSGGetMPPara(WORD wMPNo,DWORD dwFlag,DWORD *pPara);
static void OnHisDataPaint1(HPARA hPara,int nPage);//单相表
static void OnHisDataPaint3(HPARA hPara,int nPage);//多功能表
static void OnDestroy(HPARA hPara);
extern WIN_STRUCT g_wsTxt[WS_TXT_SIZE+8];
extern BYTE byLineShow;
extern DWORD g_dwLcdMins;
extern BOOL mpReadDData(WORD wMPNo,BYTE byType,TTime *pTime,DWORD dwNo,DWORD *pData);
///////////////////////////////////////////////////////////////
void MeterHisData(void)
{
TWin *pWin=WinOpenOnDesk();
TDCCfg *p;
TMP *pMP=pGetMP(g_LCDMPNo);
DWORD dwMPType = 0;

	CHECKPTR0(pWin);
	CHECKPTR0(pMP);
	p = &(pWin->iCfg);
	mp_CSGGetMPPara(g_LCDMPNo,BIT5,&dwMPType);
	if (dwMPType == 2)
	{
		p->fOnPaint  = OnHisDataPaint3;
	}
	else 
	{
		p->fOnPaint  = OnHisDataPaint1;
	}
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

void OnHisDataPaint1(HPARA hPara,int nPage)
{
TSysCfg *pSys = &gSysCfg;
int nInd = 0,nCnt=GetAllMeterSum();
DWORD dwValue=0;
TTime time;
WORD wMPNo = g_LCDMPNo, w;
const char *FVDec[] = {"总","尖","峰","平","谷",};

    if(nCnt == 0)
	{
		SetPageMax(1);
        DF_sprintf( g_wsTxt[nInd++].szBuf, "历史数据 " );
        DF_sprintf( g_wsTxt[nInd++].szBuf, "未配置电能表" );
		return;
	}
	SetPageMax(2);
	byLineShow = 0;
	Min2Time(g_dwLcdMins,&time);
	if (0 == nPage)
	{
		SetLineInfo(FONT16,1);
		SetTxtStyle( 0, PS_WIN_LEFT );
        DF_sprintf( g_wsTxt[nInd++].szBuf, "正向有功电能示值 KWh" );
		for(w=0;w<5;w++)
		{
			if(mpReadDData(wMPNo,MTP_CI,&time,w,&dwValue))
			{
				DF_sprintf( g_wsTxt[nInd++].szBuf, "    %s: %d.%02d", FVDec[w],dwValue/1000, (dwValue/10)%100 );
			}
			else
			{
				DF_sprintf( g_wsTxt[nInd++].szBuf, "    %s: ------.--" ,FVDec[w]);
			}
		}
		DF_sprintf( g_wsTxt[nInd++].szBuf, "时间%02d/%02d/%02d %02d:%02d", time.wYear%100,time.Mon, time.Day, time.Hour, time.Min );
	}

	else if (1 == nPage)
	{
		SetLineInfo(FONT16,1);
		SetTxtStyle( 0, PS_WIN_LEFT );
        DF_sprintf( g_wsTxt[nInd++].szBuf, "反向有功电能示值 KWh" );
		for(w=0;w<5;w++)
		{
			if(mpReadDData(wMPNo,MTP_CI,&time,w+5,&dwValue))
			{
				DF_sprintf( g_wsTxt[nInd++].szBuf, "    %s: %d.%02d", FVDec[w],dwValue/1000, (dwValue/10)%100 );
			}
			else
			{
				DF_sprintf( g_wsTxt[nInd++].szBuf, "    %s: ------.--" ,FVDec[w]);
			}
		}
		DF_sprintf( g_wsTxt[nInd++].szBuf, "时间%02d/%02d/%02d %02d:%02d", time.wYear%100,time.Mon, time.Day, time.Hour, time.Min );

	}
}

void OnHisDataPaint3(HPARA hPara,int nPage)
{
TSysCfg *pSys = &gSysCfg;
int nInd = 0,nCnt=GetAllMeterSum();
DWORD dwValue=0;
TTime time;
WORD wMPNo = g_LCDMPNo, w;
const char *FVDec[] = {"总","尖","峰","平","谷",};
	
    if(nCnt == 0)
	{
		SetPageMax(1);
        DF_sprintf( g_wsTxt[nInd++].szBuf, "历史数据 " );
        DF_sprintf( g_wsTxt[nInd++].szBuf, "未配置电能表" );
		return;
	}
	SetPageMax(8);
	byLineShow = 0;
	Min2Time(g_dwLcdMins,&time);
	if (0 == nPage)
	{
		SetLineInfo(FONT16,1);
		SetTxtStyle( 0, PS_WIN_LEFT );
        DF_sprintf( g_wsTxt[nInd++].szBuf, "正向有功电能示值 KWh" );
		for(w=0;w<5;w++)
		{
			if(mpReadDData(wMPNo,MTP_CI,&time,w,&dwValue))
			{
				DF_sprintf( g_wsTxt[nInd++].szBuf, "    %s: %d.%02d", FVDec[w],dwValue/1000, (dwValue/10)%100 );
			}
			else
			{
				DF_sprintf( g_wsTxt[nInd++].szBuf, "    %s: ------.--" ,FVDec[w]);
			}
		}
		DF_sprintf( g_wsTxt[nInd++].szBuf, "时间%02d/%02d/%02d %02d:%02d", time.wYear%100,time.Mon, time.Day, time.Hour, time.Min );
	}
	
	else if (1 == nPage)
	{
		SetLineInfo(FONT16,1);
		SetTxtStyle( 0, PS_WIN_LEFT );
        DF_sprintf( g_wsTxt[nInd++].szBuf, "正向无功电能示值KVarh" );
		for(w=0;w<5;w++)
		{
			if(mpReadDData(wMPNo,MTP_CI,&time,w+10,&dwValue))
			{
				DF_sprintf( g_wsTxt[nInd++].szBuf, "    %s: %d.%02d", FVDec[w],dwValue/1000, (dwValue/10)%100 );
			}
			else
			{
				DF_sprintf( g_wsTxt[nInd++].szBuf, "    %s: ------.--" ,FVDec[w]);
			}
		}
		DF_sprintf( g_wsTxt[nInd++].szBuf, "时间%02d/%02d/%02d %02d:%02d", time.wYear%100,time.Mon, time.Day, time.Hour, time.Min );
		
	}	
	else if (2 == nPage)
	{
		SetLineInfo(FONT16,1);
		SetTxtStyle( 0, PS_WIN_LEFT );
        DF_sprintf( g_wsTxt[nInd++].szBuf, "反向有功电能示值 KWh" );
		for(w=0;w<5;w++)
		{
			if(mpReadDData(wMPNo,MTP_CI,&time,w+5,&dwValue))
			{
				DF_sprintf( g_wsTxt[nInd++].szBuf, "    %s: %d.%02d", FVDec[w],dwValue/1000, (dwValue/10)%100 );
			}
			else
			{
				DF_sprintf( g_wsTxt[nInd++].szBuf, "    %s: ------.--" ,FVDec[w]);
			}
		}
		DF_sprintf( g_wsTxt[nInd++].szBuf, "时间%02d/%02d/%02d %02d:%02d", time.wYear%100,time.Mon, time.Day, time.Hour, time.Min );
		
	}
	
	else if (3 == nPage)
	{
		SetLineInfo(FONT16,1);
		SetTxtStyle( 0, PS_WIN_LEFT );
        DF_sprintf( g_wsTxt[nInd++].szBuf, "反向无功电能示值KVarh" );
		for(w=0;w<5;w++)
		{
			if(mpReadDData(wMPNo,MTP_CI,&time,w+15,&dwValue))
			{
				DF_sprintf( g_wsTxt[nInd++].szBuf, "    %s: %d.%02d", FVDec[w],dwValue/1000, (dwValue/10)%100 );
			}
			else
			{
				DF_sprintf( g_wsTxt[nInd++].szBuf, "    %s: ------.--" ,FVDec[w]);
			}
		}
		DF_sprintf( g_wsTxt[nInd++].szBuf, "时间%02d/%02d/%02d %02d:%02d", time.wYear%100,time.Mon, time.Day, time.Hour, time.Min );	
	}

	else if (4 == nPage)
	{
		SetLineInfo(FONT16,1);
		SetTxtStyle( 0, PS_WIN_LEFT );
        DF_sprintf( g_wsTxt[nInd++].szBuf, "  一象限无功 KVarh" );
		for(w=0;w<5;w++)
		{
			if(mpReadDData(wMPNo,MTP_CI,&time,w+20,&dwValue))
			{
				DF_sprintf( g_wsTxt[nInd++].szBuf, "    %s: %d.%02d", FVDec[w],dwValue/1000, (dwValue/10)%100 );
			}
			else
			{
				DF_sprintf( g_wsTxt[nInd++].szBuf, "    %s: ------.--" ,FVDec[w]);
			}
		}
		DF_sprintf( g_wsTxt[nInd++].szBuf, "时间%02d/%02d/%02d %02d:%02d", time.wYear%100,time.Mon, time.Day, time.Hour, time.Min );	
	}

	else if (5 == nPage)
	{
		SetLineInfo(FONT16,1);
		SetTxtStyle( 0, PS_WIN_LEFT );
        DF_sprintf( g_wsTxt[nInd++].szBuf, "  二象限无功 KVarh" );
		for(w=0;w<5;w++)
		{
			if(mpReadDData(wMPNo,MTP_CI,&time,w+25,&dwValue))
			{
				DF_sprintf( g_wsTxt[nInd++].szBuf, "    %s: %d.%02d", FVDec[w],dwValue/1000, (dwValue/10)%100 );
			}
			else
			{
				DF_sprintf( g_wsTxt[nInd++].szBuf, "    %s: ------.--" ,FVDec[w]);
			}
		}
		DF_sprintf( g_wsTxt[nInd++].szBuf, "时间%02d/%02d/%02d %02d:%02d", time.wYear%100,time.Mon, time.Day, time.Hour, time.Min );	
	}

	else if (6 == nPage)
	{
		SetLineInfo(FONT16,1);
		SetTxtStyle( 0, PS_WIN_LEFT );
        DF_sprintf( g_wsTxt[nInd++].szBuf, "  三象限无功 KVarh" );
		for(w=0;w<5;w++)
		{
			if(mpReadDData(wMPNo,MTP_CI,&time,w+30,&dwValue))
			{
				DF_sprintf( g_wsTxt[nInd++].szBuf, "    %s: %d.%02d", FVDec[w],dwValue/1000, (dwValue/10)%100 );
			}
			else
			{
				DF_sprintf( g_wsTxt[nInd++].szBuf, "    %s: ------.--" ,FVDec[w]);
			}
		}
		DF_sprintf( g_wsTxt[nInd++].szBuf, "时间%02d/%02d/%02d %02d:%02d", time.wYear%100,time.Mon, time.Day, time.Hour, time.Min );	
	}

	else if (7 == nPage)
	{
		SetLineInfo(FONT16,1);
		SetTxtStyle( 0, PS_WIN_LEFT );
        DF_sprintf( g_wsTxt[nInd++].szBuf, "  四象限无功 KVarh" );
		for(w=0;w<5;w++)
		{
			if(mpReadDData(wMPNo,MTP_CI,&time,w+35,&dwValue))
			{
				DF_sprintf( g_wsTxt[nInd++].szBuf, "    %s: %d.%02d", FVDec[w],dwValue/1000, (dwValue/10)%100 );
			}
			else
			{
				DF_sprintf( g_wsTxt[nInd++].szBuf, "    %s: ------.--" ,FVDec[w]);
			}
		}
		DF_sprintf( g_wsTxt[nInd++].szBuf, "时间%02d/%02d/%02d %02d:%02d", time.wYear%100,time.Mon, time.Day, time.Hour, time.Min );	
	}
}
#endif