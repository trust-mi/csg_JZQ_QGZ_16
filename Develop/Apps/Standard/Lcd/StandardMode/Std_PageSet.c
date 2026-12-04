///////////////////////////////////////////////////////////////
//	文 件 名 : Std_PageSet.c
//	文件功能 : 
//	作    者 : 
//	创建时间 : 2014年11月8日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 :
//	历史记录 : 
// 2014.11.8 shw 增加循显内容定制功能
///////////////////////////////////////////////////////////////
#include "Flats.h"
#if(LCD_SHOW_MODE==LSM_STD)
static char BRollScreenTm[6];
extern BYTE gbyPassOK;
static void OnCreate(HPARA hPara);
static void OnDestroy(HPARA hPara);
static void OnBtnOk(HPARA hPara);
static void OnBtnAsk(HPARA hPara);
extern void CheckPass( FV_H fvh );
static void OnLSPage(HPARA hObj);

static TListCtrl SelP={0,2};//正向有功
static TListCtrl SelPR={0,2};//正向无功
static TListCtrl SelR={0,2};//反向有功
static TListCtrl SelRP={0,2};//反向无功
static TListCtrl Sel1={0,2};//一象限
static TListCtrl Sel2={0,2};//二象限
static TListCtrl Sel3={0,2};//三象限
static TListCtrl Sel4={0,2};//四象限
static TListCtrl SelSZ={0,2};//视在功率
static TListCtrl SelU={0,2};//三相电压
static TListCtrl SelA={0,2};//三相电流
static TListCtrl SelYG={0,2};//有功功率
static TListCtrl SelWG={0,2};//无功功率
static TListCtrl SelGLYS={0,2};//功率因数
static TListCtrl SelCOM={0,2};//通信参数
static TListCtrl SelMP={0,2};//抄表统计信息

