///////////////////////////////////////////////////////////////
//	文 件 名 : MeterPointMaintain.c  
//	文件功能 : 测量点参数设置界面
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
extern void AddMeterPara(HPARA);
extern void MeterSelectMp(HPARA);
extern void CheckPass( FV_H fvh );
static void OnDestroy(HPARA hPara);

const WIN_STRUCT g_wsMMPM[]=
{
	//{CT_FIXED_MENU, 1,PS_WIN_CENT,0, "维护表计",	NULL,	AddMeterPara,	NULL, 0},
	{CT_FIXED_MENU, 3,PS_WIN_CENT,0, "表计",	NULL,	MeterSelectMp,	NULL, MS_MP_MODIFY},
	{CT_FIXED_MENU, 0,PS_WIN_CENT,0, "删除表计",	NULL,	MeterSelectMp,	NULL, MS_MP_DEL},
};

void MaintainMeterPara(HPARA hPara)
{
TWin *pWin;
TDCCfg *p;

	pWin = WinOpenOnDesk();
	CHECKPTR0(pWin);
   	SetCanAutoClose(FALSE);
	p=&pWin->iCfg;
	p->fOnDestroy = OnDestroy;
	SetWinStruct(p, g_wsMMPM, ArraySize(g_wsMMPM), 1);
	SetLineInfoEx(FONT16, 4, p );
	WinOnActive(pWin);
}
void OnDestroy(HPARA hPara)
{
	SetCanAutoClose(TRUE);
}
#endif