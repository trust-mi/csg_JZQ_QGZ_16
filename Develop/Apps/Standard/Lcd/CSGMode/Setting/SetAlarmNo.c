///////////////////////////////////////////////////////////////
//	文 件 名 : SetTerminalNo.c 
//	文件功能 : 设置终端地址
//	作    者 : 孙宏伟
//	创建时间 : 
//	项目名称 ：版本管理
//	操作系统 : 
//	备    注 : 移植原国网界面
//	历史记录 : 
///////////////////////////////////////////////////////////////
#include "Flats.h"
#if(MD_CSG2015)
#include "../../LCDcfg.h"
static char AlarmNo[4];
static void OnCreate(HPARA hPara);
static void OnBtnOk(HPARA hObj);
extern void ViewAlarmInfo(HPARA hPara);

const WIN_STRUCT g_wsAN[] = 
{
	{CT_STATIC, 3|PS_ROW_CENT,1,0, "查询最近第", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_DIT,	3,12,4, NULLP,	NULLP, NULLP, AlarmNo, 3},
	{CT_STATIC, 3|PS_ROW_CENT,17,0, "条", NULLP, NULLP, NULLP, 0},
	{CT_STATIC, 6|PS_ROW_CENT,PS_WIN_CENT,0, "告 警 事 件", NULLP, NULLP, NULLP, 0},

	{CT_BTN,	11,PS_WIN_CENT|PS_FORWAD|4,6, "确定", NULLP, OnBtnOk, NULLP, BTN_MOD_ADDR},
	{CT_BTN_CANCEL,	11,PS_WIN_CENT|4,6, "取消",NULLP, NULL, NULLP, 0},
};

void SetAlarmNo(HPARA hUser)
{
TWin *pWin = WinOpenOnDesk();
TDCCfg *p;

	CHECKPTR0(pWin);
   	SetCanAutoClose(FALSE);	
	p=&pWin->iCfg;
	p->fOnCreate = OnCreate;
	SetWinStruct(p, g_wsAN, ArraySize(g_wsAN),1);
	WinOnActive(pWin);
}

void OnCreate(HPARA hPara)
{
	DF_sprintf(AlarmNo,"001");
}

void OnBtnOk(HPARA hObj)
{
int nAlmNo = 0;
	
	nAlmNo = a2i(AlarmNo,strlen(AlarmNo));
	if( (nAlmNo<=0)||(nAlmNo>400))
	{
		MsgBox("提示","无效告警序号!");
		MySleep(1000);
		WinClose();
		return;
	}
	ViewAlarmInfo((HPARA)nAlmNo);
}
#endif