const WIN_STRUCT g_wsRS[] = 
{

	{CT_STATIC, 1|PS_ROW_CENT,1,0, "正向有功电量", NULLP, NULLP, NULLP, 0},
	{CT_LISTCTRL,1|PS_ROW_CENT,14,5, NULLP,	&SelP, OnLSPage, NULLP, 0},
	{CT_STATIC, 3|PS_ROW_CENT,1,0, "正向无功电量", NULLP, NULLP, NULLP, 0},
	{CT_LISTCTRL,3|PS_ROW_CENT,14,5, NULLP,	&SelPR, OnLSPage, NULLP, 0},
	{CT_STATIC, 5|PS_ROW_CENT,1,0, "反向有功电量", NULLP, NULLP, NULLP, 0},
	{CT_LISTCTRL,5|PS_ROW_CENT,14,5, NULLP,	&SelR, OnLSPage, NULLP, 0},
	{CT_STATIC, 7|PS_ROW_CENT,1,0, "反向无功电量", NULLP, NULLP, NULLP, 0},
	{CT_LISTCTRL,7|PS_ROW_CENT,14,5, NULLP,	&SelRP, OnLSPage, NULLP, 0},
	{CT_STATIC, 9|PS_ROW_CENT,1,0, "一象限无功", NULLP, NULLP, NULLP, 0},
	{CT_LISTCTRL,9|PS_ROW_CENT,14,5, NULLP,	&Sel1, OnLSPage, NULLP, 0},
	{CT_STATIC, 11|PS_ROW_CENT,1,0, "二象限无功", NULLP, NULLP, NULLP, 0},
	{CT_LISTCTRL,11|PS_ROW_CENT,14,5, NULLP,&Sel2, OnLSPage, NULLP, 0},

	{CT_PAGE,	0,0,0,  NULLP,	NULLP, NULLP, NULLP, 0},//第一页翻页

	{CT_STATIC, 1|PS_ROW_CENT,1,0, "三象限无功", NULLP, NULLP, NULLP, 0},
	{CT_LISTCTRL,1|PS_ROW_CENT,14,5, NULLP,	&Sel3, OnLSPage, NULLP, 0},
	{CT_STATIC, 3|PS_ROW_CENT,1,0, "四象限无功", NULLP, NULLP, NULLP, 0},
	{CT_LISTCTRL,3|PS_ROW_CENT,14,5, NULLP,	&Sel4, OnLSPage, NULLP, 0},
	{CT_STATIC, 5|PS_ROW_CENT,1,0, "视在功率", NULLP, NULLP, NULLP, 0},
	{CT_LISTCTRL,5|PS_ROW_CENT,14,5, NULLP,	&SelSZ, OnLSPage, NULLP, 0},
	{CT_STATIC, 7|PS_ROW_CENT,1,0, "三相电压", NULLP, NULLP, NULLP, 0},
	{CT_LISTCTRL,7|PS_ROW_CENT,14,5, NULLP,	&SelU, OnLSPage, NULLP, 0},
	{CT_STATIC, 9|PS_ROW_CENT,1,0, "三相电流", NULLP, NULLP, NULLP, 0},
	{CT_LISTCTRL,9|PS_ROW_CENT,14,5, NULLP,	&SelA, OnLSPage, NULLP, 0},
	{CT_STATIC, 11|PS_ROW_CENT,1,0, "有功功率", NULLP, NULLP, NULLP, 0},
	{CT_LISTCTRL,11|PS_ROW_CENT,14,5, NULLP,	&SelYG, OnLSPage, NULLP, 0},

	{CT_PAGE,	0,0,0,  NULLP,	NULLP, NULLP, NULLP, 0},//第一页翻页
	
	{CT_STATIC, 1|PS_ROW_CENT,1,0, "无功功率", NULLP, NULLP, NULLP, 0},
	{CT_LISTCTRL,1|PS_ROW_CENT,14,5, NULLP,	&SelWG, OnLSPage, NULLP, 0},
	{CT_STATIC, 3|PS_ROW_CENT,1,0, "功率因数", NULLP, NULLP, NULLP, 0},
	{CT_LISTCTRL,3|PS_ROW_CENT,14,5, NULLP,	&SelGLYS, OnLSPage, NULLP, 0},
	{CT_STATIC, 5|PS_ROW_CENT,1,0, "通信参数", NULLP, NULLP, NULLP, 0},
	{CT_LISTCTRL,5|PS_ROW_CENT,14,5, NULLP,	&SelCOM, OnLSPage, NULLP, 0},
	{CT_STATIC, 7|PS_ROW_CENT,1,0, "抄表统计信息", NULLP, NULLP, NULLP, 0},
	{CT_LISTCTRL,7|PS_ROW_CENT,14,5, NULLP,	&SelMP, OnLSPage, NULLP, 0},

	{CT_STATIC, 9|PS_ROW_CENT,1,0, "巡显间隔(秒)", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_DIT|CT_E_FIX,	9,14,5, NULL,	NULL, NULL, BRollScreenTm, 2},

	{CT_BTN,	12,PS_WIN_CENT|PS_FORWAD|4,6, "确定", NULLP, OnBtnAsk, NULLP, 0},
	{CT_BTN_CANCEL,	12,PS_WIN_CENT|4,6, "取消",NULLP, NULL, NULLP, 0},
};

void PageSet(HPARA hUser)
{
TWin *pWin = WinOpenOnDesk();
TDCCfg *p;
TSysCfg *pSysCfg=&gSysCfg;


	if((gbyPassOK == 0)&&(pSysCfg->dwLcdPass!=0xFFFFFFFF))
	{
		CheckPass( PageSet );
		return;
	}
	CHECKPTR0(pWin);
   	SetCanAutoClose(FALSE);	
	p=&pWin->iCfg;
	p->fOnDestroy = OnDestroy;
	p->fOnCreate = OnCreate;
	SetWinStruct(p, g_wsRS, ArraySize(g_wsRS),3|MASK_PAGE_SHOW);
	WinOnActive(pWin);
}
void OnCreate(HPARA hPara)
{
TSysCfg *p = &gSysCfg;
TSysCfgEx *pSys = &gSysCfgEx;

	DF_sprintf(BRollScreenTm,"%d",p->byRollScreenTm);

	if (pSys->dwDisplayCtrl &BIT0)//正向有功
		SelP.nSelectID = 1;
	else SelP.nSelectID = 0;
	if (pSys->dwDisplayCtrl &BIT1)//正向无功
		SelPR.nSelectID = 1;
	else SelPR.nSelectID = 0;
	if (pSys->dwDisplayCtrl &BIT2)//反向有功
		SelR.nSelectID = 1;
	else SelR.nSelectID = 0;
	if (pSys->dwDisplayCtrl &BIT3)//反向无功
		SelRP.nSelectID = 1;
	else SelRP.nSelectID = 0;
	if (pSys->dwDisplayCtrl &BIT4)//一象限
		Sel1.nSelectID = 1;
	else Sel1.nSelectID = 0;
	if (pSys->dwDisplayCtrl &BIT5)//二象限
		Sel2.nSelectID = 1;
	else Sel2.nSelectID = 0;
	if (pSys->dwDisplayCtrl &BIT6)//三象限
		Sel3.nSelectID = 1;
	else Sel3.nSelectID = 0;
	if (pSys->dwDisplayCtrl &BIT7)//四象限
		Sel4.nSelectID = 1;
	else Sel4.nSelectID = 0;
	if (pSys->dwDisplayCtrl &BIT8)//视在功率
		SelSZ.nSelectID = 1;
	else SelSZ.nSelectID = 0;
	if (pSys->dwDisplayCtrl &BIT9)//三相电压
		SelU.nSelectID = 1;
	else SelU.nSelectID = 0;
	if (pSys->dwDisplayCtrl &BIT10)//三相电流
		SelA.nSelectID = 1;
	else SelA.nSelectID = 0;
	if (pSys->dwDisplayCtrl &BIT11)//有功功率
		SelYG.nSelectID = 1;
	else SelYG.nSelectID = 0;
	if (pSys->dwDisplayCtrl &BIT12)//无功功率
		SelWG.nSelectID = 1;
	else SelWG.nSelectID = 0;
	if (pSys->dwDisplayCtrl &BIT13)//功率因数
		SelGLYS.nSelectID = 1;
	else SelGLYS.nSelectID = 0;
	if (pSys->dwDisplayCtrl &BIT14)//通信参数
		SelCOM.nSelectID = 1;
	else SelCOM.nSelectID = 0;
	if (pSys->dwDisplayCtrl &BIT15)//抄表统计信息
		SelMP.nSelectID = 1;
	else SelMP.nSelectID = 0;
}
void OnDestroy(HPARA hPara)
{
	SetCanAutoClose(TRUE);
}

