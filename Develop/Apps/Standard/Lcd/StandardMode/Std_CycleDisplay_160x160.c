///////////////////////////////////////////////////////////////
//	文 件 名 : Std_CycleDisplay_160x160.c
//	文件功能 : 
//	作    者 : 赵红军
//	创建时间 : 2014年11月10日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 :
//	历史记录 : 
// 2014.11.8 shw 增加循显内容定制功能
///////////////////////////////////////////////////////////////
#include "Flats.h"
#if(LCD_SHOW_MODE==LSM_STD && CYCLE_DISP)
extern DWORD GetKeyIdleTm(void);
extern void OnRealDataPaint(HPARA hPara,int nPage);
extern WIN_STRUCT g_wsTxt[WS_TXT_SIZE+8];
static void OnPaint(HPARA hPara,int nPage);
static void OnTimeOut(HPARA hPara);
static void DispStatus(void);
static void OnDestroy(HPARA hPara);
static void OnKey(HPARA hPara,DWORD dwKey);
static BYTE CheckCircle(); //shw 2014.11.8
static void FreshCircle(); //shw 2014.11.8

static WORD s_CycleMP=0;
static BYTE gbyI=0;
static BOOL bCycle=TRUE;
static BYTE  byCycInterval = 8;
static DWORD dwWaitTm;

extern BOOL EnablePopWin;
extern BYTE byAspect[2];//.
extern BYTE byLineShow;
extern BOOL gbCycle;
extern DWORD dwLastKeyTime;
extern WORD g_LCDMPNo;
BOOL gbISInCycle = FALSE;
#define CycleTM 80000

typedef struct TDisplayItem
{
    BOOL OnOff;
    BYTE byPage;
}TDisplayItem;

static TDisplayItem DisItem[]=
{
	{TRUE,0},	//"正向有功电能示值"	,0
	{TRUE,1},	//"正向无功电能示值"	,1
	{TRUE,2},	//"反向有功电能示值"	,2
	{TRUE,3},   //"反向无功电能示值"	,3
	{TRUE,4},	//"1象限无功电能示值"	,4
	{TRUE,5},   //"2象限无功电能示值"	,5
	{TRUE,6},	//"3象限无功电能示值"	,6
	{TRUE,7},	//"4象限无功电能示值"	,7
	{TRUE,8},	//"视在功率"			,8
	{TRUE,9},	//"三相电压"			,9
	{TRUE,10},	//"三相电流"			.10
	{TRUE,11},	//"有功功率"			,11
	{TRUE,12},	//"无功功率"			,12
	{TRUE,13},	//"功率因数"			.13	
	{TRUE,14},	//"通信参数"			.14	
	{TRUE,15},	//"抄表统计信息"		.15	
};

void CycleDisp(BOOL bDisp)
{
TWin *pWin;
TDCCfg *p;
BYTE byCheck = CheckCircle();//shw 2014.11.8 如果轮显界面全部设置为关闭，则不进入

    if((!bCycle)||(!byCheck))
		return;
	if(bDisp)//是否按键进入
	{  //非按键进入
		if((DWORD)(gdwRunCount-dwLastKeyTime) < CycleTM)
		{//空闲30秒启动
			return;
		}
	}
	if ( 0xFFFF == GetJCMPNo())
		return;
	pWin = GetActiveWin();
	//打开子菜单时不循显
	if(pWin->hFather != NULL && (DWORD)(gdwRunCount-dwLastKeyTime) < 5*CycleTM)
		return;
	if (pWin->WinID==WIN_ID_CYCLE || pWin->IsDCWin )
	{//窗口已打开,或当前窗口为DC窗口
		return;
	}
	SetCanAutoClose(FALSE);
	EnablePopWin = FALSE;
	gbCycle = TRUE;
	pWin = WinOpenOnDesk();
	CHECKPTR0(pWin);
	s_CycleMP = GetJCMPNo();
	g_LCDMPNo = s_CycleMP;
	gbISInCycle = TRUE;
	dwWaitTm = gdwRunCount;
	pWin->WinID = WIN_ID_CYCLE;
	p = &(pWin->iCfg);
	p->fOnKey = OnKey;
	p->fOnTimeOut  = OnTimeOut;
	p->fOnPaint  = OnPaint;
	p->fOnDestroy = OnDestroy; 
	p->hObj = (HPARA)(s_CycleMP|BIT30);
	SetWinStruct(p, g_wsTxt, WS_TXT_SIZE+8, 14);
	WinOnActive(pWin);
}
void OnDestroy(HPARA hPara)
{
	byLineShow = 0;
}

