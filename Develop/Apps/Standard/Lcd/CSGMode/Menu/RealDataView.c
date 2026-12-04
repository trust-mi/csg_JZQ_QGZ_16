///////////////////////////////////////////////////////////////
//	文 件 名 : CommParaSet.c 
//	文件功能 : 参数设置子菜单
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
static void OnDestroy(HPARA hPara);
extern void SelectTime(HPARA hUser);
extern void MeterSelectMp(HPARA hPara);
const WIN_STRUCT g_wsRDV[] =
{
	{CT_FIXED_MENU, 2,	0,0, "实时数据  ",	NULL,	MeterSelectMp,	NULL, MS_MP_REAL},
	{CT_FIXED_MENU, 6,	0,0, "历史日数据",	NULL,	SelectTime,		NULL, TIMETYPE_DAY},
	{CT_FIXED_MENU, 8,	0,0, "历史月数据",	NULL,	SelectTime,		NULL, TIMETYPE_MON},
	{CT_FIXED_MENU, 10,	0,0, "立即抄表  ",	NULL,	MeterSelectMp,	NULL, MS_MP_DIRECT},
};

void RealDataView(HPARA hPara)
{
TWin *pWin = WinOpenOnDesk();
TDCCfg *p;

	CHECKPTR0(pWin);
	SetCanAutoClose(FALSE);
	p=&pWin->iCfg;
	p->fOnDestroy = OnDestroy;
	SetWinStruct( p, g_wsRDV, ArraySize(g_wsRDV), 1 );
	SetLineInfoEx(FONT16, 4, p );
	WinOnActive(pWin);
}
void OnDestroy(HPARA hPara)
{
	SetCanAutoClose(TRUE);
}
#endif//#if(MD_CSG2015)