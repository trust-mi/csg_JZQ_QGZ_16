///////////////////////////////////////////////////////////////
//	文 件 名 : Std_SpecialOperate160X160.c
//	文件功能 : 
//	作    者 : 赵红军
//	创建时间 : 2014年7月21日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 :
//	历史记录 : 
//	2014.7.12 zhj 增加控制面板菜单，对总线抄表模式等开关做控制 
///////////////////////////////////////////////////////////////
#include "Flats.h"
#if(LCD_SHOW_MODE==LSM_STD)

extern void SetPass(HPARA);
extern void CheckPass( FV_H fvh );
extern void FreshIDPara(BOOL bThisTime);
extern void SetCertify(HPARA hUser);
extern void SetConsole(HPARA hUser);
static void SynIDInfo(HPARA);
static void SetDefaultSD(HPARA);
#if(MUSER==MAR_JIANG_SU)
static void LcdStartSearch(HPARA hPara);
#endif
#if(MUSER==MAR_SHAN_DONG)
static void RS232Switch(HPARA hPara);
static void RS485Switch(HPARA hPara);
extern BOOL bRS232InWatch;
extern DWORD dwRS232WatchSTime;
#elif(MUSER==MAR_HU_NAN)
static void RS485Switch(HPARA hPara);
#endif
void SysReset(HPARA);
extern void SetLcdTime(HPARA hUser);
extern void ViewNetStatus(HPARA hUser);
extern BOOL StartSearch2(void);
extern BYTE gbyPassOK;
extern BYTE byRS485InMeter;
const WIN_STRUCT g_wsSpOp[]=
{
	{CT_FIXED_MENU, 0,PS_WIN_CENT,0, "硬件初始化",	NULL,	SysReset,		NULL, 0},
	{CT_FIXED_MENU, 0,PS_WIN_CENT,0, "数据区初始化",	NULL,	SysReset,		NULL, 1},
	{CT_FIXED_MENU, 0,PS_WIN_CENT,0, "参数数据初始化",	NULL,	SysReset,		NULL, 2},
	{CT_FIXED_MENU, 0,PS_WIN_CENT,0, "恢复默认时段",	NULL,	SetDefaultSD,	NULL, 4},
	{CT_FIXED_MENU, 0,PS_WIN_CENT,0, "认证方案设置",	NULL,	SetCertify,		NULL, 0},
	{CT_FIXED_MENU, 0,PS_WIN_CENT,0, "控制面板",		NULL,	SetConsole,		NULL, 0},
#if(MUSER==MAR_JIANG_SU)
	{CT_FIXED_MENU, 0,PS_WIN_CENT,0, "启动搜索电表",	NULL,	LcdStartSearch,		NULL, 0},
#endif
#if(MUSER==MAR_SHAN_DONG)
	{CT_FIXED_MENU, 0,PS_WIN_CENT,0, "232口状态切换",	NULL,	RS232Switch,		NULL, 0},
	{CT_FIXED_MENU, 0,PS_WIN_CENT,0, "485口状态切换",	NULL,	RS485Switch,		NULL, 0},
#elif(MUSER==MAR_HU_NAN)
	{CT_FIXED_MENU, 0,PS_WIN_CENT,0, "485口状态切换",	NULL,	RS485Switch,		NULL, 0},	
#endif
};

void SpecialOperate(HPARA hPara)
{
	TWin *pWin;
	TDCCfg *p;

	if((gbyPassOK == 0)&&(gSysCfg.dwLcdPass!=0xFFFFFFFF))
	{
		CheckPass( SpecialOperate );
		return;
	}
	pWin = WinOpenOnDesk();
	CHECKPTR0(pWin);

	p=&pWin->iCfg;

	SetWinStruct(p, g_wsSpOp, ArraySize(g_wsSpOp), 2);
	SetLineInfoEx(FONT16, 4, p );
	WinOnActive(pWin);
}

void SysReset2(HPARA hPara)
{
BYTE byType=(BYTE)hPara; //0-硬件 1-数据 2-参数及数据

	if(byType) //数据区初始化
	{
		InitFKData();
		if(byType == 2)
			InitPara(4);
		sys_AddSta(1,1);
		WriteMPCfgs();
	}
#if(LCD_EN)
	SystemReset("LCD RESTART！");
#else
	SystemReset("液晶复位！");
#endif
}

void SysReset(HPARA hPara)
{
#if(LCD_EN)
	AckMsgBox("SURE", "SURE TO RESTART?",SysReset2, hPara, NULL, NULL);
#else
	AckMsgBox("确认", "确认要初始化?",SysReset2, hPara, NULL, NULL);
#endif
}

#if(MUSER==MAR_JIANG_SU)
void LcdStartSearch(HPARA hPara)
{
    if ( StartSearch2())
    {
		MsgBox(NULL,"启动成功！");
    }
	else
	{
		MsgBox(NULL,"启动失败！");
	}
	MySleep(3000);
	WinClose();
}
#endif

void SynIDInfo2(HPARA hPara)
{
	FreshIDPara(0);
	MsgBox(NULL, "10s后启动节点同步");
	MySleep(3000);
	WinClose();
}
void SynIDInfo(HPARA hPara)
{
	AckMsgBox("确认","重新同步路由节点?",SynIDInfo2,  NULL, NULL, NULL);
}

void SetDefaultSD2(HPARA hPara)
{
TSysCfg *pSys=&gSysCfg;

	memset(pSys->wCBStartTm,0,sizeof(pSys->wCBStartTm));
	memset(pSys->wCBEndTm,0,sizeof(pSys->wCBEndTm));
	pSys->wCBStartTm[0] = MW(0,10) ;
	pSys->wCBEndTm[0] = MW(23,50);
}

void SetDefaultSD(HPARA hPara)
{
	AckMsgBox("确认","改为[0:10-23:50]?",SetDefaultSD2,  NULL, NULL, NULL);
}

#if(MUSER==MAR_SHAN_DONG)
void SwitchToWH(HPARA hPara)
{
	bRS232InWatch = FALSE;
	dwRS232WatchSTime = 0;
	Trace("RS232口切换为维护状态!");
}
void SwitchToWatch(HPARA hPara)
{
	bRS232InWatch = TRUE;
	dwRS232WatchSTime = gdwRunCount;
	Trace("RS232口切换为监测状态!");
}
void RS232Switch(HPARA hPara)
{
	if(bRS232InWatch)
		AckMsgBox("确认", "切换到维护状态?",SwitchToWH, NULL, NULL, NULL);
	else
		AckMsgBox("确认", "切换到监测状态?",SwitchToWatch, NULL, NULL, NULL);
}
#endif

#if((MUSER==MAR_HU_NAN)||(MUSER==MAR_SHAN_DONG))
void SwitchToWH2(HPARA hPara)
{
	byRS485InMeter = 0;
	Trace("II RS485口切换为维护状态!");
}
void SwitchToMeter(HPARA hPara)
{
	byRS485InMeter = 2;
	Trace("II RS485口切换为抄表状态!");
}
void RS485Switch(HPARA hPara)
{
	if(byRS485InMeter==2)
		AckMsgBox("确认", "切换到维护状态?",SwitchToWH2, NULL, NULL, NULL);
	else
		AckMsgBox("确认", "切换到抄表状态?",SwitchToMeter, NULL, NULL, NULL);
}
#endif

#endif