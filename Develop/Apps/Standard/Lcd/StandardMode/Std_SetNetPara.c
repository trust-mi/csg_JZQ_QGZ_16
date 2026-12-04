#include "Flats.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#if(LCD_SHOW_MODE==LSM_STD)
extern BYTE gbyPassOK;
extern void CheckPass( FV_H fvh );
static char BGroupNet[20];
static char BMASKNet[20];
static char BGATENet[20];
static char BPortIDNet[6];
static void OnBtnOk(HPARA hObj);
static void OnCreate(HPARA hPara);
static void OnBtnAsk(HPARA hPara);
static void OnTcpUdp(HPARA hObj);
static void OnWorkMode(HPARA hObj);
//static void OnKey(HPARA hPara,DWORD dwKey);
static TListCtrl lsMode={0,3},lsTcpUdp={0,2};
const WIN_STRUCT g_wsSNet[] = 
{
	{CT_STATIC, 0|PS_ROW_CENT,1,0, "IP", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_IP,	0,3,16, NULLP,	NULLP, NULLP, BGroupNet, 15},
	{CT_STATIC, 2|PS_ROW_CENT,1,0, "子网掩码", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_IP,	4,3,16, NULLP,	NULLP, NULLP, BMASKNet, 15},
	{CT_STATIC, 6|PS_ROW_CENT,1,0, "网关地址", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_IP,	8,3,16, NULLP,	NULLP, NULLP, BGATENet, 15},


	{CT_PAGE,	0,0,0,  NULLP,	NULLP, NULLP, NULLP, 0},
	
	{CT_STATIC, 0|PS_ROW_CENT,1,0, "本地端口", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_DIT,	0,10,9, NULLP,	NULLP, NULLP, BPortIDNet, 5},

	{CT_STATIC, 2|PS_ROW_CENT,1,0, "连接模式", NULLP, NULLP, NULLP, 0},
	{CT_LISTCTRL,	2,10,9, NULLP,	&lsTcpUdp, OnTcpUdp, NULLP, 0},

	{CT_STATIC, 4|PS_ROW_CENT,1,0, "工作模式", NULLP, NULLP, NULLP, 0},
	{CT_LISTCTRL,	6,8,11, NULLP,	&lsMode, OnWorkMode, NULLP, 0},

	{CT_BTN_OK,	8,PS_WIN_CENT|PS_FORWAD|4,6, "设置", NULLP, OnBtnOk, NULLP, 0},
	{CT_BTN_CANCEL,	8,PS_WIN_CENT|4,6, "取消",NULLP, NULLP, NULLP, 0},
};

void SetNetPara(HPARA hUser)
{
TWin *pWin;
TDCCfg *p;
TSysCfg *pSysCfg=&gSysCfg;

	pWin=WinOpenOnDesk();
	if(NULLP==pWin)
		return ;

	p=&pWin->iCfg;
	p->fOnCreate = OnCreate;
//    p->fOnKey = OnKey;
	SetLineInfoEx(FONT16, 6, p );
	SetWinStruct( p, g_wsSNet, ArraySize(g_wsSNet), 2 );
	WinOnActive(pWin);
}

void OnCreate(HPARA hPara)
{
TSysCfg *pSys=&gSysCfg;

	DF_sprintf(BGroupNet,"%03d.%03d.%03d.%03d",HHBYTE(pSys->dwNetLIP),HLBYTE(pSys->dwNetLIP),LHBYTE(pSys->dwNetLIP),LLBYTE(pSys->dwNetLIP) );
	DF_sprintf(BMASKNet,"%03d.%03d.%03d.%03d",HHBYTE(pSys->dwNetLMask),HLBYTE(pSys->dwNetLMask),LHBYTE(pSys->dwNetLMask),LLBYTE(pSys->dwNetLMask) );
	DF_sprintf(BGATENet,"%03d.%03d.%03d.%03d",HHBYTE(pSys->dwIP_Gate),HLBYTE(pSys->dwIP_Gate),LHBYTE(pSys->dwIP_Gate),LLBYTE(pSys->dwIP_Gate) );
	DF_sprintf(BPortIDNet,"%d",pSys->wLocalPort);
	if(pSys->byTCPUDPMode == 0x55) 
	{//UDP
		lsTcpUdp.nSelectID = 0;
	}
	else	
	{//TCP
		lsTcpUdp.nSelectID = 1;
	}
	switch(pSys->byNetMode)
	{
	case 0:lsMode.nSelectID = 0;break;//客户端
	case 1:lsMode.nSelectID = 1;break;//服务器
	case 2:lsMode.nSelectID = 2;break;//混合模式
	}
}

