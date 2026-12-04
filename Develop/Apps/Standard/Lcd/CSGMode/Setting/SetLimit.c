///////////////////////////////////////////////////////////////
//	文 件 名 : SetLimit.c 
//	文件功能 : 设置限值参数
//	作    者 : 孙宏伟
//	创建时间 : 2015年4月22日
//	项目名称 ：版本管理
//	操作系统 : 
//	备    注 : 
//	历史记录 : 
///////////////////////////////////////////////////////////////
#include "Flats.h"
#if(MD_CSG2015)
static void OnBtnOk(HPARA hObj);
static void OnCreate(HPARA hPara);
extern BOOL sys_CSGGetThreshold(WORD wFlag,DWORD *pThreshold);
extern BOOL sys_CSGCfgThreshold(WORD wFlag,DWORD *pThreshold);
extern BOOL sys_SysParaWriteEx(DWORD wFlag,DWORD *pPara);
extern BOOL sys_SysParaReadEx(DWORD wFlag,DWORD *pPara);
extern BOOL mp_CSGGetMPAlmPara(WORD wMPNo,WORD wNo,BYTE *pBuf);
extern BOOL mp_CSGCfgMPAlmPara(WORD wMPNo,WORD wNo,BYTE *pPara);
#if(MD_LPK101)
extern BYTE GetFIndStatus(void);
extern void SetFIndStatus(BYTE byStatus);
#endif
//////////////////集中器配置//////////////////////////
#if(LCD_SHOW_MODE == LSM_CSG_CON)
static char FlowLmt[7],MPClock[3],MPRun[3],MPStop[6];
static void DrawCon(HPARA hPara);
static void SaveCon(HPARA hObj);
static BYTE byPage = 1;
static void OnLogType(HPARA hObj);
static TListCtrl LogList = {0,2};
extern BOOL bSaveErrFrameEn;
//////////////////负控终端配置//////////////////////////
#elif(LCD_SHOW_MODE == LSM_CSG_LCT)
static char CurImbThresh[6],CurRecvThresh[6],QuaVolHLmt[6],QuaVolLLmt[6],OverLoadRdo[6],OverLoadRec[6];
static char ZeroCurLam[6],ZeroRecThresh[6],CurFlwRdo[6],CurFlwRec[6],VolImbThresh[6],VolRecvThresh[6];
static char VolDistThre[6],VolDistRec[6],CurDistThre[6],CueDistRec[6],VolDecHLmt[6],VolDecLLmt[6];
static char FreqDecHLmt[6],FreqDecLLmt[6],VolLFlicLmt[6],VolSFlicLmt[6],PerQThre[6],PerQRec[6];
static char PowerFacNo[4],PowerFac[9][6];
#if(MD_LPK101 == YES)
static char RFADDR[10],FIndWalue[6],FTSeg[6],wFCmpMPNo[6];
static	TListCtrl FTCtrlList = {0,4}, FTMouldeStatus = {0,9};
static void OnFTimeLType(HPARA hObj);
static void OnFModuleSType(HPARA hObj);
#endif
static void DrawLCT(HPARA hPara);
static void SaveLCT(HPARA hObj);
static void GetLimitPara(WORD wMPNo,WORD *wPara);
static void SaveLimitPara(WORD wMPNo,WORD *wPara);
static BYTE byPage = 7;
extern WORD g_LCDMPNo;
static WORD wMPNo;
#endif
///////////////////////////////////////////////////////

