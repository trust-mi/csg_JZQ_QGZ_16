///////////////////////////////////////////////////////////////
//	文 件 名 : MenuEngyMonitor.c 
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
#if(LCD_SHOW_MODE == LSM_CSG_LCT)
#include "../../LCDcfg.h"
extern void ViewEnergyMonitor(HPARA hUser);

const WIN_STRUCT g_wsMEM[]=
{
	{CT_FIXED_MENU, 1,0,0, "谐波数据",				NULL, ViewEnergyMonitor,	NULL, ENGY_MON_HARMO},
	{CT_FIXED_MENU, 0,0,0, "电压监测数据",			NULL, ViewEnergyMonitor,	NULL, ENGY_MON_VOLT},
	{CT_FIXED_MENU, 0,0,0, "电压不平衡度越限统计",	NULL, ViewEnergyMonitor,	NULL, ENGY_MON_VOL_LMT},
	{CT_FIXED_MENU, 0,0,0, "电流不平衡度越限统计",	NULL, ViewEnergyMonitor,	NULL, ENGY_MON_CUR_LMT},
	{CT_FIXED_MENU, 0,0,0, "功率因数区段统计数据",	NULL, ViewEnergyMonitor,	NULL, ENGY_MON_FAC},

};

void EnergyMonitor(HPARA hUser)
{	
TWin *pWin = WinOpenOnDesk();
TDCCfg *p;
TSysCfg *pSysCfg=&gSysCfg;

	CHECKPTR0( pWin );
	p=&pWin->iCfg;
	SetLineInfoEx(FONT16, 3, p );
	SetWinStruct( p, g_wsMEM, ArraySize(g_wsMEM), 1 );
	WinOnActive(pWin);
}

#endif//#if(LCD_SHOW_MODE == LSM_CSG_LCT)
#endif//#if(MD_CSG2015)