#if(0)///////////////////////////////////////////////////////////////
//	文 件 名 : ViewModule.c 
//	文件功能 : 查询模块，各类查询界面统一规整
//	作    者 : 孙宏伟
//	创建时间 : 2015年3月01日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 :
/*	历史记录 :
zsm 2015年9月30日 增加CT状态显示
zd  2015年9月30日 修复液晶摇信状态不刷新问题，修复终端无电池状态液晶电池电压显示，增加区分不同规格终端硬件版本号
*/ 
#endif///////////////////////////////////////////////////////////
#include "Flats.h"
#if(MD_CSG2015)
#include "../../../Router_CSG/RouterDriver_CSG.h"
#include "../../LCDcfg.h"
static void ViewSig_bat();
static void ViewNetStatus();
static void ViewSysInfo(int nPage);
static void ViewLocalModuleInfo(void);
void ViewYXstat();
static void OnPaint(HPARA hPara,int nPage);
extern BOOL GetModuleImsi(char* IMSI);
extern BOOL sys_ReadAI(DWORD dwNo,DWORD *pdwVal);
extern WIN_STRUCT g_wsTxt[WS_TXT_SIZE+8];
static int nFuncType;

//..extern BYTE CTStatusCountTestLcd;

//////////////////////////////////////////////////////////////
void OnPulsePaint(HPARA hPara,int nPage)
{
	int nNo, nInd=0, nCnt=1;
	long lPulsePower = 0;
	
	SetLineInfo( FONT16, 0 );
	for(nNo=0;nNo<MAX_PULSE_INPUT;++nNo)
	{
		if( nCnt<=nPage*LINES_OF_PAGE )
		{//不属于本页
			nCnt += 2;
			continue;
		}
		DF_sprintf(g_wsTxt[nInd++].szBuf,"(脉冲%d) %5d",nNo+1,pRI->MC[nNo].dwMCCnt);
//		pulseGetPower( nNo+1, &lPulsePower );
		DF_sprintf(g_wsTxt[nInd++].szBuf,"   功率: %d.%04d kW", lPulsePower/10000, lPulsePower%10000);
		nCnt += 2;
		if(nInd>=LINES_OF_PAGE)
		{//
			break;
		}
	}
	SetStatus(0,PS_WIN_CENT,"分路脉冲功率");
}

void ViewPulse(HPARA hUser)
{
	TWin *pWin;
	TDCCfg *p;
	
	pWin=WinOpenOnDesk();
	if(NULL==pWin)
		return;
	p=&pWin->iCfg;
	p->fOnPaint		= OnPulsePaint;
	p->fOnTimeOut	= StdTimeOut;
	
	SetWinStruct( p, g_wsTxt, ArraySize(g_wsTxt), 2|MASK_PAGE_SHOW );
	WinOnActive(pWin);
}
void ViewModule(HPARA hUser)
{
TWin *pWin = WinOpenOnDesk();
TDCCfg *p;

	CHECKPTR0(pWin);
	p=&pWin->iCfg;
	nFuncType = (int)(HPARA)hUser;
	p->fOnPaint = OnPaint;
	p->fOnTimeOut	= StdTimeOut;
	SetWinStruct( p,g_wsTxt, ArraySize(g_wsTxt), 1 );
	WinOnActive(pWin);
}

void OnPaint(HPARA hPara,int nPage)
{
	switch (nFuncType)
	{
	case LCD_VS_SIG_BAT: ViewSig_bat();		break;
	case LCD_VS_NET:	 ViewNetStatus();	break;
	case LCD_VS_SYS:	 ViewSysInfo(nPage);break;
	case LCD_VS_STST:	 ViewYXstat();		break;
	case LCD_VS_MODUINFO:ViewLocalModuleInfo();	break;
	}
}

