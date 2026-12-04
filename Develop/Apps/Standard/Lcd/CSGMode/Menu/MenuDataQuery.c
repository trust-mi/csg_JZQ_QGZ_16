///////////////////////////////////////////////////////////////
//	文 件 名 : DataQuery.c 
//	文件功能 : 数据查询菜单
//	作    者 : 孙宏伟
//	创建时间 : 2015年3月2日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 :
//	历史记录 : 
///////////////////////////////////////////////////////////////
#include "Flats.h"
#if(MD_CSG2015)
#include "../../LCDcfg.h"
#if(LCD_SHOW_MODE == LSM_CSG_CON)
extern void SetAlarmNo(HPARA hUser);
extern void LcdChaoBiaoInfo(HPARA hPara);

extern void RealDataView(HPARA hPara);
#elif(LCD_SHOW_MODE==LSM_CSG_LCT)
extern void MeterSelectMp(HPARA hPara);
#endif
extern void SelectTime(HPARA hUser);

const WIN_STRUCT g_wsRDM[]=
{
#if(LCD_SHOW_MODE ==LSM_CSG_CON)
	{CT_FIXED_MENU, 2 ,0,0, "抄表统计数据",	NULL, LcdChaoBiaoInfo,	NULL, 0},
	{CT_FIXED_MENU, 0 ,0,0, "异 常 告 警",	NULL, SetAlarmNo,		NULL, 0},
	{CT_FIXED_MENU, 0 ,0,0, "历史数据显示", NULL, SelectTime,		NULL, TIMETYPE_HIS},
	{CT_FIXED_MENU, 0 ,0,0, "实时数据显示", NULL, RealDataView,		NULL, 0},
#elif(LCD_SHOW_MODE == LSM_CSG_LCT)
	{CT_FIXED_MENU, 3 ,0,0, "当前电量数据",	NULL, MeterSelectMp,	NULL, MS_MP_ENGY},
	{CT_FIXED_MENU, 0 ,0,0, "历史日数据",	NULL, SelectTime,	NULL, TIMETYPE_DAY},
	{CT_FIXED_MENU, 0 ,0,0, "历史月数据",	NULL, SelectTime,	NULL, TIMETYPE_MON},
#endif
	
};

void DataQueryMenu(void)
{
TWin *pWin = WinOpenOnDesk();
TDCCfg *p;

	CHECKPTR0( pWin );
	p=&pWin->iCfg;
	SetLineInfoEx(FONT16, 4, p );
	SetWinStruct( p, g_wsRDM, ArraySize(g_wsRDM), 1 );
	WinOnActive(pWin);
}
#endif//#if(MD_CSG2015)
