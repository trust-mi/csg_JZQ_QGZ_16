///////////////////////////////////////////////////////////////
//	文 件 名 : Std_SetCertify.c
//	文件功能 : 
//	作    者 : 赵红军
//	创建时间 : 2014年6月30日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 :
//	历史记录 : 
//	2014.6.30 zhj 增加日志记录开关，默认关闭，打开后开始记录日志，复位后自动恢复为关闭状态
///////////////////////////////////////////////////////////////
#include "Flats.h"
#if(LCD_SHOW_MODE==LSM_STD)

extern BYTE gbyPassOK;
extern BOOL bSaveErrFrameEn;//允许保存异常通讯帧
extern void CheckPass( FV_H fvh );

static void OnCreate(HPARA hPara);
static void OnBtnOk(HPARA hPara);
static void OnBtnAsk(HPARA hPara);
static char BHostAddress[7];

static TListCtrl lsCertify={0,3};
static void OnCertifySel(HPARA hObj);
static TListCtrl lsCll={0,2};
static void OnCllSel(HPARA hObj);
static TListCtrl lsHourDD={0,2};
static void OnHourDDSel(HPARA hObj);
static TListCtrl lsLog={0,2};
static void OnLogSel(HPARA hObj);

const WIN_STRUCT g_wsSLC[] = 
{
	{CT_STATIC,		0,	0,	0,	"认证号",NULL,	NULL,	NULL,  0},
	{CT_LISTCTRL,	0,	6,	13,	NULLP,	&lsCertify, OnCertifySel, NULLP, 0},
	{CT_STATIC,		3,	0,	0,	"采集器",NULL,	NULL,	NULL,  0},
	{CT_LISTCTRL,	3,	6,	13,	NULLP,	&lsCll, OnCllSel, NULLP, 0},
	{CT_STATIC,		6,	0,	0,	"重点表",NULL,	NULL,	NULL,  0},
	{CT_LISTCTRL,	6,	6,	13,	NULLP,	&lsHourDD, OnHourDDSel, NULLP, 0},
	{CT_STATIC,		9,	0,	0,	"日  志",NULL,	NULL,	NULL,  0},		//zhj 2014.6.30
	{CT_LISTCTRL,	9,	6,	13,	NULLP,	&lsLog, OnLogSel, NULLP, 0},	//zhj 2014.6.30
	{CT_BTN,		12,	3,	6,	"设置",	NULL,	OnBtnAsk,	NULL,	0},
	{CT_BTN_CANCEL,	12,	11,	6,	"取消",	NULL,	NULL,		NULL,	0},
};


void SetCertify(HPARA hUser)
{
TWin *pWin;
TDCCfg *p;
TSysCfg *pSysCfg=&gSysCfg;

	memset( BHostAddress,'\0', sizeof(BHostAddress) );
	if((gbyPassOK == 0)&&(pSysCfg->dwLcdPass!=0xFFFFFFFF))
	{
		CheckPass( SetCertify );
		return;
	}
	pWin=WinOpenOnDesk();
	if(NULL==pWin)
		return ;
	
	p=&pWin->iCfg;

	p->fOnCreate = OnCreate;
	p->pszStatus= "认证方案修改";

	pWin->ibKeepBackGround = TRUE;
	SetWinStruct( p, g_wsSLC, ArraySize(g_wsSLC), 1 );
	WinOnActive(pWin);
}

void OnCreate(HPARA hPara)
{
TSysCfg *pSysCfg=&gSysCfg;

	switch(pSysCfg->byPSWDNo)
	{
	case 255:	lsCertify.nSelectID = 2;	break;
	case 1:		lsCertify.nSelectID = 1;	break;
	default:	lsCertify.nSelectID = 0;	break;
	}
	
	lsCll.nSelectID = (pSysCfg->byRouter&BIT1)>>1;
	lsHourDD.nSelectID = (pSysCfg->byRouter&BIT2)>>2;
	lsLog.nSelectID = bSaveErrFrameEn ? 1:0; //zhj 2014.6.30
}

void OnBtnAsk(HPARA hPara)
{
	AckMsgBox("确认", "确认修改认证方案?",OnBtnOk,  NULL, NULL, NULL);
}
void OnBtnOk(HPARA hPara)
{
TSysCfg *pSysCfg=&gSysCfg;

	switch(lsCertify.nSelectID)
	{
	case 0: pSysCfg->byPSWDNo = 0;		break;
	case 1: pSysCfg->byPSWDNo = 1;		break;
	case 2: pSysCfg->byPSWDNo = 255;	break;
	}

	pSysCfg->byRouter &= ~BIT1;
	pSysCfg->byRouter |= (lsCll.nSelectID<<1);

	pSysCfg->byRouter &= ~BIT2;
	pSysCfg->byRouter |= (lsHourDD.nSelectID<<2);

	bSaveErrFrameEn = (lsLog.nSelectID==1); //zhj 2014.6.30

	MsgBox(NULL, "正在存储...");
//	FreshPara(FLAG_SYS);
	WinClose();//关闭提示窗口
	WinClose();
#if(MOS_LINUX)
	sync();
#endif
}

void OnCertifySel(HPARA hObj)
{
TListInfo *p=(TListInfo *)hObj;
	
	switch(p->nSelectID)
	{
#if(LCD_EN)
	case 0:	p->pszMsg = "0-NO AUTH";		break;
	case 1:	p->pszMsg = "1-SOFT AUTH";	break;
	case 2:	p->pszMsg = "255-HARD AUTH";	break;
#else
	case 0:	p->pszMsg = "0-不认证";		break;
	case 1:	p->pszMsg = "1-软件认证";	break;
	case 2:	p->pszMsg = "255-硬件认证";	break;
#endif
	default : break;
	}
}

void OnCllSel(HPARA hObj)
{
TListInfo *p=(TListInfo *)hObj;
	
	switch(p->nSelectID)
	{
	case 0:	p->pszMsg = "不判地址";		break;
	case 1:	p->pszMsg = "绑定地址";		break;
	default : break;
	}
}

void OnHourDDSel(HPARA hObj)
{
TListInfo *p=(TListInfo *)hObj;
	
	switch(p->nSelectID)
	{
	case 0:	p->pszMsg = "终端冻结";		break;
	case 1:	p->pszMsg = "电表冻结";		break;
	default : break;
	}
}

void OnLogSel(HPARA hObj) //zhj 2014.6.30
{
TListInfo *p=(TListInfo *)hObj;
	
	switch(p->nSelectID)
	{
	case 0:	p->pszMsg = "不记录";		break;
	case 1:	p->pszMsg = "记录";			break;
	default : break;
	}
}

#endif

