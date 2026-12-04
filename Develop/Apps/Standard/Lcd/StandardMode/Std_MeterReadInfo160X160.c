///////////////////////////////////////////////////////////////
//	文 件 名 : Std_MeterReadInfo160X160.c
//	文件功能 :
//	作    者 : Administrator
//	创建时间 : 2014年6月13日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 :
//	历史记录 : 
//	2014.6.12 zhj 加入抄表时段显示
//	2014.7.12 zhj 修改抄表信息的显示内容，将重点抄读信息改为485表抄读信息，河南总线抄表模式下用
///////////////////////////////////////////////////////////////
#include "Flats.h"
#if(LCD_SHOW_MODE==LSM_STD)
extern WORD GetMPNumByPort(BYTE byPortNo);
static  void OnPaint(HPARA hPara,int nPage);
extern WIN_STRUCT g_wsTxt[WS_TXT_SIZE];
void LcdChaoBiaoInfo(HPARA hPara)
{
TWin *pWin=WinOpenOnDesk();
TDCCfg *p;

	CHECKPTR0(pWin);
	p = &pWin->iCfg;

	p->fOnPaint  = OnPaint;
	p->fOnTimeOut	= StdTimeOut;
	SetWinStruct( p, g_wsTxt, ArraySize(g_wsTxt), 2 );
	WinOnActive(pWin);
}

void OnPaint(HPARA hPara,int nPage)
{
int nInd = 0;
TTime time;
DWORD dwTemp=0;
TRouterInfo *pRInfo = (TRouterInfo*)GetRouterInfo();
WORD wZBNum,w485Num;

    CHECKPTR0(pRInfo);
	wZBNum = GetMPNum(MDW(MPT_SERIAL,PORT_ZB,1,0));
	w485Num = GetMPNumByPort(1)+GetMPNumByPort(2);
#if(LCD_EN)
	SetLineInfo(FONT16,4);
	SetTxtStyle(0, PS_WIN_LEFT);
	if (nPage==0)
	{
		DF_sprintf( g_wsTxt[nInd++].szBuf, "State: %s", (pRInfo->byResult!=0)?"Finished":"Unfinished" );
		DF_sprintf( g_wsTxt[nInd++].szBuf, "Status: %s", (pRInfo->byWork!=0)?"Working":"Idle" );
		DF_sprintf( g_wsTxt[nInd++].szBuf, "PLC Meter Qty:%d", wZBNum);
		DF_sprintf( g_wsTxt[nInd++].szBuf, "Success Qty:%d", pRInfo->dwZBOkNum);
		DF_sprintf( g_wsTxt[nInd++].szBuf, "VIP Meter Qty:%d", gSysCfg.byVipNum);
		DF_sprintf( g_wsTxt[nInd++].szBuf, "Success Qty:%d", pRInfo->dwVipOkNum);
	}
	else if (nPage==1)
	{
		if(pRInfo->dwSTime == 0)
		{
			DF_sprintf( g_wsTxt[nInd++].szBuf,"Start : -- -- -- --");
		}
		else
		{
			Sec2Time(pRInfo->dwSTime,&time);
			DF_sprintf( g_wsTxt[nInd++].szBuf,"Start :%02d-%02d %02d:%02d",
				time.Mon, time.Day, time.Hour, time.Min );
		}
		if(pRInfo->dwETime == 0)
		{
			DF_sprintf( g_wsTxt[nInd++].szBuf,"Ending: -- -- -- --");
		}
		else
		{
			Sec2Time(pRInfo->dwETime,&time);
			DF_sprintf( g_wsTxt[nInd++].szBuf,"Ending:%02d-%02d %02d:%02d",
				time.Mon, time.Day, time.Hour, time.Min );
		}
	}
#else
	SetLineInfo(FONT16,4);
	SetTxtStyle(0, PS_WIN_LEFT);
	if (nPage==0)
	{
		DF_sprintf( g_wsTxt[nInd++].szBuf, "抄表完成: %s", (pRInfo->byResult!=0)?"已完成":"未完成" );
		DF_sprintf( g_wsTxt[nInd++].szBuf, "工作状态: %s", (pRInfo->byWork!=0)?"抄表中...":"未抄表" );
		DF_sprintf( g_wsTxt[nInd++].szBuf, "载波表数量:%d", wZBNum);
		DF_sprintf( g_wsTxt[nInd++].szBuf, "抄成功数量:%d", pRInfo->dwZBOkNum);
//		DF_sprintf( g_wsTxt[nInd++].szBuf, "重点表数量:%d", gSysCfg.byVipNum);
//		DF_sprintf( g_wsTxt[nInd++].szBuf, "抄成功数量:%d", pRInfo->dwVipOkNum);
		DF_sprintf( g_wsTxt[nInd++].szBuf, "R485表数量:%d", w485Num);
		DF_sprintf( g_wsTxt[nInd++].szBuf, "抄成功数量:%d", pRInfo->dw485OkNum);
	}
	else if (nPage==1)
	{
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
			if((pRInfo->dwSTime>0) && (pRInfo->dwSTime<indw(MREG_Y2KSECS)))
				dwTemp = indw(MREG_Y2KSECS) - pRInfo->dwSTime;
			if((dwTemp > 0) && (dwTemp < 3600))
				DF_sprintf( g_wsTxt[nInd++].szBuf,"已 历 时:%d分%d秒",dwTemp/60,dwTemp%60);
			if(dwTemp >= 3600)
				DF_sprintf( g_wsTxt[nInd++].szBuf,"已 历 时:%d时%d分",(dwTemp/60)/60,(dwTemp/60)%60);
			if(wZBNum != 0)
			{
				dwTemp = pRInfo->dwZBOkNum * 1000 / wZBNum;
				DF_sprintf( g_wsTxt[nInd++].szBuf,"完成进度:%d.%d %%",dwTemp/10,dwTemp%10);
			}
		}
		else
		{
			Sec2Time(pRInfo->dwETime,&time);
			DF_sprintf( g_wsTxt[nInd++].szBuf,"结束时间:%02d-%02d %02d:%02d",
				time.Mon, time.Day, time.Hour, time.Min );
			if(pRInfo->dwSTime==0 || pRInfo->dwETime<=pRInfo->dwSTime)
				dwTemp = 0;
			else
				dwTemp = pRInfo->dwETime - pRInfo->dwSTime;
			if(dwTemp < 3600)
				DF_sprintf( g_wsTxt[nInd++].szBuf,"抄表历时:%d分%d秒",dwTemp/60,dwTemp%60);
			else
				DF_sprintf( g_wsTxt[nInd++].szBuf,"抄表历时:%d时%d分",(dwTemp/60)/60,(dwTemp/60)%60);
			if(wZBNum != 0)
			{
				dwTemp = pRInfo->dwZBOkNum * 1000 / wZBNum;
				DF_sprintf( g_wsTxt[nInd++].szBuf,"成 功 率:%d.%d %%",dwTemp/10,dwTemp%10);
			}
		}
		if(gSysCfg.byCBPerdNum == 1) //zhj 2014.6.12
		{
			DF_sprintf( g_wsTxt[nInd++].szBuf,"抄表时段:%02d:%02d-%02d:%02d",
					HIBYTE(gSysCfg.wCBStartTm[0]), LOBYTE(gSysCfg.wCBStartTm[0]), 
					HIBYTE(gSysCfg.wCBEndTm[0]), LOBYTE(gSysCfg.wCBEndTm[0]));
		}
	}
#endif
}
#endif
