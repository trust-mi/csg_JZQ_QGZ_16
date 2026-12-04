///////////////////////////////////////////////////////////////
//	文 件 名 : Std_Run_Maintain.C
//	文件功能 : 
//	作    者 : 赵红军
//	创建时间 : 2014年9月16日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 :
//	历史记录 : 
//  2014.9.15  zhj  增加GPRS信息界面
///////////////////////////////////////////////////////////////
#include "Flats.h"
#if(LCD_SHOW_MODE==LSM_STD)
void TerminalData(HPARA hUser);
extern void Manager(HPARA hUser);
extern void LcdRouterInfo(HPARA);
extern void LcdChaoBiaoInfo(HPARA);
extern void SpecialOperate(HPARA hPara);
extern void PageSet(HPARA hUser);
extern void ViewNetStatus(HPARA hUser);
#if(MUSER == MAR_HU_NAN)
static void ViewAlm(HPARA hUser);
#endif
const WIN_STRUCT g_wsRun[]=
{
	{CT_FIXED_MENU, 1,PS_WIN_CENT,0, "1.终端信息",	NULL,	TerminalData,		NULL, 0},
	{CT_FIXED_MENU, 0,PS_WIN_CENT,0, "2.模块信息",	NULL,	LcdRouterInfo,		NULL, 0},
	{CT_FIXED_MENU, 0,PS_WIN_CENT,0, "3.GPRS信息",	NULL,	ViewNetStatus,		NULL, 0},
#if(MUSER == MAR_HU_NAN)
	{CT_FIXED_MENU, 0,PS_WIN_CENT,0, "4.重要事件",	NULL,	ViewAlm,			NULL, 1},
	{CT_FIXED_MENU, 0,PS_WIN_CENT,0, "5.一般事件",	NULL,	ViewAlm,			NULL, 0},
	{CT_FIXED_MENU, 0,PS_WIN_CENT,0, "6.抄表统计",	NULL,	LcdChaoBiaoInfo,	NULL, 0},
	{CT_FIXED_MENU, 0,PS_WIN_CENT,0, "7.现场调试",	NULL,	Manager,		NULL, 0},
	{CT_FIXED_MENU, 0,PS_WIN_CENT,0, "8.终端管理",	NULL,	SpecialOperate,		NULL, 0},
	{CT_FIXED_MENU, 0,PS_WIN_CENT,0, "9.页面设置",	NULL,	PageSet,		NULL, 0},
#else
	{CT_FIXED_MENU, 0,PS_WIN_CENT,0, "4.终端管理",	NULL,	SpecialOperate,		NULL, 0},
	{CT_FIXED_MENU, 0,PS_WIN_CENT,0, "5.抄表管理",	NULL,	LcdChaoBiaoInfo,	NULL, 0},
	{CT_FIXED_MENU, 0,PS_WIN_CENT,0, "6.现场调试",	NULL,	Manager,		NULL, 0},
	{CT_FIXED_MENU, 0,PS_WIN_CENT,0, "7.页面设置",	NULL,	PageSet,		NULL, 0},
#endif
};

void Run_Maintain(HPARA hUser)
{	
	TWin *pWin = WinOpenOnDesk();
	TDCCfg *p;
	CHECKPTR0( pWin );

	p=&pWin->iCfg;

	SetLineInfoEx(FONT16, 2, p );
	SetWinStruct( p, g_wsRun, ArraySize(g_wsRun), 1 );
	WinOnActive(pWin);
}

#if(MUSER == MAR_HU_NAN)
static void OnPaint(HPARA hPara,int nPage);

typedef struct {
	BYTE byERCNo;
	char szInfo[30];	
}TAlmInfo;