//shw 2014.11.8更新轮显参数，在每次进入轮显前调用
void FreshCircle()
{
TSysCfgEx *pSys = &gSysCfgEx;
BYTE bNo = 0;
DWORD dwItem =pSys->dwDisplayCtrl;

	for (bNo=0;bNo<16;bNo++)//屏显共16页
	{
		if ((dwItem>>bNo) & 0x1)
			DisItem[bNo].OnOff = 0;
		else DisItem[bNo].OnOff = 1;
	}
}

//shw 2014.11.8检查轮显界面是否全部关闭
BYTE CheckCircle()
{
TSysCfgEx *pSys = &gSysCfgEx;
BYTE byNo;
DWORD dwItem =~pSys->dwDisplayCtrl;

	for (byNo=0;byNo<16;byNo++)//屏显共16页
	{
		if ((dwItem>>byNo) & 0x01)
			return TRUE;
	}
	return FALSE;
}

void OnPaint(HPARA hPara,int nPage)
{
	FreshCircle();////shw 2014.11.8进入轮显前先更新参数
	while(!DisItem[gbyI].OnOff)////shw 2014.11.8这段作用，是如果第一屏关闭时，初次进入不检查则会显示空白
	{
		if (gbyI>15)
			return;
		gbyI++;
	}
	if(DisItem[gbyI].OnOff)
	{
		OnRealDataPaint(hPara,DisItem[gbyI].byPage);
	}
}

void GetNextNo(BOOL bRec)
{
	do
	{	
		if(bRec)
		{		
			gbyI++;
			if(gbyI >= ArraySize(DisItem))
				gbyI = 0;
		}
		else
		{
			gbyI--;
			if(gbyI == 0xFF)
				gbyI = ArraySize(DisItem)-1;
		}
	}
	while(!DisItem[gbyI].OnOff);
}

void OnTimeOut(HPARA hPara)
{
DWORD dwTmp=gSysCfg.byRollScreenTm*1000;

	if(dwTmp == 0)
		dwTmp	= 8000;
	else if(dwTmp < 5000)
		dwTmp	= 5000;
	if( ((DWORD)(gdwRunCount-dwWaitTm)>dwTmp) 
		&& ((DWORD)(gdwRunCount-dwLastKeyTime)>20000) )
	{//无按键循显或在循显界面上停止按键
		dwWaitTm = gdwRunCount;
		GetNextNo(TRUE);
		ClearWin();
        WinOnPaint();
	}
}

void OnKey(HPARA hPara,DWORD dwKey)
{
	switch(dwKey)
	{
	case KEY_ENT:
	case KEY_ESC:
		WinClose();
		gbyI = 0 ;
		gbISInCycle = FALSE;
		break;
	case KEY_RIGHT:
	case KEY_DOWN:
		GetNextNo(TRUE);	
		ClearWin();
        break;
	case KEY_LEFT:
	case KEY_UP:
	    GetNextNo(FALSE);			
		ClearWin();
		break;
	default:
		DefaultOnKey(hPara, dwKey, FALSE);
		return;
	}
	WinOnPaint();
}

BOOL ReadLcdCfg(void)
{
HPARA hCfg=NULL;
char szKey[20];
BYTE i;

	if(hCfg==NULL)
	{//没有设置，默认全部轮显
		return FALSE;
	}


	return TRUE;
}
#endif
