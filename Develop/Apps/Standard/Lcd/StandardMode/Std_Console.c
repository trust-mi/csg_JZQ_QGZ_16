///////////////////////////////////////////////////////////////
//	文 件 名 : Std_Console.c
//	文件功能 : 
//	作    者 : 赵红军
//	创建时间 : 2014年8月21日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 :
//	历史记录 : 
//	2014.8.20 zhj 增加事件循环抄的开关用于电能表事件上报测试
//  2014.10.29 zhj 定义控制面板中BIT2为追补3天数据开关，默认关闭
///////////////////////////////////////////////////////////////
#include "Flats.h"
#if(LCD_SHOW_MODE==LSM_STD)

extern BYTE gbyPassOK;
extern void CheckPass( FV_H fvh );

static void OnCreate(HPARA hPara);
static void OnBtnOk(HPARA hPara);
static void OnBtnAsk(HPARA hPara);
static char BHostAddress[7];

static TListCtrl lsConsole0={0,2}; //BIT0-总线模式
static void OnConsole0(HPARA hObj);
static TListCtrl lsConsole1={0,2}; //BIT1-事件循抄
static TListCtrl lsConsole2={0,2}; //BIT2-向前追补 zhj 2014.10.29 

const WIN_STRUCT g_wsCON[] = 
{
	{CT_STATIC,		0,	1,	0,	"总线抄表",	NULL,		NULL,			NULL,	0},
	{CT_LISTCTRL,	0,	10,	8,	NULLP,		&lsConsole0,OnConsole0,		NULLP,	0},
	{CT_STATIC,		3,	1,	0,	"事件循抄",	NULL,		NULL,			NULL,	0},  // zhj 2014.8.20
	{CT_LISTCTRL,	3,	10,	8,	NULLP,		&lsConsole1,OnConsole0,		NULLP,	0},
	{CT_STATIC,		6,	1,	0,	"向前追补",	NULL,		NULL,			NULL,	0},  // zhj 2014.10.29
	{CT_LISTCTRL,	6,	10,	8,	NULLP,		&lsConsole2,OnConsole0,		NULLP,	0},
	{CT_BTN,		12,	3,	6,	"设置",		NULL,		OnBtnAsk,		NULL,	0},
	{CT_BTN_CANCEL,	12,	11,	6,	"取消",		NULL,		NULL,			NULL,	0},
};

void SetConsole(HPARA hUser)
{
TWin *pWin;
TDCCfg *p;
TSysCfg *pSysCfg=&gSysCfg;

	memset( BHostAddress,'\0', sizeof(BHostAddress) );
	if((gbyPassOK == 0)&&(pSysCfg->dwLcdPass!=0xFFFFFFFF))
	{
		CheckPass( SetConsole );
		return;
	}
	pWin=WinOpenOnDesk();
	if(NULL==pWin)
		return ;
	
	p=&pWin->iCfg;

	p->fOnCreate = OnCreate;
	p->pszStatus= "控制面板";

	pWin->ibKeepBackGround = TRUE;
	SetWinStruct( p, g_wsCON, ArraySize(g_wsCON), 1 );
	WinOnActive(pWin);
}

void OnCreate(HPARA hPara)
{
TSysCfgEx *pSysCfgEx=&gSysCfgEx;

	lsConsole0.nSelectID = (pSysCfgEx->dwBitConsole&BIT0)?1:0;
	lsConsole1.nSelectID = (pSysCfgEx->dwBitConsole&BIT1)?1:0;
	lsConsole2.nSelectID = (pSysCfgEx->dwBitConsole&BIT2)?1:0; //zhj 2014.10.29
}

void OnBtnAsk(HPARA hPara)
{
	AckMsgBox("确认", "确认修改参数?",OnBtnOk,  NULL, NULL, NULL);
}

void OnBtnOk(HPARA hPara)
{
TSysCfgEx *pSysCfgEx=&gSysCfgEx;

	pSysCfgEx->dwBitConsole &= ~BIT0;
	pSysCfgEx->dwBitConsole |= (lsConsole0.nSelectID);

	pSysCfgEx->dwBitConsole &= ~BIT1;
	pSysCfgEx->dwBitConsole |= (lsConsole1.nSelectID<<1);

	pSysCfgEx->dwBitConsole &= ~BIT2;
	pSysCfgEx->dwBitConsole |= (lsConsole2.nSelectID<<2); //zhj 2014.10.29

	MsgBox(NULL, "正在存储...");
	WinClose();//关闭提示窗口
	WinClose();
#if(MOS_LINUX)
	sync();
#endif
}

void OnConsole0(HPARA hObj)
{
TListInfo *p=(TListInfo *)hObj;
	
	switch(p->nSelectID)
	{
	case 0:	p->pszMsg = "关闭";		break;
	case 1:	p->pszMsg = "打开";		break;
	default : break;
	}
}

#endif

