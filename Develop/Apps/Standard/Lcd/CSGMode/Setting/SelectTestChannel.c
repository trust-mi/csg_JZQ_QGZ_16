///////////////////////////////////////////////////////////////
//	文 件 名 : SetTestChannel.c 
//	文件功能 : 测试通道设置
//	作    者 : 孙宏伟
//	创建时间 : 2015年3月4日
//	项目名称 ：版本管理
//	操作系统 : 
//	备    注 : 
//	历史记录 : 
///////////////////////////////////////////////////////////////
#include "Flats.h"
#if(MD_CSG2015)
#include "../../LCDcfg.h"
static void OnCreate(HPARA hPara);
static void OnPortSlt(HPARA hObj);
static void OnBtnOk(HPARA hObj);
static TListCtrl lsPort={0,3};
extern void SetTestChanel(HPARA hUser);

const WIN_STRUCT g_wsSTC[] = 
{
	{CT_STATIC, 2|PS_ROW_CENT,PS_WIN_CENT,0, "请选择端口", NULLP, NULLP, NULLP, 0},
	{CT_LISTCTRL,5,PS_WIN_CENT,11, NULLP,	&lsPort, OnPortSlt, NULLP, 0},

	{CT_BTN,	9,PS_WIN_CENT|PS_FORWAD|4,6, "确定", NULLP, OnBtnOk, NULLP, BTN_MOD_TC},
	{CT_BTN_CANCEL,	9,PS_WIN_CENT|4,6, "取消",NULLP, NULL, NULLP, 0},
};

void SelectTestChanel(HPARA hUser)
{
TWin *pWin = WinOpenOnDesk();
TDCCfg *p;

	CHECKPTR0(pWin);

	p=&pWin->iCfg;
	p->fOnCreate = OnCreate;
	SetWinStruct(p, g_wsSTC, ArraySize(g_wsSTC),1);
	WinOnActive(pWin);
}
void OnCreate(HPARA hPara)
{
	lsPort.nSelectID = 0;
}



void OnPortSlt(HPARA hObj)
{
TListInfo *p=(TListInfo *)hObj;
	
	switch(p->nSelectID)
	{
	case 0:	p->pszMsg = "RS 485- I ";	break;
	case 1:	p->pszMsg = "RS 485-I I";	break;
	case 2:	p->pszMsg = "RS 485-III";	break;
	}
}

void OnBtnOk(HPARA hPara)
{
BYTE byNo = 0;
	byNo = (BYTE)(lsPort.nSelectID+1);
	SetTestChanel((HPARA)byNo);
}
#endif