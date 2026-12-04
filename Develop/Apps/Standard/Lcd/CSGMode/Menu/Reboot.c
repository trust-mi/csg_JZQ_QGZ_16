#if(0)///////////////////////////////////////////////////////////////
//	文 件 名 : Reboot.c 
//	文件功能 : 
//	作    者 : 孙宏伟
//	创建时间 : 2015年3月5日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 :
/*	历史记录 :
zsm 2015年9月30日 液晶增加终端CT校准
*/ 
#endif///////////////////////////////////////////////////////////////
#include "Flats.h"
#if(MD_CSG2015)
#include "../../LCDcfg.h"
void SysReset(HPARA);
#if(LCD_SHOW_MODE==LSM_CSG_LCT)
//extern void CTSet(HPARA);
extern void SetCTMenu(HPARA hUser);
#endif
const WIN_STRUCT g_wsSpOp[]=
{
	{CT_FIXED_MENU, 2,0,0, "硬件初始化",	 NULL, SysReset, NULL, REBOOT_HARDWARE},
	{CT_FIXED_MENU, 0,0,0, "数据区初始化",   NULL, SysReset, NULL, REBOOT_DATA},
	{CT_FIXED_MENU, 0,0,0, "参数数据初始化", NULL, SysReset, NULL, REBOOT_PARA},
};

void RebootMenu(HPARA hPara)
{
TWin *pWin;
TDCCfg *p;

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
		if(byType == REBOOT_PARA)
			InitPara(4);//初始化参数
		sys_AddSta(1,1);	//初始化数据
	}
	SystemReset("液晶复位！");//硬件复位
}

void SysReset(HPARA hPara)
{
	AckMsgBox("确认", "确认要初始化?",SysReset2, hPara, NULL, NULL);
}

#endif
