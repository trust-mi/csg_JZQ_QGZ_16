///////////////////////////////////////////////////////////////
//	文 件 名 : OnBtn.c  
//	文件功能 : 确认按钮
//	作    者 : 孙宏伟
//	创建时间 : 2015年02月05日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 :
//	历史记录 : 
///////////////////////////////////////////////////////////////
#include "Flats.h"
#include <string.h>
#include "LCDcfg.h"
static BYTE g_byType;
static void OnBttnOk(HPARA hUser);
//extern void OnBtnPass(HPARA hObj);
extern void OnBtnAddr(HPARA hObj);
extern void OnBtnTime(HPARA hObj);

static char szBuf[30];
const WIN_STRUCT g_wsBtn[] = 
{
	{CT_STATIC,		1, PS_WIN_CENT,				6, szBuf,	NULL, NULL,		NULL, 0},
	{CT_BTN_CANCEL,	8, PS_WIN_CENT|PS_FORWAD|4,	6, "取消",	NULL, NULL,		NULL, 0},
	{CT_BTN,		8, PS_WIN_CENT|4,			6, "确定",	NULL, OnBttnOk, NULL, 0},
};

void OnBtnAsk(HPARA hPara)
{
TWin *pWin=WinOpenOnDesk();
TDCCfg *p;
char *pBuf=NULL;
  
	CHECKPTR0(pWin);
	p=&pWin->iCfg;
	g_byType = (BYTE)(DWORD)hPara;
	memset(szBuf,0,sizeof(szBuf));
	if(g_byType == BTN_MOD_ADDR)
	    pBuf = "确定修改地址?";
	else if(g_byType == BTN_MOD_PWD)
		pBuf = "确定修改密码?";
	else if(g_byType == BTN_MOD_TIME)
		pBuf = "确定修改时间?";
	memcpy(szBuf,pBuf,sizeof(szBuf));
	SetLineInfoEx(FONT16,4, p);
	SetWinStruct( p, g_wsBtn, ArraySize(g_wsBtn), 1 );
	WinOnActive(pWin);
}		

void OnBttnOk(HPARA hObj)
{
	if(g_byType == BTN_MOD_ADDR)
        OnBtnAddr(hObj);	
 	//else if(g_byType == BTN_MOD_PWD)
// 		OnBtnPass(hObj);
 	else if(g_byType == BTN_MOD_TIME)
 		OnBtnTime(hObj);
	WinClose();
}