//void OnBtnAsk(HPARA hPara)
//{
//	AckMsgBox("提示", "请确认保存修改",OnBtnOk,  NULL, NULL, NULL);
//}
void OnBtnOk(HPARA hObj)
{
TSysCfg *pSys=&gSysCfg;
DWORD IPAddress = 0;
int i;
WORD wIPTmp = 0;
//BYTE byTmp=0;
	for( i=0;i<4;i++)
	{
		IPAddress <<= 8;
	//	IPAddress |= a2i(&BGroupNet[i*4], 3);
		wIPTmp = a2i(&BGroupNet[i*4], 3);
		if( wIPTmp>=0x100 )
		{
			MsgBox("提示","非法设置!!!");
			MySleep(1500);
			return;
		}
		else
		{
			IPAddress |= wIPTmp;
		}
	}		
	pSys->dwNetLIP = IPAddress;

	IPAddress = 0;
	for( i=0;i<4;i++)
	{
		IPAddress <<= 8;
	//	IPAddress |= a2i(&BMASKNet[i*4], 3);
		wIPTmp = a2i(&BMASKNet[i*4], 3);
		if( wIPTmp>=0x100 )
		{
			MsgBox("提示","非法设置!!!");
			MySleep(1500);
			return;
		}
		else
		{
			IPAddress |= wIPTmp;
		}
	}		
	pSys->dwNetLMask = IPAddress;

	IPAddress = 0;
	for( i=0;i<4;i++)
	{
		IPAddress <<= 8;
	//	IPAddress |= a2i(&BGATENet[i*4], 3);
		wIPTmp = a2i(&BGATENet[i*4], 3);
		if( wIPTmp>=0x100 )
		{
			MsgBox("提示","非法设置!!!");
			MySleep(1500);
			return;
		}
		else
		{
			IPAddress |= wIPTmp;
		}
	}		
	pSys->dwIP_Gate = IPAddress;

	pSys->wLocalPort = a2i( BPortIDNet, strlen(BPortIDNet) );
    pSys->byTCPUDPMode = lsTcpUdp.nSelectID?0x01:0x55;
    pSys->byNetMode = lsMode.nSelectID;
#if(MOS_LINUX)
	sync();
#endif
//  WinClose();//关闭提示窗口

	FreshNetPort();
}
void OnTcpUdp(HPARA hObj)
{
TListInfo *p=(TListInfo *)hObj;

	if(p->nSelectID)
		p->pszMsg = "TCP";
	else
		p->pszMsg = "UDP";
}
void OnWorkMode(HPARA hObj)
{
TListInfo *p=(TListInfo *)hObj;

	switch(p->nSelectID)
	{
	case 0: p->pszMsg = "客户机模式";break;
	case 1: p->pszMsg = "服务器模式";break;
	case 2: p->pszMsg = "混合模式";break;
	}
}
/*void OnKey(HPARA hPara,DWORD dwKey)
{

	switch(dwKey)
	{
	case KEY_ESC:
        AckMsgBox("提示", "是否保存修改",OnBtnOk,  NULL, (FV_H)WinClose, NULL);
        bIsEsc = TRUE;
		break;
	default:
		DefaultOnKey(hPara, dwKey, FALSE);
		return;
	}
	WinOnPaint();
}*/
#endif
