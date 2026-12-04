///////////////////////////////////////////////////////////////
//	文 件 名 : MainMenu.c 
//	文件功能 : 主菜单
//	作    者 : 孙宏伟
//	创建时间 : 2015年3月2日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 :  A）负控测量点0 对应终端交流采样。B）具备输入26 个英文大小写字母、10 个阿拉伯数字、
//				常用符号（. _ : + - @ ! * # % , ~）等字符的功能，满足各类参数设置需求。
//				C）进入清除终端数据界面要求设置界面密码。D) 液晶屏显示的菜单内容必须左对齐。
//	历史记录 : 
///////////////////////////////////////////////////////////////
#include "Flats.h"
#if(MD_CSG2015)
extern void ParaView_Set(HPARA);
extern void Run_Maintain(HPARA);
extern void DataQueryMenu(HPARA);
#if(LCD_SHOW_MODE==LSM_CSG_CON)//集中器
static int lineSpace = 5;
#elif(LCD_SHOW_MODE == LSM_CSG_LCT)//专变
extern void MeterSelectMp(HPARA hPara);
extern void ViewSampleData(HPARA);
extern void EnergyMetering(HPARA);
extern void EnergyMonitor(HPARA);
extern void PowerCutStat(HPARA hUser);
extern void MenuERC(HPARA hUser);
extern void SetAlarmNo(HPARA hUser);
static int lineSpace = 0;
#endif

const WIN_STRUCT g_wsOMM[]=
{
#if(LCD_SHOW_MODE==LSM_CSG_CON)//集中器
	{CT_FIXED_MENU, 2,PS_WIN_LEFT|0,0, "数据查询",NULL, DataQueryMenu, NULL, 0},
#elif(LCD_SHOW_MODE == LSM_CSG_LCT)//专变
	{CT_FIXED_MENU, 0,PS_WIN_LEFT|0,0, "实时数据",		NULL, MeterSelectMp,NULL, 4},
	{CT_FIXED_MENU, 0,PS_WIN_LEFT|0,0, "电能计量",		NULL, DataQueryMenu,NULL, 0},
	{CT_FIXED_MENU, 0,PS_WIN_LEFT|0,0, "电能质量监测",	NULL, EnergyMonitor, NULL, 0},
	{CT_FIXED_MENU, 0,PS_WIN_LEFT|0,0, "停电统计",		NULL, PowerCutStat, NULL, 0},
	{CT_FIXED_MENU, 0,PS_WIN_LEFT|0,0, "事件记录",		NULL, MenuERC,	 NULL, 0},
	{CT_FIXED_MENU, 0,PS_WIN_LEFT|0,0, "异常告警",		NULL, SetAlarmNo, NULL, 0},
#endif
	{CT_FIXED_MENU, 0,PS_WIN_LEFT|0,0, "参数设置与查询",NULL, ParaView_Set,	 NULL, 0},
	{CT_FIXED_MENU, 0,PS_WIN_LEFT|0,0, "终端管理与维护",NULL, Run_Maintain,	 NULL, 0},
};

void OpenMainMenu(void)
{	
TWin *pWin = WinOpenOnDesk();
TDCCfg *p;

	CHECKPTR0( pWin );
	p=&pWin->iCfg;
	SetLineInfoEx(FONT16, lineSpace, p );
	SetWinStruct( p, g_wsOMM, ArraySize(g_wsOMM), 1 );
	WinOnActive(pWin);
}
#endif