void OnLSPage(HPARA hObj)
{
	TListInfo *p=(TListInfo *)hObj;
	
	if(p->nSelectID)//系统初始化，更换时，若清空参数，则默认为显示
		p->pszMsg = "关闭";
	else
		p->pszMsg = "显示";
}

void OnBtnAsk(HPARA hPara)
{
	AckMsgBox("确认", "确认修改?",OnBtnOk,  NULL, NULL, NULL);
}

void OnBtnOk(HPARA hPara)
{
TSysCfg *p = &gSysCfg;
TSysCfgEx *pSys = &gSysCfgEx;
DWORD dwDisCtrl = 0;

	p->byRollScreenTm = a2i( BRollScreenTm, strlen(BRollScreenTm) );
	if((p->byRollScreenTm==0) || (p->byRollScreenTm>30))
		p->byRollScreenTm = 8;

	if(SelP.nSelectID)//正向有功
	{dwDisCtrl |= (BIT0);}
	if(SelPR.nSelectID)//正向无功
	{dwDisCtrl |= (BIT1);}
	if(SelR.nSelectID)//反向有功
	{dwDisCtrl |= (BIT2);}
	if(SelRP.nSelectID)//反向无功
	{dwDisCtrl |= (BIT3);}
	if(Sel1.nSelectID)//一象限
	{dwDisCtrl |= (BIT4);}
	if(Sel2.nSelectID)//二象限
	{dwDisCtrl |= (BIT5);}
	if(Sel3.nSelectID)//三象限
	{dwDisCtrl |= (BIT6);}
	if(Sel4.nSelectID)//四象限
	{dwDisCtrl |= (BIT7);}
	if(SelSZ.nSelectID)//视在功率
	{dwDisCtrl |= (BIT8);}
	if(SelU.nSelectID)//三相电压
	{dwDisCtrl |= (BIT9);}
	if(SelA.nSelectID)//三相电流
	{dwDisCtrl |= (BIT10);}
	if(SelYG.nSelectID)//有功功率
	{dwDisCtrl |= (BIT11);}
	if(SelWG.nSelectID)//无功功率
	{dwDisCtrl |= (BIT12);}
	if(SelGLYS.nSelectID)//功率因数
	{dwDisCtrl |= (BIT13);}
	if(SelCOM.nSelectID)//通信参数
	{dwDisCtrl |= (BIT14);}
	if(SelMP.nSelectID)//抄表统计信息
	{dwDisCtrl |= (BIT15);}
	pSys->dwDisplayCtrl = dwDisCtrl;

	MsgBox(NULL, "正在存储...");
	WinClose();//关闭提示窗口
	WinClose();
#if(MOS_LINUX)
	sync();
#endif
}

#endif
