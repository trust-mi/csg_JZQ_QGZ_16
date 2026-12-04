///////////////////////////////////////////////////////////////
//	文 件 名 : Std_MeterRealData160x160.c
//	文件功能 : 
//	作    者 : 
//	创建时间 : 
//	项目名称 ：版本管理
//	操作系统 : 
//	备    注 : 
//	历史记录 : 
//	2014.5.28 zhj 湖北用户终端地址读设和显示用16进制
//	2014.6.11 zhj 将所有循显界面中的逻辑地址改为一个字符串统一控制
//				  对湖北用户终端地址以两种进制显示（孝感要求10进制、恩施和宜昌要求16进制）
///////////////////////////////////////////////////////////////
#include "Flats.h"
#if(LCD_SHOW_MODE==LSM_STD)
extern WORD g_LCDMPNo;
extern void OnCycleKey(HPARA hPara,DWORD dwkey);
extern BOOL IsZbMP(WORD wMPNo);
extern WORD GetMPNumByPort(BYTE byPortNo);
void OnRealDataPaint(HPARA hPara,int nPage);
static void OnDestroy(HPARA hPara);
/*--------考核表数据--------
0-正有功
1-正无功
2-反有
3-反无
4-一象限
5-二象限
6-三象限
7-四象限
8-实在功率
9-电压
10-电流
11-有功功率
12-无功功率
13-功率因数
14-正有需量
15-反有需量
---------------------------*/
extern WIN_STRUCT g_wsTxt[WS_TXT_SIZE+8];
extern BYTE byLineShow;
extern BOOL gbISInCycle;
///////////////////////////////////////////////////////////////
void MeterRealData(void)
{
TWin *pWin=WinOpenOnDesk();
TDCCfg *p;
TMP *pMP=pGetMP(g_LCDMPNo);

	CHECKPTR0(pWin);
	CHECKPTR0(pMP);
	p = &(pWin->iCfg);
	p->fOnPaint  = OnRealDataPaint;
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

void OnRealDataPaint(HPARA hPara,int nPage)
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

    if(nCnt == 0)
	{
		SetPageMax(1);
        DF_sprintf( g_wsTxt[nInd++].szBuf, "实时数据 " );
        DF_sprintf( g_wsTxt[nInd++].szBuf, "未配置电能表" );
		return;
	}
	SetPageMax(16);
	byLineShow = 0;
#if((MUSER == MAR_JIANG_SU) || (MUSER == MAR_SHAN_DONG) || (MUSER == MAR_ZHE_JIANG))   //zhj 2015.1.5
	DF_sprintf( szLAddr, "%04x-%04xH" ,pSys->dwCityCode,pSys->dwFKAddr);
#elif(MUSER == MAR_HU_BEI)
	DF_sprintf( szLAddr, "%04x-%05d(%04xH)" ,pSys->dwCityCode,pSys->wFKAddr,pSys->dwFKAddr);
#else
	DF_sprintf( szLAddr, "%04x-%05d" ,pSys->dwCityCode,pSys->dwFKAddr);
#endif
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
        if(gbISInCycle)//循显情况下显示地址
		{
			DF_sprintf(g_wsTxt[nInd++].szBuf, szLAddr); //zhj 2014.6.11
		}
        else
		{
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
        if(gbISInCycle)//循显情况下显示地址
		{
			DF_sprintf(g_wsTxt[nInd++].szBuf, szLAddr); //zhj 2014.6.11
		}
        else
		{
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
        if(gbISInCycle)//循显情况下显示地址
		{
			DF_sprintf(g_wsTxt[nInd++].szBuf, szLAddr); //zhj 2014.6.11
		}
        else
		{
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
        if(gbISInCycle)//循显情况下显示地址
		{
			DF_sprintf(g_wsTxt[nInd++].szBuf, szLAddr); //zhj 2014.6.11
		}
        else
		{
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
	}
	else if (4 == nPage)
	{
		SetLineInfo(FONT16,1);
		SetTxtStyle( 0, PS_WIN_CENT );
        DF_sprintf( g_wsTxt[nInd++].szBuf, "实时数据 (KVarh)" );
		for(w=0;w<5;w++)
		{
			if(mpReadCI(wMPNo,w+20,&dwValue))
			{
				DF_sprintf( g_wsTxt[nInd++].szBuf, "一无功%s %06d.%02d", FVDec[w],dwValue/1000, (dwValue/10)%100 );
			}
			else
			{
				DF_sprintf( g_wsTxt[nInd++].szBuf, "一无功%s ------.--" ,FVDec[w]);
			}
		}
        if(gbISInCycle)//循显情况下显示地址
		{
			DF_sprintf(g_wsTxt[nInd++].szBuf, szLAddr); //zhj 2014.6.11
		}
        else
		{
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
	}
	else if (5 == nPage)
	{
		SetLineInfo(FONT16,1);
		SetTxtStyle( 0, PS_WIN_CENT );
        DF_sprintf( g_wsTxt[nInd++].szBuf, "实时数据 (KVarh)" );
		for(w=0;w<5;w++)
		{
			if(mpReadCI(wMPNo,w+25,&dwValue))
			{
				DF_sprintf( g_wsTxt[nInd++].szBuf, "二无功%s %06d.%02d", FVDec[w],dwValue/1000, (dwValue/10)%100 );
			}
			else
			{
				DF_sprintf( g_wsTxt[nInd++].szBuf, "二无功%s ------.--" ,FVDec[w]);
			}
		}
        if(gbISInCycle)//循显情况下显示地址
		{
			DF_sprintf(g_wsTxt[nInd++].szBuf, szLAddr); //zhj 2014.6.11
		}
        else
		{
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
	}
	else if (6 == nPage)
	{
		SetLineInfo(FONT16,1);
		SetTxtStyle( 0, PS_WIN_CENT );
        DF_sprintf( g_wsTxt[nInd++].szBuf, "实时数据 (KVarh)" );
		for(w=0;w<5;w++)
		{
			if(mpReadCI(wMPNo,w+30,&dwValue))
			{
				DF_sprintf( g_wsTxt[nInd++].szBuf, "三无功%s %06d.%02d", FVDec[w],dwValue/1000, (dwValue/10)%100 );
			}
			else
			{
				DF_sprintf( g_wsTxt[nInd++].szBuf, "三无功%s ------.--" ,FVDec[w]);
			}
		}
        if(gbISInCycle)//循显情况下显示地址
		{
			DF_sprintf(g_wsTxt[nInd++].szBuf, szLAddr); //zhj 2014.6.11
		}
        else
		{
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
	}
	else if (7 == nPage)
	{
		SetLineInfo(FONT16,1);
		SetTxtStyle( 0, PS_WIN_CENT );
        DF_sprintf( g_wsTxt[nInd++].szBuf, "实时数据 (KVarh)" );
		for(w=0;w<5;w++)
		{
			if(mpReadCI(wMPNo,w+35,&dwValue))
			{
				DF_sprintf( g_wsTxt[nInd++].szBuf, "四无功%s %06d.%02d", FVDec[w],dwValue/1000, (dwValue/10)%100 );
			}
			else
			{
				DF_sprintf( g_wsTxt[nInd++].szBuf, "四无功%s ------.--" ,FVDec[w]);
			}
		}
        if(gbISInCycle)//循显情况下显示地址
		{
			DF_sprintf(g_wsTxt[nInd++].szBuf, szLAddr); //zhj 2014.6.11
		}
        else
		{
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
        if(gbISInCycle)//循显情况下显示地址
		{
			DF_sprintf(g_wsTxt[nInd++].szBuf, szLAddr); //zhj 2014.6.11
		}
        else
		{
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
        if(gbISInCycle)//循显情况下显示地址
		{
			DF_sprintf(g_wsTxt[nInd++].szBuf, szLAddr); //zhj 2014.6.11
		}
        else
		{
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
        if(gbISInCycle)//循显情况下显示地址
		{
			DF_sprintf(g_wsTxt[nInd++].szBuf, szLAddr); //zhj 2014.6.11
		}
        else
		{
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
        if(gbISInCycle)//循显情况下显示地址
		{
			DF_sprintf(g_wsTxt[nInd++].szBuf, szLAddr); //zhj 2014.6.11
		}
        else
		{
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
        if(gbISInCycle)//循显情况下显示地址
		{
			DF_sprintf(g_wsTxt[nInd++].szBuf, szLAddr); //zhj 2014.6.11
		}
        else
		{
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
        if(gbISInCycle)//循显情况下显示地址
		{
			DF_sprintf(g_wsTxt[nInd++].szBuf, szLAddr); //zhj 2014.6.11
		}
        else
		{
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
	else if (14==nPage)
	{
		SetLineInfo(FONT16,1);
		SetTxtStyle( 0, PS_WIN_LEFT );
		if(IsZbMP(wMPNo) && (pMP!=NULLP))
		{
			WORD wZBNum = GetMPNum(MDW(MPT_SERIAL,PORT_ZB,1,0));
			DF_sprintf( g_wsTxt[nInd++].szBuf, "    抄表状态信息" );
			DF_sprintf( g_wsTxt[nInd++].szBuf, "抄表完成: %s", (pRInfo->byResult!=0)?"已完成":"未完成" );
			DF_sprintf( g_wsTxt[nInd++].szBuf, "工作状态: %s", (pRInfo->byWork!=0)?"抄表中...":"未抄表" );
			DF_sprintf( g_wsTxt[nInd++].szBuf, "载波表数量:%d", wZBNum);
			DF_sprintf( g_wsTxt[nInd++].szBuf, "抄成功数量:%d", pRInfo->dwZBOkNum);
			if(pRInfo->dwSTime == 0)
			{
				DF_sprintf( g_wsTxt[nInd++].szBuf,"开始时间: 未开始");
			}
			else
			{
				Sec2Time(pRInfo->dwSTime,&time);
				DF_sprintf( g_wsTxt[nInd++].szBuf,"开始时间:%02d-%02d %02d:%02d",
					time.Mon, time.Day, time.Hour, time.Min );
			}
			if(pRInfo->dwETime == 0)
			{
				DF_sprintf( g_wsTxt[nInd++].szBuf,"结束时间: 未结束");
			}
			else
			{
				Sec2Time(pRInfo->dwETime,&time);
				DF_sprintf( g_wsTxt[nInd++].szBuf,"结束时间:%02d-%02d %02d:%02d",
					time.Mon, time.Day, time.Hour, time.Min );
			}
		}
		else
		{
			DF_sprintf( g_wsTxt[nInd++].szBuf, "      通信参数" );
	#if((MUSER == MAR_JIANG_SU)||(MUSER == MAR_SHAN_DONG))
			DF_sprintf( g_wsTxt[nInd++].szBuf, "编号:%04x-%04X",pSys->dwCityCode,pSys->dwFKAddr);
	#else
			DF_sprintf( g_wsTxt[nInd++].szBuf, "编号:%04x-%05d",pSys->dwCityCode,pSys->dwFKAddr);
	#endif
			DF_sprintf( g_wsTxt[nInd++].szBuf, "主IP:%03d.%03d.%03d.%03d",
				HHBYTE(pSys->dwIP),HLBYTE(pSys->dwIP),LHBYTE(pSys->dwIP),LLBYTE(pSys->dwIP) );
			DF_sprintf( g_wsTxt[nInd++].szBuf, "端口:%d",pSys->wPortNo);
			DF_sprintf( g_wsTxt[nInd++].szBuf, "APN :%s", pSys->APN);
			DF_sprintf( g_wsTxt[nInd++].szBuf, "集中器IP(以太网)" );
			DF_sprintf( g_wsTxt[nInd++].szBuf, "    :%03d.%03d.%03d.%03d",
				HHBYTE(pSys->dwNetLIP),HLBYTE(pSys->dwNetLIP),LHBYTE(pSys->dwNetLIP),LLBYTE(pSys->dwNetLIP) );
		}
	}
	else if (15==nPage)
	{
		SetLineInfo(FONT16,1);
		SetTxtStyle( 0, PS_WIN_LEFT );
		if(IsZbMP(wMPNo) && (pMP!=NULLP))
		{
			DF_sprintf( g_wsTxt[nInd++].szBuf, "  最近1次抄读信息" );
			DF_sprintf( g_wsTxt[nInd++].szBuf, "地址:[%04x%08x]", pMP->Cfg.Met.wAddrEx,pMP->Cfg.Met.dwAddr);
			switch(pMP->Cfg.Met.tMeterWork.bySuccFlag)
			{
			case 1:		DF_sprintf( g_wsTxt[nInd++].szBuf, "抄读结果:成功!");		break;
			case 255:	DF_sprintf( g_wsTxt[nInd++].szBuf, "抄读结果:失败!" );		break;
			default:	DF_sprintf( g_wsTxt[nInd++].szBuf, "抄读结果:未抄读!" );	break;
			}
			Sec2Time(pMP->Cfg.Met.tMeterWork.dwFailTime,&time);
			DF_sprintf( g_wsTxt[nInd++].szBuf, "失败时间:%02d-%02d %02d:%02d", time.Mon, time.Day, time.Hour, time.Min);
			Sec2Time(pMP->Cfg.Met.tMeterWork.dwSuccTime,&time);
			DF_sprintf( g_wsTxt[nInd++].szBuf, "成功时间:%02d-%02d %02d:%02d", time.Mon, time.Day, time.Hour, time.Min);
			DF_sprintf( g_wsTxt[nInd++].szBuf, "连续失败次数: %d", pMP->Cfg.Met.tMeterWork.byFailNum);
			DF_sprintf( g_wsTxt[nInd++].szBuf, "抄表时段:%02d:%02d-%02d:%02d", 
				HIBYTE(gSysCfg.wCBStartTm[0]), LOBYTE(gSysCfg.wCBStartTm[0]), 
				HIBYTE(gSysCfg.wCBEndTm[0]), LOBYTE(gSysCfg.wCBEndTm[0]));
		}
		else
		{
			DF_sprintf( g_wsTxt[nInd++].szBuf, "    抄表统计信息" );
			DF_sprintf( g_wsTxt[nInd++].szBuf, "抄表完成: %s", (pRInfo->byResult!=0)?"已完成":"未完成" );
			DF_sprintf( g_wsTxt[nInd++].szBuf, "工作状态: %s", (pRInfo->byWork!=0)?"抄表中...":"未抄表" );
			DF_sprintf( g_wsTxt[nInd++].szBuf, "载波表数: %d", GetMPNum(MDW(MPT_SERIAL,PORT_ZB,1,0)));
			DF_sprintf( g_wsTxt[nInd++].szBuf, "抄成功数: %d", pRInfo->dwZBOkNum);
			DF_sprintf( g_wsTxt[nInd++].szBuf, "重点表数: %d", gSysCfg.byVipNum);
			DF_sprintf( g_wsTxt[nInd++].szBuf, "抄成功数: %d", pRInfo->dwVipOkNum);
		}
	}	
}
#endif