const WIN_STRUCT g_wsLmt[] = 
{
#if(LCD_SHOW_MODE ==LSM_CSG_CON)
	{CT_STATIC, 0|PS_ROW_CENT,0,0, "月流量限值:", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_DIT,0,11,6, NULLP,	NULLP, NULLP, FlowLmt, 6},
	{CT_STATIC, 0|PS_ROW_CENT,18,0, "kB", NULLP, NULLP, NULLP, 0},

	{CT_STATIC, 2|PS_ROW_CENT,0,0, "电表时钟超差:", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_DIT,2,13,4, NULLP,	NULLP, NULLP, MPClock, 2},
	{CT_STATIC, 2|PS_ROW_CENT,18,0, "分", NULLP, NULLP, NULLP, 0},
	
	{CT_STATIC, 4|PS_ROW_CENT,0,0, "电表飞走阈值:", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_DIT,4,13,4, NULLP,	NULLP, NULLP, MPRun, 2},
	{CT_STATIC, 4|PS_ROW_CENT,18,0, "倍", NULLP, NULLP, NULLP, 0},

	{CT_STATIC, 6|PS_ROW_CENT,0,0, "停走阈值:", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_DIT|CT_E_FLT,6,9,8, NULLP,	NULLP, NULLP, MPStop, 5},
	{CT_STATIC, 6|PS_ROW_CENT,17,0, "kWh", NULLP, NULLP, NULLP, 0},

	{CT_STATIC, 8,0,0, "日志记录:", NULLP, NULLP, NULLP, 0},
	{CT_LISTCTRL,8,9,8, NULLP,	&LogList, OnLogType, NULLP, 0},

#elif(LCD_SHOW_MODE == LSM_CSG_LCT)
	//page 1
	{CT_STATIC, 0|PS_ROW_CENT,0,0, "电流不平衡阈值", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_FLT,0,14,6, NULLP,	NULLP, NULLP, CurImbThresh,5},

	{CT_STATIC, 2|PS_ROW_CENT,0,0, "恢复阈值", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_FLT,2,14,6, NULLP,	NULLP, NULLP, CurRecvThresh,5},

	{CT_STATIC, 4|PS_ROW_CENT,0,0, "合格电压上限", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_FLT,4,14,6, NULLP,	NULLP, NULLP, QuaVolHLmt,5},

	{CT_STATIC, 6|PS_ROW_CENT,0,0, "合格电压下限", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_FLT,6,14,6, NULLP,	NULLP, NULLP, QuaVolLLmt,5},

	{CT_STATIC, 8|PS_ROW_CENT,0,0, "负荷过载比例", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_FLT,8,14,6, NULLP,	NULLP, NULLP, OverLoadRdo,5},

	{CT_STATIC, 10|PS_ROW_CENT,0,0, "负荷过载恢复", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_FLT,10,14,6, NULLP,	NULLP, NULLP, OverLoadRec,5},

	{CT_PAGE,0,0,0,NULLP,NULLP,NULLP,NULLP,0},
	//page2  
	{CT_STATIC, 0|PS_ROW_CENT,0,0, "零项电流报警", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_FLT,0,14,6, NULLP,	NULLP, NULLP, ZeroCurLam,5},
	
	{CT_STATIC, 2|PS_ROW_CENT,0,0, "恢复阈值", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_FLT,2,14,6, NULLP,	NULLP, NULLP, ZeroRecThresh,5},
	
	{CT_STATIC, 4|PS_ROW_CENT,0,0, "电流过流比例", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_FLT,4,14,6, NULLP,	NULLP, NULLP, CurFlwRdo,5},
	
	{CT_STATIC, 6|PS_ROW_CENT,0,0, "电流过负荷恢复", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_FLT,6,14,6, NULLP,	NULLP, NULLP, CurFlwRec,5},
	
	{CT_STATIC, 8|PS_ROW_CENT,0,0, "电压不平衡阀值", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_FLT,8,14,6, NULLP,	NULLP, NULLP, VolImbThresh,5},
	
	{CT_STATIC, 10|PS_ROW_CENT,0,0, "电压不平衡恢复", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_FLT,10,14,6, NULLP,	NULLP, NULLP, VolRecvThresh,5},	

	{CT_PAGE,0,0,0,NULLP,NULLP,NULLP,NULLP,0},
	
	//page3
	{CT_STATIC, 0|PS_ROW_CENT,0,0, "电压畸变阀值", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_FLT,0,14,6, NULLP,	NULLP, NULLP, VolDistThre,5},
	
	{CT_STATIC, 2|PS_ROW_CENT,0,0, "电压畸变恢复", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_FLT,2,14,6, NULLP,	NULLP, NULLP, VolDistRec,5},
	
	{CT_STATIC, 4|PS_ROW_CENT,0,0, "电流畸变阀值", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_FLT,4,14,6, NULLP,	NULLP, NULLP, CurDistThre,5},
	
	{CT_STATIC, 6|PS_ROW_CENT,0,0, "电流畸变恢复", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_FLT,6,14,6, NULLP,	NULLP, NULLP, CueDistRec,5},
	
	{CT_STATIC, 8|PS_ROW_CENT,0,0, "电压偏差上限", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_FLT,8,14,6, NULLP,	NULLP, NULLP, VolDecHLmt,5},
	
	{CT_STATIC, 10|PS_ROW_CENT,0,0, "电压偏差下限", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_FLT,10,14,6, NULLP,	NULLP, NULLP, VolDecLLmt,5},

	{CT_PAGE,0,0,0,NULLP,NULLP,NULLP,NULLP,0},
	
	//page4 
	{CT_STATIC, 0|PS_ROW_CENT,0,0, "频率偏差上限", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_FLT,0,14,6, NULLP,	NULLP, NULLP, FreqDecHLmt,5},
	
	{CT_STATIC, 2|PS_ROW_CENT,0,0, "频率偏差下限", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_FLT,2,14,6, NULLP,	NULLP, NULLP, FreqDecLLmt,5},
	
	{CT_STATIC, 4|PS_ROW_CENT,0,0, "电压长闪限值", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_FLT,4,14,6, NULLP,	NULLP, NULLP, VolLFlicLmt,5},
	
	{CT_STATIC, 6|PS_ROW_CENT,0,0, "电压短闪限值", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_FLT,6,14,6, NULLP,	NULLP, NULLP, VolSFlicLmt,5},

	{CT_STATIC, 8|PS_ROW_CENT,0,0, "无功补偿阀值", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_FLT,8,14,6, NULLP,	NULLP, NULLP, PerQThre,5},
	
	{CT_STATIC,10|PS_ROW_CENT,0,0, "无功补偿恢复", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_FLT,10,14,6, NULLP,	NULLP, NULLP, PerQRec,5},

	{CT_PAGE,0,0,0,NULLP,NULLP,NULLP,NULLP,0},

	{CT_STATIC, 0,0,0, "功因区段:", NULLP, NULLP, NULLP, 0},
	
	{CT_STATIC, 0,10,0, "PF1", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_FLT,0,14,6, NULLP,NULLP, NULLP, PowerFac[0],5},

	{CT_STATIC, 2,0,0, "PF2", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_FLT,2,4,6, NULLP,	NULLP, NULLP, PowerFac[1],5},
	
	{CT_STATIC, 2,10,0, "PF3", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_FLT,2,14,6, NULLP,NULLP, NULLP, PowerFac[2],5},
	
	{CT_STATIC, 4,0,0, "PF4", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_FLT,4,4,6, NULLP,	NULLP, NULLP, PowerFac[3],5},
	
	{CT_STATIC, 4,10,0, "PF5", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_FLT,4,14,6, NULLP,NULLP, NULLP, PowerFac[4],5},

	{CT_STATIC, 6,0,0, "PF6", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_FLT,6,4,6, NULLP,	NULLP, NULLP, PowerFac[5],5},
	
	{CT_STATIC, 6,10,0, "PF7", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_FLT,6,14,6, NULLP,NULLP, NULLP, PowerFac[6],5},

	{CT_STATIC, 8,0,0, "PF8", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_FLT,8,4,6, NULLP,	NULLP, NULLP, PowerFac[7],5},

	{CT_STATIC, 8,10,0, "PF9", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_FLT,8,14,6, NULLP,NULLP, NULLP, PowerFac[8],5},
#if(MD_LPK101 == YES)
	{CT_PAGE,0,0,0,NULLP,NULLP,NULLP,NULLP,0},
//page 6
	{CT_STATIC, 0,0,0, "故障指示器参数:", NULLP, NULLP, NULLP, 0},
	{CT_STATIC, 2,0,0, "RF地址:", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_FLT,2,7,10, NULLP,	NULLP, NULLP, RFADDR,9},
	{CT_STATIC, 4,0,0, "比对阀值（%）:", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_FLT,4,14,5, NULLP,	NULLP, NULLP, FIndWalue,4},
	{CT_STATIC, 6,0,0, "比对时间点:", NULLP, NULLP, NULLP, 0},
	{CT_LISTCTRL,6,14,5, NULLP,	&FTCtrlList, OnFTimeLType, NULLP, 0},
	{CT_STATIC, 8,0,0, "比对时间段个数:", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_FLT,8,16,3, NULLP,	NULLP, NULLP, FTSeg,2},
	{CT_STATIC, 10,0,0, "比对测量点:", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_FLT,10,14,5, NULLP,	NULLP, NULLP, wFCmpMPNo,4},
	{CT_PAGE,0,0,0,NULLP,NULLP,NULLP,NULLP,0},
//page 7
	{CT_STATIC, 0,0,0, "当前指示器模块状态:", NULLP, NULLP, NULLP, 0},
	{CT_LISTCTRL,2,1,16, NULLP,	&FTMouldeStatus, OnFModuleSType, NULLP, 0},
#endif
	
#endif

	{CT_BTN_OK,	10,PS_WIN_CENT|PS_FORWAD|4,6, "设置", NULLP, OnBtnOk, NULLP, 0},
	{CT_BTN_CANCEL,	10,PS_WIN_CENT|4,6, "取消",NULLP, NULLP, NULLP, 0},
};
#if(MD_LPK101 == YES)
void OnFTimeLType(HPARA hObj)
{
	TListInfo *p=(TListInfo *)hObj;
	switch(p->nSelectID)
	{
	case 0:	p->pszMsg = "15分钟";		break;
	case 1:	p->pszMsg = "30分钟";		break;
	case 2:	p->pszMsg = "45分钟";		break;
	case 3:	p->pszMsg = "60分钟";		break;
	default:	break;
	}
}
void OnFModuleSType(HPARA hObj)
{
	TListInfo *p=(TListInfo *)hObj;
	switch(p->nSelectID)
	{
	case 0:	p->pszMsg = "站地址招回";		break;
	case 1:	p->pszMsg = "站地址设置";		break;
	case 2:	p->pszMsg = "模块地址召回";		break;
	case 3:	p->pszMsg = "模块地址设置";		break;
	case 4:	p->pszMsg = "参数召回";		break;
	case 5:	p->pszMsg = "参数设置";		break;
	case 6:	p->pszMsg = "链路查询";		break;
	case 7:	p->pszMsg = "链路复位";		break;
	case 8:	p->pszMsg = "总召";		break;
	default:	break;
	}
}
#endif
void SetLimitPara(HPARA hUser)
{
TWin *pWin;
TDCCfg *p;
#if(LCD_SHOW_MODE == LSM_CSG_LCT)
	wMPNo = GetJCMPNo();
#endif
	pWin=WinOpenOnDesk();
	if(NULLP==pWin)
		return ;
	p=&pWin->iCfg;
	p->fOnCreate = OnCreate;
	SetLineInfoEx(FONT16, 4, p );
	SetWinStruct( p, g_wsLmt, ArraySize(g_wsLmt), byPage );
	WinOnActive(pWin);
}

