///////////////////////////////////////////////////////////////
//	文 件 名 : SetDMDataMode.c 
//	文件功能 : 日月冻结数据采集模式设置
//	作    者 : LQ
//	创建时间 : 24年5月10日
//	项目名称 ：
//	操作系统 : 
//	备    注 : 
//	历史记录 : 
///////////////////////////////////////////////////////////////
#include "Flats.h"
#if(MD_CSG2015)
#include "../../LCDcfg.h"
TSysCfg *pCfg=&gSysCfg;
static void OnCreate(HPARA hPara);
static void OnDModeSlt(HPARA hObj);
static void OnMModeSlt(HPARA hObj);
static void OnBtnOk(HPARA hObj);
static TListCtrl DMode={0,2};

const WIN_STRUCT g_dmMODE[] = 
{
	{CT_STATIC,		1,	PS_WIN_CENT,	0,	"数据采集模式设置", NULL, NULL,	 NULL,	0},
	{CT_STATIC,		6,0,0,	"日冻结:",	NULLP, NULLP, NULLP, 0},
	{CT_LISTCTRL,	6,8,10, NULLP,		&DMode, OnDModeSlt, NULLP, 0},
	
	{CT_BTN,		11,PS_WIN_CENT|PS_FORWAD|4,	6, "确定",	NULLP, OnBtnOk, NULLP, 0},
	{CT_BTN_CANCEL,	11,PS_WIN_CENT|4,			6, "取消",	NULLP, NULL,	NULLP, 0},
};

void SetDMDataMode(HPARA hUser)
{
TWin *pWin = WinOpenOnDesk();
TDCCfg *p;
	
	CHECKPTR0(pWin);
	
	p=&pWin->iCfg;
	p->fOnCreate = OnCreate;
	SetWinStruct(p, g_dmMODE, ArraySize(g_dmMODE),1);
	WinOnActive(pWin);
}
void OnCreate(HPARA hPara)
{	
	DMode.nSelectID = pCfg->dwDMDataMode&BIT0;		//获取日冻结抄读方式
}

void OnDModeSlt(HPARA hObj)
{
TListInfo *p=(TListInfo *)hObj;
	
	switch(p->nSelectID)
	{
	case 0:	
		p->pszMsg = " 电表冻结 ";	
		break;
	default:
		p->pszMsg = " 实时转存 ";	
		break;
	}
}

void OnBtnOk(HPARA hPara)
{
DWORD dwDMode;
BOOL bRc;
	
	bRc = TRUE;
	dwDMode = DMode.nSelectID;

	if ((pCfg->dwDMDataMode&BIT0) != dwDMode)
		sys_CSGSetDMDataMode(dwDMode);

	MySleep(300);
	WinClose();
}
#endif