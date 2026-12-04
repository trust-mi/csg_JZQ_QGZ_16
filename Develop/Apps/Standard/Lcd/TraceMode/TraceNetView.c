#include "Flats.h"
#if(MOS_MSVC)
#include <time.h>
#endif
extern int GetNetInfo(DWORD *pdwIP,DWORD *pdwMask,BYTE *pHWAddr);
extern WIN_STRUCT g_wsTxt[WS_TXT_SIZE];
static void OnPaint(HPARA hPara,int nPage);
extern TWin Win[MAX_WINNUM];
static BYTE g_byPageType = 0;
static void OnKey(HPARA hPara,DWORD dwKey);
void TraceLcdNetInfo(HPARA hUser)
{
TWin *pWin;
TDCCfg *p;
	ClearWin();
//	WinClose();

//	memset(&ActiveMenu,0,sizeof(TMenu));
//	memset(Win,0,sizeof(Win));
	pWin = WinOpenOnDesk();
	if(NULL==pWin)
		return ;
	g_byPageType = 0;
	p=&pWin->iCfg;
	p->fOnPaint	= OnPaint;
	p->fOnKey = OnKey;
	SetWinStruct(p, g_wsTxt, WS_TXT_SIZE, 1);
	WinOnActive(pWin);
}

void DispNetInfo(DWORD dwNo)
{
int nInd=0;
TSysCfg *p=&gSysCfg;
char *szMode=NULLP;
TMeterPara *pPara=&MeterPara;
BYTE Addr[6];

    if (g_byPageType==0)
    {
		SetTxtStyle( 0, 1|PS_WIN_LEFT );
		SetLineInfo( FONT16, 0 );
		//DF_sprintf(g_wsTxt[nInd++].szBuf,"通讯信息");
		DF_sprintf(g_wsTxt[nInd++].szBuf,"区号:%04X地址%05d",p->dwCityCode,p->dwFKAddr);
		DF_sprintf(g_wsTxt[nInd++].szBuf,"心跳:%04d地址%04xH",p->byMin_Tick,p->dwFKAddr);
 		DF_sprintf(g_wsTxt[nInd++].szBuf,"主用IP及端口:%5d",p->wPortNo);
 		DF_sprintf(g_wsTxt[nInd++].szBuf,"  %03d.%03d.%03d.%03d",
 			HHBYTE(p->dwIP),HLBYTE(p->dwIP),
 			LHBYTE(p->dwIP),LLBYTE(p->dwIP) );
		//DF_sprintf(g_wsTxt[nInd++].szBuf,"心跳:%d",p->byMin_Tick);
		switch(Var.byCardStatus)
		{
			case AT_STS_POWEROFF: DF_sprintf(g_wsTxt[nInd++].szBuf,"模块掉电...");		break;
			case AT_STS_POWERON : DF_sprintf(g_wsTxt[nInd++].szBuf,"模块上电...");		break;
			case AT_STS_MT_ON   : DF_sprintf(g_wsTxt[nInd++].szBuf,"模块开机...");		break;
			case AT_STS_MT_SIM	: DF_sprintf(g_wsTxt[nInd++].szBuf,"检查SIM卡...");		break;
			case AT_STS_MT_SIGAL: DF_sprintf(g_wsTxt[nInd++].szBuf,"搜索信号...");		break;
			case AT_STS_MT_CREG : DF_sprintf(g_wsTxt[nInd++].szBuf,"网络注册...");		break;
			case AT_STS_MT_APN	: DF_sprintf(g_wsTxt[nInd++].szBuf,"配置连接参数...");	break;
			case AT_STS_MT_NETACT:DF_sprintf(g_wsTxt[nInd++].szBuf,"分配动态IP...");	break;
			case AT_STS_MT_READY: DF_sprintf(g_wsTxt[nInd++].szBuf,"模块就绪");			break;

		}
		DF_sprintf(g_wsTxt[nInd++].szBuf,"信号:%2d",Var.byModuleSignal);
		memcpy(&Addr[0], &pPara->FSubPara11.MeterNo[0], 6);
		DF_sprintf(g_wsTxt[nInd++].szBuf,"资产号:%02x%02x%02x%02x%02x%02x",Addr[5],Addr[4],Addr[3],Addr[2],Addr[1],Addr[0]);
	}
	else if (g_byPageType==1)
	{
		SetTxtStyle( 0, 1|PS_WIN_LEFT );
		SetLineInfo( FONT16, 0 );
		switch(p->byNetMode)
		{
		case 1: szMode = "服务器";break;
		case 2: szMode = "混合";break;
		default:szMode = "客户端";break;
		}
		DF_sprintf(g_wsTxt[nInd++].szBuf,"通讯信息");
		DF_sprintf(g_wsTxt[nInd++].szBuf,"APN:%s",p->APN);
		DF_sprintf(g_wsTxt[nInd++].szBuf,"通讯方式:%s %s",p->byTCPUDPMode==0x55?"UDP":"TCP",szMode);
		DF_sprintf(g_wsTxt[nInd++].szBuf,"用户名:%s",p->LogUser);
		DF_sprintf(g_wsTxt[nInd++].szBuf,"密码:%s",p->LogPswd);
		DF_sprintf(g_wsTxt[nInd++].szBuf,"本地网络IP");
		DF_sprintf(g_wsTxt[nInd++].szBuf,"  %03d.%03d.%03d.%03d",
 			HHBYTE(p->dwNetLIP),HLBYTE(p->dwNetLIP),
 			LHBYTE(p->dwNetLIP),LLBYTE(p->dwNetLIP) );
	}
}
void OnPaint(HPARA hPara,int nPage)
{
	DispNetInfo(g_byPageType);
	SetStatus(0,PS_WIN_CENT,"通讯信息");
}
void OnKey(HPARA hPara,DWORD dwKey)
{
	switch(dwKey)
	{
	case KEY_LEFT:
/*		if(g_byStatType==0)
			g_byStatType = ST_MAX-1;
		else
			--g_byStatType;
		ClearWin();
		WinOnPaint();
		return;*/
	case KEY_RIGHT:
		return;
	case KEY_ENT:
		g_byPageType = (++g_byPageType)%2;
		ClearWin();
		WinOnPaint();
		return;
	}
	DefaultOnKey(hPara, dwKey, FALSE);
}