void OnCreate(HPARA hPara)
{
#if(LCD_SHOW_MODE==LSM_CSG_CON)
	DrawCon(hPara);
#elif(LCD_SHOW_MODE == LSM_CSG_LCT)
	DrawLCT(hPara);
#endif	
}

void OnBtnOk(HPARA hObj)
{
#if(  LCD_SHOW_MODE == LSM_CSG_CON)
	SaveCon(hObj);
#elif(LCD_SHOW_MODE == LSM_CSG_LCT)
	SaveLCT(hObj);
#endif
}

//////////////////集中器用//////////////////////////
#if(LCD_SHOW_MODE == LSM_CSG_CON)
void DrawCon(HPARA hPara)
{//	BIT8-电表时钟异常阀值 BIT9-电能表飞走阀值(缺省为10倍),BIT10-电表停走阀值(0.1KWh),
WORD wFlag = 0;
DWORD dwFlow = 0,dwPara[10]={0};
	
	wFlag = BIT0;
	sys_SysParaReadEx(wFlag,&dwFlow);
	
	DF_sprintf(FlowLmt,"%06d",dwFlow);
	wFlag = 0;
	wFlag = BIT8|BIT9|BIT10;
	sys_CSGGetThreshold(wFlag,dwPara);
	if ((dwPara[0]>99)||(dwPara[0]<0))
	{
		DF_sprintf(MPClock,"10");
	}
	else
	{
		DF_sprintf(MPClock,"%d",dwPara[0]);
	}
	if ((dwPara[1]>99)||(dwPara[1]<0))
	{
		DF_sprintf(MPRun,"10");
	}
	else
	{
		DF_sprintf(MPRun,"%d",dwPara[1]);
	}
	if (((dwPara[2]/100)>99)||(dwPara[2]<0))
	{
		DF_sprintf(MPStop,"00.10");
	}
	else
	{
		DF_sprintf(MPStop,"%02d.%02d",(dwPara[2]/100),(dwPara[2]%100));	
	}
	LogList.nSelectID = bSaveErrFrameEn==TRUE?1:0;
}

