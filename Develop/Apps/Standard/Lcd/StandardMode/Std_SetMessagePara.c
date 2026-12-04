#include "Flats.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#if(LCD_SHOW_MODE==LSM_STD)
extern BYTE gbyPassOK;
extern void CheckPass( FV_H fvh );
static char szDialNo[17];//
static char szMess[17];//
static char szUser[33];
static char szPass[33];
static void OnBtnOk(HPARA hObj);
static void OnCreate(HPARA hPara);
static void OnBtnAsk(HPARA hPara);
const WIN_STRUCT g_wsSMess[] = 
{
	{CT_STATIC, 0|PS_ROW_CENT,0,0, "主站号码", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_DIT,	0,8,11, NULLP,	NULLP, NULLP, szDialNo, 16},

	{CT_STATIC, 2|PS_ROW_CENT,0,0, "短信中心", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_DIT,	2,8,11, NULLP,	NULLP, NULLP, szMess, 16},

	{CT_STATIC, 4|PS_ROW_CENT,0,0, "用户", NULLP, NULLP, NULLP, 0},
	{CT_EDIT,	4,4,15, NULLP,	NULLP, NULLP, szUser, 32},
	{CT_STATIC, 6|PS_ROW_CENT,0,0, "密码", NULLP, NULLP, NULLP, 0},
	{CT_EDIT,	6,4,15, NULLP,	NULLP, NULLP, szPass, 32},

	{CT_BTN_OK,	8,PS_WIN_CENT|PS_FORWAD|4,6, "设置", NULLP, OnBtnOk, NULLP, 0},
	{CT_BTN_CANCEL,	8,PS_WIN_CENT|4,6, "取消",NULLP, NULLP, NULLP, 0},
};

void SetMessagePara(HPARA hUser)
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
	SetWinStruct( p, g_wsSMess, ArraySize(g_wsSMess), 1 );
	WinOnActive(pWin);
}

void OnCreate(HPARA hPara)
{
TSysCfg *pSys=&gSysCfg;

	memcpy(szDialNo,pSys->Phone,16);
	szDialNo[16]	= 0;
	memcpy(szMess,pSys->SMS,16);
	szMess[16]	= 0;
	memcpy(szUser,pSys->LogUser,32);
	szUser[32]	= 0;
	memcpy(szPass,pSys->LogPswd,32);
	szPass[32]	= 0;
}

void OnBtnAsk(HPARA hPara)
{
	AckMsgBox("提示", "请确认保存修改",OnBtnOk,  NULL, NULL, NULL);
}
void OnBtnOk(HPARA hObj)
{
	TSysCfg *pSys=&gSysCfg;

    DF_sprintf(pSys->Phone,"%s",szDialNo);
	DF_sprintf(pSys->SMS,"%s",szMess);
	//用户、密码
	if(szUser[0]==0)
		DF_sprintf(pSys->LogUser,"%s","card");
	else
		DF_sprintf(pSys->LogUser,"%s",szUser);
	if(szPass[0]==0)
		DF_sprintf(pSys->LogPswd,"%s","card");
	else
		DF_sprintf(pSys->LogPswd,"%s",szPass);

#if(MOS_LINUX)
	sync();
#endif
//	WinClose();//关闭提示窗口
}


#endif
