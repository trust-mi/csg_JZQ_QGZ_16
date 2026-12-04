///////////////////////////////////////////////////////////////
//	文 件 名 : ParaViewSet.c 
//	文件功能 : 参数查询与设置界面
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
extern BYTE gbyPassOK;
extern void SetCommPara(HPARA hUser);
extern void SetLimitPara(HPARA hUser);
extern void MeterSelectMp(HPARA);
extern void CheckPass( FV_H fvh );
static void OnDestroy(HPARA hPara);
#if(LCD_SHOW_MODE==LSM_CSG_CON)
extern void SetJLPara(HPARA hUser);
#endif

const WIN_STRUCT g_wsParav_s[]=
{
#if(LCD_SHOW_MODE==LSM_CSG_CON)
	{CT_FIXED_MENU, 2,0,0, "通信通道查询与设置"	,	NULL, SetCommPara,	NULL, 0},
	{CT_FIXED_MENU, 0,0,0, "测量点参数查询与设置",	NULL, MeterSelectMp,NULL, MS_MP_MODIFY},
	{CT_FIXED_MENU, 0,0,0, "级联参数查询与设置",	NULL, SetJLPara,	NULL, 0},
	{CT_FIXED_MENU, 0,0,0, "限值参数查询"	,		NULL, SetLimitPara,	NULL, 0},
#elif(LCD_SHOW_MODE == LSM_CSG_LCT)
	{CT_FIXED_MENU, 3,PS_WIN_LEFT|2,0, "1.通信通道设置",   NULL, SetCommPara,NULL, 0},
	{CT_FIXED_MENU, 0,PS_WIN_LEFT|2,0, "2.测量点参数设置", NULL, MeterSelectMp, NULL, MS_MP_MODIFY},
	{CT_FIXED_MENU, 0,PS_WIN_LEFT|2,0, "3.限值参数查询",   NULL, SetLimitPara, NULL, 0},//MS_MP_LIMIT
#endif
};

void ParaView_Set(HPARA hUser)
{	
TWin *pWin;
TDCCfg *p;
TSysCfg *pSysCfg=&gSysCfg;
	
	if((gbyPassOK == 0)&&(pSysCfg->dwLcdPass!=0xFFFFFFFF))
	{
		CheckPass( ParaView_Set );
		return;
	}	
	pWin = WinOpenOnDesk();
	CHECKPTR0( pWin );
	p=&pWin->iCfg;
	SetLineInfoEx(FONT16, 5, p );
	SetWinStruct( p, g_wsParav_s, ArraySize(g_wsParav_s), 1 );
	WinOnActive(pWin);
}

void OnDestroy(HPARA hPara)
{
	SetCanAutoClose(TRUE);
}
#endif