void SaveCon(HPARA hObj)
{
WORD wFlag = 0;
DWORD dwTmp = 0,dwPara[10]={0};
	
	wFlag = BIT0;
	dwTmp = a2i(FlowLmt,strlen(FlowLmt));
	sys_SysParaWriteEx(wFlag,&dwTmp);
	
	dwTmp = 0;
	dwTmp = a2i(MPClock,strlen(MPClock));
	dwPara[0] = dwTmp;
	
	dwTmp = a2i(MPRun,strlen(MPRun));
	dwPara[1] = dwTmp;
	
	dwTmp = a2i(&MPStop[0],2) * 100 + a2i(&MPStop[3],2);
	dwPara[2] = dwTmp;
	wFlag = BIT8|BIT9|BIT10;
	sys_CSGCfgThreshold(wFlag,dwPara);

	bSaveErrFrameEn = LogList.nSelectID==1?TRUE:FALSE;
}

void OnLogType(HPARA hObj)
{
TListInfo *p=(TListInfo *)hObj;
	switch(p->nSelectID)
	{
	case 0:	p->pszMsg = "关闭";		break;
	case 1:	p->pszMsg = "打开";		break;
	default:	break;
	}
}

//////////////////负控终端用//////////////////////////
#elif(LCD_SHOW_MODE == LSM_CSG_LCT)
void DrawLCT(HPARA hPara)
{
int nSelectId = 0;
BYTE byI = 0,byPara = 0;
WORD wFlag = 0;
WORD dwFlow = 0,wPara[35]={0};
DWORD dwRFAddr = 0;	
		
///////////////page 1////////////////////////////
	if(wMPNo !=0xFFFF)
	GetLimitPara(wMPNo,wPara);//g_LCDMPNo
	DF_sprintf(CurImbThresh,	"%02d.%02d",(wPara[0]/100),(wPara[0]%100));
	DF_sprintf(CurRecvThresh,	"%02d.%02d",(wPara[1]/100),(wPara[1]%100));
	DF_sprintf(QuaVolHLmt,		"%02d.%02d",(wPara[2]/100),(wPara[2]%100));
	DF_sprintf(QuaVolLLmt,		"%02d.%02d",(wPara[3]/100),(wPara[3]%100));
	DF_sprintf(OverLoadRdo,		"%02d.%02d",(wPara[4]/100),(wPara[4]%100));
	DF_sprintf(OverLoadRec,		"%02d.%02d",(wPara[5]/100),(wPara[5]%100));

///////////////page 2////////////////////////////
	DF_sprintf(ZeroCurLam,		"%02d.%02d",(wPara[6]/100),(wPara[6]%100));	
	DF_sprintf(ZeroRecThresh,	"%02d.%02d",(wPara[7]/100),(wPara[7]%100));	
	DF_sprintf(CurFlwRdo,		"%02d.%02d",(wPara[8]/100),(wPara[8]%100));	
	DF_sprintf(CurFlwRec,		"%02d.%02d",(wPara[9]/100),(wPara[9]%100));	
	DF_sprintf(VolImbThresh,	"%02d.%02d",(wPara[10]/100),(wPara[10]%100));	
	DF_sprintf(VolRecvThresh,	"%02d.%02d",(wPara[11]/100),(wPara[11]%100));	


///////////////page 3////////////////////////////
	DF_sprintf(VolDistThre,		"%02d.%02d",(wPara[12]/100),(wPara[12]%100));	
	DF_sprintf(VolDistRec,		"%02d.%02d",(wPara[13]/100),(wPara[13]%100));	
	DF_sprintf(CurDistThre,		"%02d.%02d",(wPara[14]/100),(wPara[14]%100));	
	DF_sprintf(CueDistRec,		"%02d.%02d",(wPara[15]/100),(wPara[15]%100));	
	DF_sprintf(VolDecHLmt,		"%02d.%02d",(wPara[16]/100),(wPara[16]%100));	
	DF_sprintf(VolDecLLmt,		"%02d.%02d",(wPara[17]/100),(wPara[17]%100));	

///////////////page 4////////////////////////////
	DF_sprintf(FreqDecHLmt,		"%02d.%02d",(wPara[18]/100),(wPara[18]%100));	
	DF_sprintf(FreqDecLLmt,		"%02d.%02d",(wPara[19]/100),(wPara[19]%100));	
	DF_sprintf(VolLFlicLmt,		"%02d.%02d",(wPara[20]/100),(wPara[20]%100));	
	DF_sprintf(VolSFlicLmt,		"%02d.%02d",(wPara[21]/100),(wPara[21]%100));
	DF_sprintf(PerQThre,		"%d.%03d",(wPara[22]/1000),(wPara[22]%1000));	
	DF_sprintf(PerQRec,			"%d.%03d",(wPara[23]/1000),(wPara[23]%1000));

///////////////page 5////////////////////////////
	for(byI=0;byI<9;byI++)
	{
		DF_sprintf(PowerFac[byI],"%d.%03d",(wPara[24+byI]/1000),(wPara[24+byI]%1000));
	}
#if(MD_LPK101)
///////////////page 6////////////////////////////
	sys_CSGGetLPKPara(BIT1,(BYTE*)&wPara[33]);
	DF_sprintf(FIndWalue,		"%02d.%01d",(wPara[33]/10),(wPara[33]%10));
	sys_CSGGetLPKPara(BIT0,(BYTE*)&dwRFAddr);
	DF_sprintf(RFADDR,"%09d",dwRFAddr);
	sys_CSGGetLPKPara(BIT2,(BYTE*)&nSelectId);
	FTCtrlList.nSelectID = nSelectId;
	sys_CSGGetLPKPara(BIT3,(BYTE*)&byPara);
	DF_sprintf(FTSeg,"%02d",byPara);
	sys_CSGGetLPKPara(BIT4,(BYTE*)&wPara[34]);
	DF_sprintf(wFCmpMPNo,"%04d",wPara[34]);
	FTMouldeStatus.nSelectID = GetFIndStatus();

#endif
}