/*---------------------------------------------------------------------*/
/* 查看终端信号强度以及电池电量										   */
/*---------------------------------------------------------------------*/
void ViewSig_bat()
{
TSysCfg *pSys=&gSysCfg;
int nIndx = 0;
DWORD dwAI = 0;

	SetTxtStyle(0,PS_WIN_CENT);
	DF_sprintf(g_wsTxt[nIndx++].szBuf," 信号强度和电池电量");
	DF_sprintf(g_wsTxt[nIndx++].szBuf,"    ");
	DF_sprintf(g_wsTxt[nIndx++].szBuf,"信号强度(asu):  %d",Var.byModuleSignal);
	DF_sprintf(g_wsTxt[nIndx++].szBuf,"信号强度(dBm): %d",-113+2*Var.byModuleSignal);
	DF_sprintf(g_wsTxt[nIndx++].szBuf,"    ");
//	if(!sys_ReadAI(1,&dwAI))
	if(!adResultRead(AD_BAT_VOLT,(WORD *)&dwAI))
		dwAI = 0;
//		dwAI	= BAT_V_LOW-1;
	//获得电池电量状况
	if((dwAI >= 620) || (dwAI<=30))
	{
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"蓄电池电量: 0%%"); 
	}
	else if(dwAI < BAT_V_LOW )
	{
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"蓄电池电量: 05%%"); 
	}
	else if ( dwAI < BAT_V_1 ) 
	{
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"蓄电池电量: 40%%"); 
	}
	else if ( dwAI < BAT_V_2 ) 
	{
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"蓄电池电量: 60%%"); 
	}
	else if ( dwAI < BAT_V_3 ) 
	{
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"蓄电池电量: 80%%"); 
	}
	else
	{
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"蓄电池电量: 100%%"); 
	}
/////////////////////////////////////////////////////////////////
	if(!adResultRead(AD_CLOCK_VOLT,(WORD *)&dwAI))
	{
		dwAI = 0;
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"时钟电池异常"); 
	}
	else
	{
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"时钟电池电量:%d.%02dV",dwAI/100,dwAI%100); 
	}
}

/*---------------------------------------------------------------------*/
/* 查看终端无线状态		        									   */
/*---------------------------------------------------------------------*/
void ViewNetStatus()
{
char szIP[20];
char sIMSI[28];
int nIndx = 0;
BYTE byCard;
TSysData *p=gpSysData;
TSysCfg *pSys = &gSysCfg;
	
	memset(szIP,0,sizeof(szIP));
	memset(sIMSI,0,sizeof(sIMSI));
	
	SetPageMax(1);
	SetTxtStyle( 0, 1|PS_WIN_LEFT );
//#if(FUNC_WIFI)
	if(HIBYTE(Var.wModuleType) == MT_WIFI)
	{
		strcpy(g_wsTxt[nIndx++].szBuf,"      WIFI信息");
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"SSID:%s",pSys->LogUser);
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"RSSI:%03d%%",Var.byModuleSignal);
		GetModuleStatus(&byCard,szIP);
		szIP[19] = 0;
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"IP:%s",szIP);
		if(Var.byLinkStat & BIT0)
		{
			if(Var.byLogStat & BIT0)
				strcpy(g_wsTxt[nIndx++].szBuf,"状态:已登录");
			else
				strcpy(g_wsTxt[nIndx++].szBuf,"状态:已连接");
		}
		else
		{
			strcpy(g_wsTxt[nIndx++].szBuf,"状态:建立连接...");
		}		
	}
	else
//#endif
	{
		strcpy(g_wsTxt[nIndx++].szBuf,"    无线网络信息");
		GetModuleStatus(&byCard,szIP);
		if(Var.byLinkStat & BIT0)
		{
			if(Var.byLogStat & BIT0)
				strcpy(g_wsTxt[nIndx++].szBuf,"状态:登录成功");
			else
				strcpy(g_wsTxt[nIndx++].szBuf,"状态:已建立连接");
		}
		else
		{
			strcpy(g_wsTxt[nIndx++].szBuf,"状态:网络准备...");
		}
		szIP[19] = 0;
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"IP:%s",szIP);
		GetModuleImsi(sIMSI);
		sIMSI[27] = 0;
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"IMSI460%s",sIMSI);
		if(Var.byGPRSMode == 4)
			DF_sprintf(g_wsTxt[nIndx++].szBuf,"当前模式:4G LTE");
		else if(Var.byGPRSMode == 3)
			DF_sprintf(g_wsTxt[nIndx++].szBuf,"当前模式:3G WCDMA");
		else if(Var.byGPRSMode == 2)
			DF_sprintf(g_wsTxt[nIndx++].szBuf,"当前模式:2G GSM");
		else
			DF_sprintf(g_wsTxt[nIndx++].szBuf,"当前模式:NULL");
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"月通信流量:%08d",p->MData.Sta[8]);   
 		DF_sprintf(g_wsTxt[nIndx++].szBuf,"月掉线次数:%08d",p->MData.Sta[10]); 		
	}

}

