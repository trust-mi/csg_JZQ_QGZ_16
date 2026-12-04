///////////////////////////////////////////////////////////////
//	文 件 名 : RunMaintain.c 
//	文件功能 : 
//	作    者 : 孙宏伟
//	创建时间 : 2015年2月6日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 :
//	历史记录 : 
///////////////////////////////////////////////////////////////
#include "Flats.h"
#if(MD_CSG2015)
#include "../../LCDcfg.h"
extern BYTE gbyPassOK;
extern void CheckPass( FV_H fvh );
extern void RebootMenu(HPARA hPara);
extern void LcdSet(HPARA hPara);
extern void SetPass(HPARA hUser);
extern void MeterSelectMp(HPARA hPara);
extern void ViewModule(HPARA hUser);
extern void TerminalNo(HPARA hUser);
extern void SetLcdTime(HPARA hUser);
extern void SelectTestChanel(HPARA hUser);
extern void SetMAClNo(HPARA hUser);
extern void MenuMpStatus(HPARA hUser);
extern void SetDataFormat(HPARA hUser);
extern void SearchMetMenu(HPARA hPara);
extern void USBFunc(HPARA hUser);
extern void SetDMDataMode(HPARA hUser);
#if(LCD_SHOW_MODE == LSM_CSG_LCT)
static void XLClear(HPARA hPara);
extern void SetCTMenu(HPARA hUser);
#if(MT_MODULE == MT_DF6203_FK||MT_MODULE == MT_DF6204)
extern void MenuControl(HPARA hUser);
extern void MenuCTInfo(HPARA hUser);
#endif
#endif
extern BOOL ClearMaxDemand(void);
extern BOOL bLocalWriteEnable;

const WIN_STRUCT g_wsRun[]=
{
	{CT_FIXED_MENU, 1,0,0, "重启终端",		NULL, RebootMenu,	NULL, 0},
	{CT_FIXED_MENU, 0,0,0, "液晶调节",		NULL, LcdSet,		NULL, 0},
#if(LCD_SHOW_MODE==LSM_CSG_CON)
	{CT_FIXED_MENU, 0,0,0, "终端编号",		NULL, TerminalNo,	NULL, 0},
	{CT_FIXED_MENU, 0,0,0, "终端版本",		NULL, ViewModule,	NULL, LCD_VS_SYS},
	{CT_FIXED_MENU, 0,0,0, "终端时间设置",		NULL, SetLcdTime,	NULL, 0},
	{CT_FIXED_MENU, 0,0,0, "界面密码设置",		NULL, SetPass,		NULL, 0},
	{CT_FIXED_MENU, 0,0,0, "测试通道设置",		NULL, SelectTestChanel,	NULL,0},
	{CT_FIXED_MENU, 0,0,0, "信号强度和电池电量",NULL, ViewModule,	NULL, LCD_VS_SIG_BAT},
	{CT_FIXED_MENU, 0,0,0, "无线实时状态",		NULL, ViewModule,	NULL, LCD_VS_NET},
	{CT_FIXED_MENU, 0,0,0, "终端MAC地址设置",	NULL, SetMAClNo,	NULL, 0},
	{CT_FIXED_MENU, 0,0,0, "本地通信模块信息",	NULL, ViewModule,	NULL, LCD_VS_MODUINFO},
	{CT_FIXED_MENU, 0,0,0, "从节点注册设置",	NULL, SearchMetMenu,NULL, 0},
	{CT_FIXED_MENU, 0,0,0, "USB功能",			NULL, USBFunc,NULL, 0},
	{CT_FIXED_MENU, 0,0,0, "数据采集模式设置",	NULL, SetDMDataMode,NULL, 0},
#elif(LCD_SHOW_MODE==LSM_CSG_LCT)
	{CT_FIXED_MENU, 0,0,0, "状态查看",			NULL, MenuMpStatus,	NULL, LCD_VS_STST},
	{CT_FIXED_MENU, 0,0,0, "信号强度和电池电量",NULL, ViewModule,	NULL, LCD_VS_SIG_BAT},
	{CT_FIXED_MENU, 0,0,0, "无线实时状态",		NULL, ViewModule,	NULL, LCD_VS_NET},
#if (0)//(配变 && 在下行通道接入用户表时生效 )
	{CT_FIXED_MENU, 0,0,0, "低压抄表统计数据",		NULL, NULL,NULL, 1},
#endif
	{CT_FIXED_MENU, 0,0,0, "终端时间设置",		NULL, SetLcdTime,	NULL, 0},
	{CT_FIXED_MENU, 0,0,0, "界面密码设置",		NULL, SetPass,		NULL, 0},
	{CT_FIXED_MENU, 0,0,0, "测试通道设置",		NULL, SelectTestChanel,	NULL,0},
	{CT_FIXED_MENU, 0,0,0, "数据格式设置",		NULL, SetDataFormat,	NULL,0},
	{CT_FIXED_MENU, 0,0,0, "最大需量清零",		NULL, XLClear,		NULL, 0},
	#if(MJC_TYPE==MJC_TYPE_RN8302)
	{CT_FIXED_MENU, 0,0,0, "CT状态信息",		&bLocalWriteEnable, MenuCTInfo,	NULL, 0},
	#endif
	#if(MT_MODULE == MT_DF6203_FK)
	{CT_FIXED_MENU, 0,0,0, "控制信息",			&bLocalWriteEnable, MenuControl,	NULL, 0},	
	#endif
	{CT_FIXED_MENU, 0,0,0, "终端编号",			NULL, TerminalNo,	NULL, 0},
	{CT_FIXED_MENU, 0,0,0, "终端版本",			NULL, ViewModule,	NULL, LCD_VS_SYS},
#endif
};

void Run_Maintain(HPARA hUser)
{	
TWin *pWin;
TDCCfg *p;
TSysCfg *pSysCfg=&gSysCfg;
	
	if((gbyPassOK == 0)&&(pSysCfg->dwLcdPass!=0xFFFFFFFF))
	{
		CheckPass( Run_Maintain );
		return;
	}	
	pWin = WinOpenOnDesk();
	CHECKPTR0( pWin );
	p=&pWin->iCfg;
	SetLineInfoEx(FONT16, 0, p );
	SetWinStruct( p, g_wsRun, ArraySize(g_wsRun), 1 );
	WinOnActive(pWin);
}
/************************************************************************/
/* 最大需量清零                                                         */
/************************************************************************/
void DoXlClear(HPARA hPara)
{	
	ClearMaxDemand();
	MsgBox("提示","需量清零成功!");
	MySleep(1500);
	WinClose();

}
void XLClear(HPARA hPara)
{
	AckMsgBox("确认", "确认最大需量清零?",DoXlClear, hPara, NULL, NULL);
}
#endif//#if(MD_CSG2015)