const TAlmInfo AlmInfo[]=
{
	{1,"数据初始化和版本变更"},
	{2,"参数丢失"},
	{3,"参数变更"},
	{4,"状态量变位"},
	{5,"遥控跳闸"},
	{6,"功控跳闸"},
	{7,"电控跳闸"},
	{8,"电能表参数变更"},
	{9,"电流回路异常"},
	{10,"电压回路异常"},
	{11,"相序异常"},
	{12,"电能表时间超差"},
	{13,"电表故障"},
	{14,"终端停电"},
	{15,"谐波越限"},
	{16,"直流模拟量越限"},
	{17,"电压/电流不平衡越限"},
	{18,"电容器投切自锁"},
	{19,"购电参数设置"},
	{20,"消息认证错误"},
	{21,"终端故障"},
	{22,"有功总电能量差动越限"},
	{23,""},
	{24,"电压越限"},
	{25,"电流越限"},
	{26,"视在功率越限"},
	{27,"电能表示度下降"},
	{28,"电能量超差"},
	{29,"电能表飞走"},
	{30,"电能表停走"},
	{31,"485抄表失败"},
	{32,"通信流量越限"},
	{33,"电能表运行状态字变位"},
	{34,"CT异常事件"},
};
static char szTxt[4][31];
const WIN_STRUCT g_wsVATxt[] = 
{
	{CT_TXT,	0|PS_ROW_CENT, 1,0, NULL, NULL, NULL, szTxt[0], 31},
	{CT_TXT,	3|PS_ROW_CENT, 1,0, NULL, NULL, NULL, szTxt[1], 31},
	{CT_TXT,	5|PS_ROW_CENT, 1,0, NULL, NULL, NULL, szTxt[2], 31},
	{CT_TXT,	11|PS_ROW_CENT, 1,0, NULL, NULL, NULL, szTxt[3], 31},
	{CT_STATIC, 9|PS_ROW_CENT, 1,0, "发生时间:", NULL, NULL, NULL, 0},
	{CT_ROW,	8|PS_ROW_CENT,  0,1, NULL, NULL, NULL, NULL, 9},
	{CT_ROW,	2|PS_ROW_TOP,  0,1, NULL, NULL, NULL, NULL, 20},
};
static BYTE byEventType=0;

void ViewAlm(HPARA hUser)
{
TWin *pWin;
TDCCfg *p;
	
	byEventType = (BYTE)hUser;
	pWin=WinOpenOnDesk();
	if(NULL==pWin)
		return;

	p=&pWin->iCfg;
	p->fOnPaint		= OnPaint;

	SetWinStruct( p, g_wsVATxt, ArraySize(g_wsVATxt), 10|MASK_PAGE_SHOW );
	WinOnActive(pWin);
}

void OnPaint(HPARA hPara,int nPage)
{
int	 nInd=0;
BYTE byERC;
TTime Time;
	
	if(byEventType)
		DF_sprintf(g_wsVATxt[nInd++].szBuf,"最近第%d条重要事件",1+nPage);
	else
		DF_sprintf(g_wsVATxt[nInd++].szBuf,"最近第%d条一般事件",1+nPage);
	ReadLastEventInfo(byEventType,(BYTE)(1+nPage),&byERC,&Time);
	DF_sprintf(g_wsVATxt[nInd++].szBuf,"ERC%d",(byERC&0x7F));
	if(((byERC&0x7F) == 0) || ((byERC&0x7F) > 35))
	{
		strcpy( g_wsVATxt[nInd++].szBuf, "无效告警" );
	}
	else
	{
		if(((byERC&0x7F) == 14) && (byERC&0x80))
			strcpy( g_wsVATxt[nInd++].szBuf, "终端上电" );
		else 
			strcpy( g_wsVATxt[nInd++].szBuf, AlmInfo[(byERC&0x7F)-1].szInfo );
	}

	DF_sprintf( g_wsVATxt[nInd++].szBuf, " %02d-%02d-%02d %02d:%02d",
			Time.wYear%100,Time.Mon,Time.Day,Time.Hour,Time.Min );
}
#endif
#endif