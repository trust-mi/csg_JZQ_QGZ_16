#include "Flats.h"

#if(MAX_YX_INPUT)
static void OnPaint(HPARA hPara,int nPage);
extern TWin Win[MAX_WINNUM];
extern BYTE gbyChip;
static BYTE byYXTestFlag=0;
#if(MD_CSG2015)
extern void ViewYXstat();
#endif
extern WIN_STRUCT g_wsTxt[WS_TXT_SIZE];

void TraceLcdYX(HPARA hPara)
{
TWin *pWin;
TDCCfg *p;

	ClearWin();
//	WinClose();
//	memset(&ActiveMenu,0,sizeof(TMenu));
//	memset(Win,0,sizeof(Win));
	pWin = WinOpenOnDesk();
	CHECKPTR0(pWin);
	p=&pWin->iCfg;
	p->fOnPaint = OnPaint;
	p->fOnTimeOut	= StdTimeOut;
	p->pszStatus = "遥信信息";
	SetWinStruct(p, g_wsTxt, WS_TXT_SIZE, 1);
	WinOnActive(pWin);
}

void OnPaint(HPARA hPara,int nPage)
{

#if(MD_CSG2015)
	ViewYXstat();
#endif
/*

static BYTE byFirst=0;
static BYTE byOldStatus[18]={0};
BYTE byStatusTest,byNo;
BYTE PulseCountTest[18]={0};
int nInd=1;

	//byStatusTest = 0xFF^(BYTE)sys_GetStatusInfo(3);
	sysCSGGetYX(3,&byStatusTest);
	for(byNo=0;byNo<8;byNo++)
	{
		if(byStatusTest&(1<<byNo))
		{
			PulseCountTest[byNo] = 1;
		}
		else
		{
			PulseCountTest[byNo] = 0;
		}
		if((byFirst == 1) && (byOldStatus[byNo] != PulseCountTest[byNo]))
		{
			byYXTestFlag |= (1<<byNo);
		}
		byOldStatus[byNo] = PulseCountTest[byNo];
	}
	byFirst = 1;
	DF_sprintf(g_wsTxt[0].szBuf,"5路遥信 %d %d %d %d %d ",PulseCountTest[0],PulseCountTest[1],PulseCountTest[2],PulseCountTest[3],PulseCountTest[7]);
	if((byYXTestFlag&BIT0)==BIT0)
	{
		DF_sprintf(g_wsTxt[1].szBuf,"遥信1路 OK  ");
	}
	if((byYXTestFlag&BIT1)==BIT1)
	{
		DF_sprintf(g_wsTxt[2].szBuf,"遥信2路 OK  ");
	}
	if((byYXTestFlag&BIT2)==BIT2)
	{
		DF_sprintf(g_wsTxt[3].szBuf,"遥信3路 OK  ");
	}
	if((byYXTestFlag&BIT3)==BIT3)
	{
		DF_sprintf(g_wsTxt[4].szBuf,"遥信4路 OK  ");
	}
	if((byYXTestFlag&BIT7)==BIT7)
	{
		DF_sprintf(g_wsTxt[5].szBuf,"门节点  OK  ");
	}*/
}
#endif
