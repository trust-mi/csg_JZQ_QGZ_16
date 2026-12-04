#include "Flats.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#if(LCD_SHOW_MODE==LSM_STD)
extern BYTE gbyPassOK;
extern void CheckPass( FV_H fvh );
static char BGroup[20];
static char BPortID[6];
static char BGroup_BAK[20];
static char BPortID_BAK[6];
static char szApn[17];
static void OnBtnOk(HPARA hObj);
static void OnCreate(HPARA hPara);
static void OnBtnAsk(HPARA hPara);
const WIN_STRUCT g_wsSIP[] = 
{
	{CT_STATIC, 0|PS_ROW_CENT,0,0, "主IP", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_IP,	0,4,16, NULLP,	NULLP, NULLP, BGroup, 15},
	{CT_STATIC, 2|PS_ROW_CENT,0,0, "主用端口", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_DIT,	2,8,11, NULLP,	NULLP, NULLP, BPortID, 5},
	{CT_STATIC, 4|PS_ROW_CENT,0,0, "备IP", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_IP,	4,4,16, NULLP,	NULLP, NULLP, BGroup_BAK, 15},
	{CT_STATIC, 6|PS_ROW_CENT,0,0, "备IP端口", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_DIT,	6,8,11, NULLP,	NULLP, NULLP, BPortID_BAK, 5},
	{CT_STATIC, 8|PS_ROW_CENT,1,0, "APN", NULLP, NULLP, NULLP, 0},
	{CT_EDIT,	8,5,14, NULLP,	NULLP, NULLP, szApn, 16},
	{CT_BTN_OK,	10,PS_WIN_CENT|PS_FORWAD|4,6, "设置", NULLP, OnBtnOk, NULLP, 0},
	{CT_BTN_CANCEL,	10,PS_WIN_CENT|4,6, "取消",NULLP, NULLP, NULLP, 0},
};

void SetIpPara(HPARA hUser)
{
TWin *pWin;
TDCCfg *p;
TSysCfg *pSysCfg=&gSysCfg;

	pWin=WinOpenOnDesk();
	if(NULLP==pWin)
		return ;

	p=&pWin->iCfg;
	p->fOnCreate = OnCreate;

	SetLineInfoEx(FONT16, 4, p );
	SetWinStruct( p, g_wsSIP, ArraySize(g_wsSIP), 2 );
	WinOnActive(pWin);
}

void OnCreate(HPARA hPara)
{
TSysCfg *pSys=&gSysCfg;

	DF_sprintf(BGroup,"%03d.%03d.%03d.%03d",HHBYTE(pSys->dwIP)
		,HLBYTE(pSys->dwIP),LHBYTE(pSys->dwIP),LLBYTE(pSys->dwIP) );

	DF_sprintf(BPortID,"%d",pSys->wPortNo);

	DF_sprintf(BGroup_BAK,"%03d.%03d.%03d.%03d",HHBYTE(pSys->dwIP_Bak)
		,HLBYTE(pSys->dwIP_Bak),LHBYTE(pSys->dwIP_Bak),LLBYTE(pSys->dwIP_Bak) );

	DF_sprintf(BPortID_BAK,"%d",pSys->wPortNo_Bak);
	memcpy(szApn,pSys->APN,16);
	szApn[16] = '\0';	
}

void OnBtnAsk(HPARA hPara)
{
	AckMsgBox("提示", "请确认保存修改",OnBtnOk,  NULL, NULL, NULL);
}
void OnBtnOk(HPARA hObj)
{
int i;
TSysCfg *pSys=&gSysCfg;
DWORD IPAddress = 0;
WORD  wIPTmp = 0;

	for( i=0;i<4;i++)
	{
		IPAddress <<= 8;
	//	IPAddress |= a2i(&BGroup[i*4], 3);
		wIPTmp = a2i(&BGroup[i*4], 3);
		if( wIPTmp>= 0x100 )//检查IP每字段是否合法,如果>=256则为非法
		{
			MsgBox("提示","IP非法");
			MySleep(1500);
			return;
		}
		else
		{
			IPAddress |= wIPTmp;
		}
	}		
	
#if(MUSER ==MAR_HE_NAN)
	if(!(HHBYTE(IPAddress)==0 || LLBYTE(IPAddress)==0 || LLBYTE(IPAddress)==255 || (a2i( BPortID, strlen(BPortID))==0)))
#endif
	{
		pSys->dwIP		= IPAddress;
		pSys->wPortNo	= a2i( BPortID, strlen(BPortID) );
	}
	IPAddress = 0;
	for( i=0;i<4;i++)
	{
		IPAddress <<= 8;
	//	IPAddress |= a2i(&BGroup_BAK[i*4], 3);
		wIPTmp  = a2i(&BGroup_BAK[i*4], 3);
		if( wIPTmp>= 0x100 )
		{
			MsgBox("提示","IP非法");
			MySleep(1500);
			return;
		}
		else
		{
			IPAddress  |= wIPTmp;
		}
	}
#if(MUSER ==MAR_HE_NAN)
	if(!(HHBYTE(IPAddress)==0 || LLBYTE(IPAddress)==0 || LLBYTE(IPAddress)==255 || (a2i( BPortID_BAK, strlen(BPortID_BAK))==0)))
#endif	
	{
		pSys->dwIP_Bak		= IPAddress;
		pSys->wPortNo_Bak	= a2i( BPortID_BAK, strlen(BPortID_BAK) );
	}
		//APN
	if(szApn[0]==0)
		strcpy(pSys->APN,"CMNET");
	else
		DF_sprintf(pSys->APN,"%s",szApn);
#if(MOS_LINUX)
	sync();
#endif

//	WinClose();//关闭提示窗口
	FreshUartPort();
}


#endif
