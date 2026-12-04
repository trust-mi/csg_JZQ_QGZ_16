///////////////////////////////////////////////////////////////
//	文 件 名 : ViewMPRealData.c 
//	文件功能 : 
//	作    者 : 孙宏伟
//	创建时间 : 
//	项目名称 ：版本管理
//	操作系统 : 
//	备    注 : 
//	历史记录 : 
///////////////////////////////////////////////////////////////
#include "Flats.h"
#if(LCD_SHOW_MODE==LSM_CSG_CON)
void OnSampleRealData(HPARA hPara,int nPage);
static void OnDestroy(HPARA hPara);
/*--------交采数据--------
三相电压、电流、频率、相角、有功功率、无功功率、功率因数、分相有功
功率、分相无功功率
---------------------------*/
extern WIN_STRUCT g_wsTxt[WS_TXT_SIZE+8];
extern BYTE byLineShow;
extern WORD g_LCDMPNo;
///////////////////////////////////////////////////////////////
void SampleRealData(void)
{
TWin *pWin=WinOpenOnDesk();
TDCCfg *p;
TMP *pMP=pGetMP(g_LCDMPNo);
	
	CHECKPTR0(pWin);
	CHECKPTR0(pMP);
	p = &(pWin->iCfg);
	p->fOnPaint  = OnSampleRealData;
	p->hObj = (HPARA)g_LCDMPNo;
	p->fOnDestroy = OnDestroy;

	SetWinStruct(p, g_wsTxt, WS_TXT_SIZE, 1/*16|MASK_PAGE_SHOW*/);

	WinOnActive(pWin);
}

void OnDestroy(HPARA hPara)
{
	byLineShow = 0;
}