/*---------------------------------------------------------------------*/
/* 查看终端版本信息													   */
/*---------------------------------------------------------------------*/
void ViewSysInfo(int nPage)
{
int nIndx=0;
TSysCfg *pSys = &gSysCfg;
TTime Time;
TMeterPara *pPara=&MeterPara;
BYTE Addr[6];
WORD wFlag = 0;
DWORD dwAddr[2]= {0};
	SetTxtStyle( 0, 1|PS_WIN_LEFT );
	SetPageMax(3);
	memset(Addr,0,sizeof(Addr));
	SetLineInfo( FONT16, 1 );
		if(nPage == 0)
		{
			DF_sprintf(g_wsTxt[nIndx++].szBuf,"    终端版本信息");   
			DF_sprintf(g_wsTxt[nIndx++].szBuf,"软件版本 V%02X.%02X",(MVER_SOFTWARE>>8)&0xFF,(MVER_SOFTWARE)&0xFF);
			DF_sprintf(g_wsTxt[nIndx++].szBuf,"发布日期 %02x-%02x-%02x",Var.AppInfo[1],Var.AppInfo[2],Var.AppInfo[3]);
			DF_sprintf(g_wsTxt[nIndx++].szBuf,"发布时间    %02x:%02x",Var.AppInfo[4],Var.AppInfo[5]);
			#if(MTP_JC == MJC_34_220)
			DF_sprintf(g_wsTxt[nIndx++].szBuf,"硬件版本 3422(01/05)");
			#elif(MTP_JC == MJC_34_57)
			DF_sprintf(g_wsTxt[nIndx++].szBuf,"硬件版本 3457(01/05)");
			#elif(MTP_JC == MJC_33)
			DF_sprintf(g_wsTxt[nIndx++].szBuf,"硬件版本 3300(01/05)");
			#else
			DF_sprintf(g_wsTxt[nIndx++].szBuf,"硬件版本 3000(01/05)");
			#endif
//			DF_sprintf(g_wsTxt[nIndx++].szBuf,"硬件版本 1.0(01/05)");
			DF_sprintf(g_wsTxt[nIndx++].szBuf,"内核版本 %02d.%02d.%02d",KernelVerRead(2),KernelVerRead(1),KernelVerRead(0));
			DF_sprintf(g_wsTxt[nIndx++].szBuf,"计量版本 8302");
		}
		else if(nPage == 1)
		{
			wFlag = BIT12|BIT13;
			DF_sprintf(g_wsTxt[nIndx++].szBuf,"    终端版本信息");  
			DF_sprintf(g_wsTxt[nIndx++].szBuf,"MAC地址");
			if (sys_SysParaRead(wFlag,dwAddr))
			{
				DF_sprintf(g_wsTxt[nIndx++].szBuf,"  %02x.%02x.%02x.%02x.%02x.%02x",LHBYTE(dwAddr[1]),
					LLBYTE(dwAddr[1]),HHBYTE(dwAddr[0]),HLBYTE(dwAddr[0]),LHBYTE(dwAddr[0]),LLBYTE(dwAddr[0]));
			}
			else
				DF_sprintf(g_wsTxt[nIndx++].szBuf,"  00.00.00.00.00.00");

			memcpy(&Addr[0], &pPara->FSubPara11.DeviceNo[0], 6); //zhj 2014.6.19
			Sec2Time(Var.dwStartUpTime, &Time);
			DF_sprintf(g_wsTxt[nIndx++].szBuf,"启动时间");
			DF_sprintf(g_wsTxt[nIndx++].szBuf,"   %04d-%02d-%02d %02d:%02d",Time.wYear,Time.Mon,Time.Day,Time.Hour,Time.Min);
			DF_sprintf(g_wsTxt[nIndx++].szBuf,"电表号:%02x%02x%02x%02x%02x%02x",Addr[5],Addr[4],Addr[3],Addr[2],Addr[1],Addr[0]);
	}
	else if(nPage == 2)
	{ 
		wFlag = BIT5|BIT6;
		if (sys_SysParaRead(wFlag,dwAddr))
		{
			DF_sprintf(g_wsTxt[nIndx++].szBuf,"行政区码:");
			DF_sprintf(g_wsTxt[nIndx++].szBuf,"     %06d",dwAddr[0]);
			DF_sprintf(g_wsTxt[nIndx++].szBuf,"终端地址:");
			DF_sprintf(g_wsTxt[nIndx++].szBuf,"    (H)%06X",dwAddr[1]);
			DF_sprintf(g_wsTxt[nIndx++].szBuf,"    (D)%08d",dwAddr[1]);
		}
		else
		{
			DF_sprintf(g_wsTxt[nIndx++].szBuf,"行政区码:000000");
			DF_sprintf(g_wsTxt[nIndx++].szBuf,"终端地址:000000");
		}
#if(MTP_JC != NULLP)
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"脉冲常数: %d",PULSE_CONST);
#else
		DF_sprintf(g_wsTxt[nIndx++].szBuf,"----------------");
#endif
	}
}
/*---------------------------------------------------------------------*/
/* 查看遥信状态   													   */
/*---------------------------------------------------------------------*/
void ViewYXstat()
{
BYTE byInd=0;
int n;
char *szYXName[] = {"1 ","2 ","3 ","4 ","5 ","6 ","7 ","8 ","门"};
char szTitle[30],szStat[30];
BYTE byYXFlag;

	SetStatus(0,PS_WIN_CENT,"开关状态");
	SetTxtStyle(0, 0|PS_WIN_LEFT);
	SetLineInfo( FONT16, 3 );
	memset(szTitle,0,sizeof(szTitle));
	memset(szStat,0,sizeof(szStat));

	byYXFlag = (BYTE)(sysCSGGetStatus()&0xFF);
	DF_sprintf(g_wsTxt[byInd++].szBuf,"    查看遥信状态");
	DF_sprintf(g_wsTxt[byInd++].szBuf," ");
	
	strcat(szTitle," ");
	strcat(szStat," ");
	for (n = 0;n<MAX_YX_INPUT;n++)
	{
		if(n == (MAX_YX_INPUT-1))
		{
			strcat(szTitle,szYXName[8]);
			if(byYXFlag&BIT0)
				strcat(szStat,"\4c");//合		
			else
				strcat(szStat,"\4b");//分
		}
		else
		{
			strcat(szTitle,szYXName[n]);
			if(byYXFlag&(1<<(n+3)))
				strcat(szStat,"\4c");//合		
			else
				strcat(szStat,"\4b");//分

		}
	}
	DF_sprintf(g_wsTxt[byInd++].szBuf,szTitle);
	DF_sprintf(g_wsTxt[byInd++].szBuf,szStat);
	DF_sprintf(g_wsTxt[byInd++].szBuf,"   ");
	DF_sprintf(g_wsTxt[byInd++].szBuf,"    \4c合    \4b分");
}
void ViewLocalModuleInfo(void)
{
TRouter_CSG *pRouter = NULL;
int nInd=0;

	pRouter = (TRouter_CSG*)GetRouterApp_CSG();
    if (pRouter)
    {
		SetTxtStyle(0, 0|PS_WIN_LEFT);
		SetLineInfo( FONT16, 3 );
		
		DF_sprintf(g_wsTxt[nInd++].szBuf,"厂商代码:%s",pRouter->szFactory);
		
		DF_sprintf(g_wsTxt[nInd++].szBuf,"版 本 号:%04X", pRouter->wVer);
		
		DF_sprintf(g_wsTxt[nInd++].szBuf,"版本时间:%02X-%02X-%02X",HLBYTE(pRouter->dwVerTime),
			LHBYTE(pRouter->dwVerTime),LLBYTE(pRouter->dwVerTime));
		
		DF_sprintf(g_wsTxt[nInd++].szBuf,"从节点数量:%u", pRouter->wIDNum);
		
		DF_sprintf(g_wsTxt[nInd++].szBuf,"主节点地址:");
		
		DF_sprintf(g_wsTxt[nInd++].szBuf, "      %02x%02x%02x%02x%02x%02x", 
			HIBYTE(pRouter->wMainAddr),LOBYTE(pRouter->wMainAddr),HHBYTE(pRouter->dwMainAddr),
			HLBYTE(pRouter->dwMainAddr),LHBYTE(pRouter->dwMainAddr),LLBYTE(pRouter->dwMainAddr));
    }
	else
		DF_sprintf(g_wsTxt[nInd++].szBuf, "获取路由信息失败");	
}

#endif//#if(MD_CSG2015)