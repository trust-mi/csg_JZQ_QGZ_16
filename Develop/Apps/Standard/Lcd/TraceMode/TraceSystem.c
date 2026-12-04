#include "Flats.h"
#if(MT_MODULE == MT_DF6203_JZQ)
#include "../../Router/ZbDef.h"

#if(MOS_MSVC)
#include <time.h>
#endif
static void DispSoftInfo(DWORD dwNo);
extern int GetNetInfo(DWORD *pdwIP,DWORD *pdwMask,BYTE *pHWAddr);
extern WIN_STRUCT g_wsTxt[WS_TXT_SIZE];
static void OnPaint(HPARA hPara,int nPage);
extern TWin Win[MAX_WINNUM];
extern BOOL ESAM_GetRandom(BYTE *pRND);
extern BOOL TESAM_GetRandom(BYTE *prRand);
void TraceLcdSysInfo(HPARA hUser)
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

	p=&pWin->iCfg;
	p->fOnPaint	= OnPaint;
	SetWinStruct(p, g_wsTxt, WS_TXT_SIZE, 1);
	WinOnActive(pWin);
}

void OnPaint(HPARA hPara,int nPage)
{
	DispSoftInfo(0);
	SetStatus(0,PS_WIN_CENT,"系统信息");
}

void DispSoftInfo(DWORD dwNo)
{
int nInd=0;
TSysCfg *p=&gSysCfg;
TRouterInfo *pRout = (TRouterInfo*)GetRouterInfo();
WORD wNo=1;
#if(MD_GB2008)	
BYTE RND[17];
#endif
DWORD dwAI=0;

    CHECKPTR0(pRout);
	SetTxtStyle( 0, 1|PS_WIN_LEFT );
	SetLineInfo( FONT16, 0 );
	DF_sprintf(g_wsTxt[nInd++].szBuf,"系统信息");
	DF_sprintf(g_wsTxt[nInd++].szBuf,"程序版本:V%02X.%02X",(MVER_SOFTWARE>>8)&0xFF,(MVER_SOFTWARE)&0xFF);
	DF_sprintf(g_wsTxt[nInd++].szBuf,"%02x%02x-%02x-%02x %02x:%02x",Var.AppInfo[0],Var.AppInfo[1],Var.AppInfo[2],Var.AppInfo[3],Var.AppInfo[4],Var.AppInfo[5]);
	switch(pRout->byChipType)
	{
		case MCHIP_ES:	DF_sprintf(g_wsTxt[nInd++].szBuf,"载波模块:东软");	break;
		case MCHIP_TC:	DF_sprintf(g_wsTxt[nInd++].szBuf,"载波模块:鼎信");	break;
		case MCHIP_XC:	DF_sprintf(g_wsTxt[nInd++].szBuf,"载波模块:晓程");	break;
		case MCHIP_RC:	DF_sprintf(g_wsTxt[nInd++].szBuf,"载波模块:锐斯康");	break;
		case MCHIP_MI:	DF_sprintf(g_wsTxt[nInd++].szBuf,"载波模块:MIARTECH");	break;
		case MCHIP_SS:	DF_sprintf(g_wsTxt[nInd++].szBuf,"载波模块:HTSST");		break;
		case MCHIP_LM:	DF_sprintf(g_wsTxt[nInd++].szBuf,"载波模块:力合微");		break;			
		case MCHIP_RL:	DF_sprintf(g_wsTxt[nInd++].szBuf,"载波模块:小无线");	break;			
		case MCHIP_NULL:DF_sprintf(g_wsTxt[nInd++].szBuf,"载波模块:error");	break;
		default:		DF_sprintf(g_wsTxt[nInd++].szBuf,"载波模块:error");	break;
	}
	DF_sprintf(g_wsTxt[nInd++].szBuf,"版本时间:%s",pRout->szPrgTime);
	sys_ReadAI(1,&dwAI);
	DF_sprintf(g_wsTxt[nInd++].szBuf,"电池电压:%d.%02dV",dwAI/100,dwAI%100);
#if(MD_GB2008)	
	if(!TESAM_GetRandom(&RND[0]))
	{
		Trace("Esam测试失败--未获得随机数！");
	    wNo=0;
	}
	DF_sprintf(g_wsTxt[nInd++].szBuf,"ESAM:%s",wNo==1?" 合格":"ERROR");
#endif	
}
#endif