void OnSampleRealData(HPARA hPara,int nPage)
{
int nInd = 0,nCnt=GetAllMeterSum();
DWORD dwValue=0;
TTime time;
WORD wMPNo = g_LCDMPNo,/*(WORD)(DWORD)hPara,*/ w;
TMP *pMP = pGetMP(g_LCDMPNo);
const char *UDesc[] = {"Ua", "Ub", "Uc"};
const char *IDesc[] = {"Ia", "Ib", "Ic"};
const char *ABCDesc[] = {"总", " A", " B", " C"};
const char *FVDec[] = {"总","尖","峰","平","谷",};
long AI;
TXL xl={0};
TSysCfg *pSys = &gSysCfg;
TRouterInfo *pRInfo = (TRouterInfo*)GetRouterInfo();
char szLAddr[17]={0};
	
	memset(szLAddr,0,sizeof(szLAddr));
    if(nCnt == 0)
	{
		SetPageMax(1);
        DF_sprintf( g_wsTxt[nInd++].szBuf, "实时数据 " );
        DF_sprintf( g_wsTxt[nInd++].szBuf, "未配置电能表" );
		return;
	}
	SetPageMax(16);
	byLineShow = 0;
	DF_sprintf( szLAddr, "%04x-%05d" ,pSys->dwCityCode,pSys->dwFKAddr);

	if (0 == nPage)
	{
		SetLineInfo(FONT16,1);
		SetTxtStyle( 0, PS_WIN_CENT );
        DF_sprintf( g_wsTxt[nInd++].szBuf, "实时数据 (KWh)" );
		for(w=0;w<5;w++)
		{
			if(mpReadCI(wMPNo,w,&dwValue))
			{
				DF_sprintf( g_wsTxt[nInd++].szBuf, "正有功%s %06d.%02d", FVDec[w],dwValue/1000, (dwValue/10)%100 );
			}
			else
			{
				DF_sprintf( g_wsTxt[nInd++].szBuf, "正有功%s ------.--" ,FVDec[w]);
			}
		}
		if(mpReadCJTime(wMPNo,0,&dwValue))		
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
		SetTxtStyle( 0, PS_WIN_CENT );
        DF_sprintf( g_wsTxt[nInd++].szBuf, "实时数据 (KVarh)" );
		for(w=0;w<5;w++)
		{
			if(mpReadCI(wMPNo,w+10,&dwValue))
			{
				DF_sprintf( g_wsTxt[nInd++].szBuf, "正无功%s %06d.%02d", FVDec[w],dwValue/1000, (dwValue/10)%100 );
			}
			else
			{
				DF_sprintf( g_wsTxt[nInd++].szBuf, "正无功%s ------.--" ,FVDec[w]);
			}
		}
		if(mpReadCJTime(wMPNo,2,&dwValue))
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

	else if (2 == nPage)
	{
		SetLineInfo(FONT16,1);
		SetTxtStyle( 0, PS_WIN_CENT );
        DF_sprintf( g_wsTxt[nInd++].szBuf, "实时数据 (KWh)" );
		for(w=0;w<5;w++)
		{
			if(mpReadCI(wMPNo,w+5,&dwValue))
			{
				DF_sprintf( g_wsTxt[nInd++].szBuf, "反有功%s %06d.%02d", FVDec[w],dwValue/1000, (dwValue/10)%100 );
			}
			else
			{
				DF_sprintf( g_wsTxt[nInd++].szBuf, "反有功%s ------.--" ,FVDec[w]);
			}
		}
		if(mpReadCJTime(wMPNo,1,&dwValue))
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
		SetTxtStyle( 0, PS_WIN_CENT );
        DF_sprintf( g_wsTxt[nInd++].szBuf, "实时数据 (KVarh)" );
		for(w=0;w<5;w++)
		{
			if(mpReadCI(wMPNo,w+15,&dwValue))
			{
				DF_sprintf( g_wsTxt[nInd++].szBuf, "反无功%s %06d.%02d", FVDec[w],dwValue/1000, (dwValue/10)%100 );
			}
			else
			{
				DF_sprintf( g_wsTxt[nInd++].szBuf, "反无功%s ------.--" ,FVDec[w]);
			}
		}
		if(mpReadCJTime(wMPNo,3,&dwValue))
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


	else if (8 == nPage)
	{
		SetLineInfo(FONT16,3);
		SetTxtStyle( 0, PS_WIN_CENT );
        DF_sprintf( g_wsTxt[nInd++].szBuf, "实时数据 (KVA)" );

		for ( w=0; w<4; ++w )
		{
			if(mpReadAI(wMPNo,w+25 ,&AI))
			{
				if (!IsACSupply())
					AI = 0;
				if(AI < 0)
					AI = 0-AI;
				if(AI > 800000)
					AI	= AI-800000;
				DF_sprintf(g_wsTxt[nInd++].szBuf,"视在功率%s %02d.%04d", ABCDesc[w], AI/10000,AI%10000);
			}
			else
				DF_sprintf(g_wsTxt[nInd++].szBuf,"视在功率%s --.----",ABCDesc[w]);
		}
		if(mpReadCJTime(wMPNo,8,&dwValue))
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

	else if (9==nPage)
	{
		SetLineInfo(FONT16,6);
		SetTxtStyle( 0, PS_WIN_CENT );
        DF_sprintf( g_wsTxt[nInd++].szBuf, "实时数据 (V)" );
		for ( w=0; w<3; ++w )
		{
			if(mpReadAI(wMPNo,w ,&AI))
			{
				if (!IsACSupply())
					AI = 0;
				AI /= 10;
				DF_sprintf(g_wsTxt[nInd++].szBuf,"电压%s   %03d.%d", UDesc[w], AI/10,AI%10);
			}
			else
				DF_sprintf( g_wsTxt[nInd++].szBuf,"电压%s   ---.-", UDesc[w] );
		}
		if(mpReadCJTime(wMPNo,8,&dwValue))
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

	else if (10==nPage)
	{
		SetLineInfo(FONT16,6);
		SetTxtStyle( 0, PS_WIN_CENT );
        DF_sprintf( g_wsTxt[nInd++].szBuf, "实时数据 (A)" );
		for ( w=0; w<3; ++w )
		{
			if(mpReadAI(wMPNo,w+3 ,&AI))
			{
				if (!IsACSupply())
					AI = 0;
				if(AI < 0)
					AI	= 0-AI;
				if(AI > 800000)
					AI	= AI-800000;
				DF_sprintf(g_wsTxt[nInd++].szBuf,"电流%s   %03d.%03d",IDesc[w],AI/1000,AI%1000);
			}
			else
				DF_sprintf( g_wsTxt[nInd++].szBuf,"电流%s   ---.---",IDesc[w] );
		}
		if(mpReadCJTime(wMPNo,8,&dwValue))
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

	else if (11==nPage)
	{
		SetLineInfo(FONT16,3);
		SetTxtStyle( 0, PS_WIN_CENT );
        DF_sprintf( g_wsTxt[nInd++].szBuf, "实时数据 (KW)" );
		for ( w=0; w<4; ++w )
		{
			if(mpReadAI(wMPNo,w+6 ,&AI))
			{
				if (!IsACSupply())
					AI = 0;
				if(AI < 0)
					AI = 0-AI;
				if(AI > 800000)
					AI	= AI-800000;
				DF_sprintf(g_wsTxt[nInd++].szBuf,"有功功率%s %02d.%04d", ABCDesc[w], AI/10000,AI%10000);
			}
			else
				DF_sprintf(g_wsTxt[nInd++].szBuf,"有功功率%s --.----", ABCDesc[w]);
		}
		if(mpReadCJTime(wMPNo,8,&dwValue))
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

	else if (12==nPage)
	{
		SetLineInfo(FONT16,3);
		SetTxtStyle( 0, PS_WIN_CENT );
        DF_sprintf( g_wsTxt[nInd++].szBuf, "实时数据 (KVar)" );
		for ( w=0; w<4; ++w )
		{
			if(mpReadAI(wMPNo,w+10 ,&AI))
			{
				if (!IsACSupply())
					AI = 0;
				if(AI < 0)
					AI = 0-AI;
				if(AI > 800000)
					AI	= AI-800000;
				DF_sprintf(g_wsTxt[nInd++].szBuf,"无功功率%s %02d.%04d", ABCDesc[w],AI/10000,AI%10000);
			}
			else
				DF_sprintf(g_wsTxt[nInd++].szBuf,"无功功率%s --.----", ABCDesc[w]);
		}
		if(mpReadCJTime(wMPNo,8,&dwValue))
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

	else if (13==nPage)
	{
		SetLineInfo(FONT16,3);
		SetTxtStyle( 0, PS_WIN_CENT );
        DF_sprintf( g_wsTxt[nInd++].szBuf, "实时数据" );
		for ( w=0; w<4; ++w )
		{
			if(mpReadAI(wMPNo,w+14 ,&AI))
			{
				if (!IsACSupply())
					AI = 0;
				if(AI < 0)
					AI = 0-AI;
				DF_sprintf(g_wsTxt[nInd++].szBuf,"功率因数%s  %d.%03d",ABCDesc[w], (AI/10)/1000,(AI/10)%1000);
			}
			else
				DF_sprintf(g_wsTxt[nInd++].szBuf,"功率因数%s  ---.---", ABCDesc[w]);
		}
		if(mpReadCJTime(wMPNo,8,&dwValue))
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