void GetLimitPara(WORD wMPNo,WORD *wPara)
{
BYTE byFlage[33]={0,1,2,3,5,6,7,8,4,9,10,11,16,18,17,19,30,31,32,33,34,35,36,37,20,21,22,23,24,25,26,27,28};
BYTE byBuf[2];
BYTE byI,byK=0;
	
	for(byI=0;byI<sizeof(byFlage);byI++,byK++)	
	{
		mp_CSGGetMPAlmPara(wMPNo,byFlage[byI],byBuf);
		wPara[byK] = WBcd2Bin(MW(byBuf[1],byBuf[0]));		
	}
}

void SaveLCT(HPARA hObj)
{
WORD wTmp[35] = {0};//,dwPara[10]={0};
DWORD dwRFAddr;
BYTE byPara;
BYTE byI=0;
int nSelectId;
///////////////page 1////////////////////////////
	wTmp[0] = a2i(&CurImbThresh[0],2) * 100 + a2i(&CurImbThresh[3],2);//电流不平衡阈值
	wTmp[1] = a2i(&CurRecvThresh[0],2) * 100 + a2i(&CurRecvThresh[3],2);//恢复阈值
	wTmp[2] = a2i(&QuaVolHLmt[0],2) * 100 + a2i(&QuaVolHLmt[3],2);//合格电压上限
	wTmp[3] = a2i(&QuaVolLLmt[0],2) * 100 + a2i(&QuaVolLLmt[3],2);//合格电压下限
	wTmp[4] = a2i(&OverLoadRdo[0],2) * 100 + a2i(&OverLoadRdo[3],2);//负荷过载比例
	wTmp[5] = a2i(&OverLoadRec[0],2) * 100 + a2i(&OverLoadRec[3],2);//负荷过载恢复

///////////////page 2////////////////////////////
	wTmp[6] = a2i(&ZeroCurLam[0],2) * 100 + a2i(&ZeroCurLam[3],2);//零项电流报警
	wTmp[7] = a2i(&ZeroRecThresh[0],2) * 100 + a2i(&ZeroRecThresh[3],2);//恢复阈值
	wTmp[8] = a2i(&CurFlwRdo[0],2) * 100 + a2i(&CurFlwRdo[3],2);//电流过流比例
	wTmp[9] = a2i(&CurFlwRec[0],2) * 100 + a2i(&CurFlwRec[3],2);//电流过负荷恢复
	wTmp[10] = a2i(&VolImbThresh[0],2) * 100 + a2i(&VolImbThresh[3],2);//电压不平衡阀值
	wTmp[11] = a2i(&VolRecvThresh[0],2) * 100 + a2i(&VolRecvThresh[3],2);//电压不平衡恢复

///////////////page 3////////////////////////////
	wTmp[12] = a2i(&VolDistThre[0],2) * 100 + a2i(&VolDistThre[3],2);//电压畸变阀值16
	wTmp[13] = a2i(&VolDistRec[0],2) * 100 + a2i(&VolDistRec[3],2);//电压畸变恢复18
	wTmp[14] = a2i(&CurDistThre[0],2) * 100 + a2i(&CurDistThre[3],2);//电流畸变阀值17
	wTmp[15] = a2i(&CueDistRec[0],2) * 100 + a2i(&CueDistRec[3],2);//电流畸变恢复19
	wTmp[16] = a2i(&VolDecHLmt[0],2) * 100 + a2i(&VolDecHLmt[3],2);//电压偏差上限30
	wTmp[17] = a2i(&VolDecLLmt[0],2) * 100 + a2i(&VolDecLLmt[3],2);//电压偏差下限31

///////////////page 4////////////////////////////
	wTmp[18] = a2i(&FreqDecHLmt[0],2) * 100 + a2i(&FreqDecHLmt[3],2);//频率偏差上限32
	wTmp[19] = a2i(&FreqDecLLmt[0],2) * 100 + a2i(&FreqDecLLmt[3],2);//频率偏差下限33
	wTmp[20] = a2i(&VolLFlicLmt[0],2) * 100 + a2i(&VolLFlicLmt[3],2);//电压长闪限值34
	wTmp[21] = a2i(&VolSFlicLmt[0],2) * 100 + a2i(&VolSFlicLmt[3],2);//电压短闪限值35
	wTmp[22] = a2i(&PerQThre[0],2) * 1000 + a2i(&PerQThre[2],3);//无功补偿发生阀值36
	wTmp[23] = a2i(&PerQRec[0],2) * 1000 + a2i(&PerQRec[2],3);//无功补偿恢复阀值37

///////////////page 5////////////////////////////
	for(byI=0;byI<9;byI++)
	{
		wTmp[24+byI] = a2i(&PowerFac[byI][0],2) * 1000 + a2i(&PowerFac[byI][2],3);//功率因数区段定值1~9	
	}
	if(wMPNo !=0xFFFF)
	SaveLimitPara(wMPNo,wTmp);//g_LCDMPNo
///////////////page 6////////////////////////////
#if(MD_LPK101)
	dwRFAddr = a2i(RFADDR,9);
	wTmp[34] = a2i(&wFCmpMPNo[0],4);
	wTmp[33] = a2i(&FIndWalue[0],2)*10+a2i(&FIndWalue[3],2);
	nSelectId = FTCtrlList.nSelectID;
	byPara = a2i(FTSeg,3);
	sys_CSGSetLPKPara(BIT0,(BYTE*)&dwRFAddr);
	sys_CSGSetLPKPara(BIT1,(BYTE*)&wTmp[33]);
	sys_CSGSetLPKPara(BIT2,(BYTE*)&nSelectId);
	sys_CSGSetLPKPara(BIT3,(BYTE*)&byPara);
	sys_CSGSetLPKPara(BIT4,(BYTE*)&wTmp[34]);
	SetFIndStatus((BYTE)FTMouldeStatus.nSelectID);
#endif
}

void SaveLimitPara(WORD wMPNo,WORD *wPara)
{
BYTE byFlage[33]={0,1,2,3,5,6,7,8,4,9,10,11,16,18,17,19,30,31,32,33,34,35,36,37,20,21,22,23,24,25,26,27,28};
BYTE byI,byK=0;
BYTE byBuf[2] = {0};
	
	for(byI=0;byI< sizeof(byFlage);byI++,byK++)	
	{
		wPara[byK] = WBin2Bcd(wPara[byK]);
		byBuf[0] = LOBYTE(wPara[byK]);
		byBuf[1] = HIBYTE(wPara[byK]);
		mp_CSGCfgMPAlmPara(wMPNo,byFlage[byI],byBuf);		
	}
}
#endif
//////////////////结束//////////////////////////////////////
#endif//#if(LCD_SHOW_MODE==LSM_CSG)