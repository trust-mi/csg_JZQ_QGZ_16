#include "Flats.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#if(LCD_SHOW_MODE==LSM_STD)
extern BYTE gbyPassOK;
extern void CheckPass( FV_H fvh );
static char BretryNum[2];//重发次数0-3
static char BretryIntv[6];//重拨间隔0-65535
static char bRedailNum[4];//重拨次数0-255
static char BHostTick[4];//心跳
static char BNoTime[4];//无通讯时间0-255
static TListCtrl lsMode={0,3};
static void OnModeSel(HPARA hObj);
static void OnBtnOk(HPARA hObj);
static void OnCreate(HPARA hPara);
static void OnBtnAsk(HPARA hPara);
const WIN_STRUCT g_wsSComm[] = 
{
	{CT_STATIC, 0|PS_ROW_CENT,1,0, "重发次数", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_DIT,	0,9,10, NULLP,	NULLP, NULLP, BretryNum, 1},

	{CT_STATIC, 2|PS_ROW_CENT,1,0, "重拨间隔", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_DIT,	2,9,10, NULLP,	NULLP, NULLP, BretryIntv, 5},

	{CT_STATIC, 4|PS_ROW_CENT,1,0, "重拨次数", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_DIT,	4,9,10, NULLP,	NULLP, NULLP, bRedailNum, 3},

	{CT_STATIC, 6|PS_ROW_CENT,1,0, "心跳周期", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_DIT,	6,9,10, NULLP,	NULLP, NULLP, BHostTick, 3},

	{CT_STATIC, 8|PS_ROW_CENT,1,0, "在线方式", NULLP, NULLP, NULLP, 0},
	{CT_LISTCTRL,8,10,9, NULLP,	&lsMode, OnModeSel, NULLP, 0},

	{CT_PAGE,	0,0,0,  NULLP,	NULLP, NULLP, NULLP, 0},

	{CT_STATIC, 0|PS_ROW_CENT,0,0, "无通讯时间", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_DIT,	0,10,9, NULLP,	NULLP, NULLP, BNoTime, 3},

	{CT_BTN_OK,	8,PS_WIN_CENT|PS_FORWAD|4,6, "设置", NULLP, OnBtnOk, NULLP, 0},
	{CT_BTN_CANCEL,	8,PS_WIN_CENT|4,6, "取消",NULLP, NULLP, NULLP, 0},
};

void SetCommPara(HPARA hUser)
{
TWin *pWin;
TDCCfg *p;
TSysCfg *pSysCfg=&gSysCfg;

	pWin=WinOpenOnDesk();
	if(NULLP==pWin)
		return ;

	p=&pWin->iCfg;
	p->fOnCreate = OnCreate;

	SetLineInfoEx(FONT16, 6, p );
	SetWinStruct( p, g_wsSComm, ArraySize(g_wsSComm), 2);
	WinOnActive(pWin);
}

void OnCreate(HPARA hPara)
{
TSysCfg *pSys=&gSysCfg;
BYTE byTmp=0;
	DF_sprintf(BretryNum,"%d",pSys->byRetryNum);
	DF_sprintf(BretryIntv,"%d",pSys->wSecs_ReDialInterval);
	DF_sprintf(bRedailNum,"%d",pSys->byVRetryNum);
	DF_sprintf(BHostTick,"%d",pSys->byMin_Tick);
	DF_sprintf(BNoTime,"%d",pSys->byMins_NoComData);
	if ((pSys->byVMode&0x03)==0)
	{
		byTmp=1;
	}
	else
	{
		byTmp=(pSys->byVMode&0x03);
	}
	if (byTmp<0 || byTmp>3)
	{
		byTmp=1;
	}
	lsMode.nSelectID = (byTmp - 1);
}

void OnBtnAsk(HPARA hPara)
{
	AckMsgBox("提示", "请确认保存修改",OnBtnOk,  NULL, NULL, NULL);
}
void OnBtnOk(HPARA hObj)
{
	TSysCfg *pSys=&gSysCfg;
    BYTE byTmp=0;
	pSys->byRetryNum	= a2i( BretryNum, strlen(BretryNum) );
	pSys->wSecs_ReDialInterval	= a2i( BretryIntv, strlen(BretryIntv) );
	pSys->byVRetryNum	= a2i( bRedailNum, strlen(bRedailNum) );	
	//心跳
	pSys->byMin_Tick= a2i(BHostTick, strlen( BHostTick ));
	pSys->byMins_NoComData	= a2i( BNoTime, strlen(BNoTime) );
    byTmp = (pSys->byVMode&0xFC);
	pSys->byVMode = (lsMode.nSelectID+1)|byTmp;

#if(MOS_LINUX)
	sync();
#endif
//	WinClose();//关闭提示窗口
}

void OnModeSel(HPARA hObj)
{
TListInfo *p=(TListInfo *)hObj;
	
	switch(p->nSelectID)
	{
		case 1:	p->pszMsg = "被动激活";		break;
		case 2:	p->pszMsg = "时段在线";		break;
		default : p->pszMsg = "永久在线";   break;
	}
}

#endif
