///////////////////////////////////////////////////////////////
//	文 件 名 : MeterSelect.c 
//	文件功能 : 选择计量点
//	作    者 : 孙宏伟
//	创建时间 : 2015年02月05日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 :
//	历史记录 : 
///////////////////////////////////////////////////////////////
#include "Flats.h"
#if(MD_CSG2015)
#include "LCDcfg.h"
WORD g_LCDMPNo;		//当前选择的测量点号或总加组号
#if(LCD_SHOW_MODE == LSM_CSG_CON)
static char szMenuDesc[MENUS_SIZE][5];
static BOOL bShowMenu[MENUS_SIZE] = {0};
static long s_nMpNo[MENUS_SIZE] = {0};
static char szMenuStatus[MENUS_SIZE][31];
#elif(LCD_SHOW_MODE ==LSM_CSG_LCT)
#define LCT_MENU_SIZE	6
#define LCT_MP_NUM		MAX_MP_NUM//9
static char szMenuDesc[LCT_MENU_SIZE][31];
static BOOL bShowMenu[LCT_MENU_SIZE] = {0};
static long s_nMpNo[LCT_MENU_SIZE] = {0};
static char szMenuStatus[LCT_MENU_SIZE][31];
extern void ViewMpEngy(void);
#endif
static char szMeterInfo[20];
static BYTE bySelType=0;

void OnCycleKey(HPARA hPara,DWORD dwkey);
extern void MeterRealData(void);
extern void ModifyMeterPara(HPARA hPara);
extern void MeterDayData(void);
extern void MeterMonData(void);
extern void MeterHisData(void);
extern void MeterDirectData(void);
extern int GetCurSelInd( int CtrlsPerPage );
extern BOOL mt_ReadData(WORD wMPNo, WORD wDataType, WORD wStart, WORD wNum, DWORD* pdwData);
extern BOOL mp_CSGGetMPPara(WORD wMPNo,DWORD dwFlag,DWORD *pPara);
extern void MeterHisData(void);

static void OnPaint(HPARA hPara,int nPage);
static void OnCreate(HPARA hPara);
static void MenuFunSelect(HPARA);


#if(LCD_SHOW_MODE == LSM_CSG_CON)
const WIN_STRUCT g_wsSMM[MENUS_SIZE+2] = 
{
	{CT_MENU, 0, 0,4, szMenuDesc[0], &bShowMenu[0], MenuFunSelect, szMenuStatus[0], (long)&s_nMpNo[0]},//size传地址
	{CT_MENU, 0, 4,4, szMenuDesc[1], &bShowMenu[1], MenuFunSelect, szMenuStatus[1], (long)&s_nMpNo[1]},
	{CT_MENU, 0, 8,4, szMenuDesc[2], &bShowMenu[2], MenuFunSelect, szMenuStatus[2], (long)&s_nMpNo[2]},
	{CT_MENU, 0, 12,4, szMenuDesc[3], &bShowMenu[3], MenuFunSelect, szMenuStatus[3], (long)&s_nMpNo[3]},
	{CT_MENU, 0, 16,4, szMenuDesc[4], &bShowMenu[4], MenuFunSelect, szMenuStatus[4], (long)&s_nMpNo[4]},
	{CT_MENU, 2, 0,4, szMenuDesc[5], &bShowMenu[5], MenuFunSelect, szMenuStatus[5], (long)&s_nMpNo[5]},
	{CT_MENU, 2, 4,4, szMenuDesc[6], &bShowMenu[6], MenuFunSelect, szMenuStatus[6], (long)&s_nMpNo[6]},
	{CT_MENU, 2, 8,4, szMenuDesc[7], &bShowMenu[7], MenuFunSelect, szMenuStatus[7], (long)&s_nMpNo[7]},
	{CT_MENU, 2, 12,4, szMenuDesc[8], &bShowMenu[8], MenuFunSelect, szMenuStatus[8], (long)&s_nMpNo[8]},
	{CT_MENU, 2, 16,4, szMenuDesc[9], &bShowMenu[9], MenuFunSelect, szMenuStatus[9], (long)&s_nMpNo[9]},
	{CT_MENU, 4, 0,4, szMenuDesc[10], &bShowMenu[10], MenuFunSelect, szMenuStatus[10], (long)&s_nMpNo[10]},
	{CT_MENU, 4, 4,4, szMenuDesc[11], &bShowMenu[11], MenuFunSelect, szMenuStatus[11], (long)&s_nMpNo[11]},
	{CT_MENU, 4, 8,4, szMenuDesc[12], &bShowMenu[12], MenuFunSelect, szMenuStatus[12], (long)&s_nMpNo[12]},
	{CT_MENU, 4, 12,4, szMenuDesc[13], &bShowMenu[13], MenuFunSelect, szMenuStatus[13], (long)&s_nMpNo[13]},
	{CT_MENU, 4, 16,4, szMenuDesc[14], &bShowMenu[14], MenuFunSelect, szMenuStatus[14], (long)&s_nMpNo[14]},
	{CT_MENU, 6, 0,4, szMenuDesc[15], &bShowMenu[15], MenuFunSelect, szMenuStatus[15], (long)&s_nMpNo[15]},
	{CT_MENU, 6, 4,4, szMenuDesc[16], &bShowMenu[16], MenuFunSelect, szMenuStatus[16], (long)&s_nMpNo[16]},
	{CT_MENU, 6, 8,4, szMenuDesc[17], &bShowMenu[17], MenuFunSelect, szMenuStatus[17], (long)&s_nMpNo[17]},
	{CT_MENU, 6, 12,4, szMenuDesc[18], &bShowMenu[18], MenuFunSelect, szMenuStatus[18], (long)&s_nMpNo[18]},
	{CT_MENU, 6, 16,4, szMenuDesc[19], &bShowMenu[19], MenuFunSelect, szMenuStatus[19], (long)&s_nMpNo[19]},
	{CT_MENU, 8, 0,4, szMenuDesc[20], &bShowMenu[20], MenuFunSelect, szMenuStatus[20], (long)&s_nMpNo[20]},
	{CT_MENU, 8, 4,4, szMenuDesc[21], &bShowMenu[21], MenuFunSelect, szMenuStatus[21], (long)&s_nMpNo[21]},
	{CT_MENU, 8, 8,4, szMenuDesc[22], &bShowMenu[22], MenuFunSelect, szMenuStatus[22], (long)&s_nMpNo[22]},
	{CT_MENU, 8, 12,4, szMenuDesc[23], &bShowMenu[23], MenuFunSelect, szMenuStatus[23], (long)&s_nMpNo[23]},
	{CT_MENU, 8, 16,4, szMenuDesc[24], &bShowMenu[24], MenuFunSelect, szMenuStatus[24], (long)&s_nMpNo[24]},

	{CT_MENU, 10, 0,4, szMenuDesc[25], &bShowMenu[25], MenuFunSelect, szMenuStatus[25], (long)&s_nMpNo[25]},
	{CT_MENU, 10, 4,4, szMenuDesc[26], &bShowMenu[26], MenuFunSelect, szMenuStatus[26], (long)&s_nMpNo[26]},
	{CT_MENU, 10, 8,4, szMenuDesc[27], &bShowMenu[27], MenuFunSelect, szMenuStatus[27], (long)&s_nMpNo[27]},
	{CT_MENU, 10, 12,4, szMenuDesc[28], &bShowMenu[28], MenuFunSelect, szMenuStatus[28], (long)&s_nMpNo[28]},
	{CT_MENU, 10, 16,4, szMenuDesc[29], &bShowMenu[29], MenuFunSelect, szMenuStatus[29], (long)&s_nMpNo[29]},

	{CT_ROW, 12|PS_ROW_CENT,  4,1, NULLP, NULLP, NULLP, NULLP, 12},
	{CT_TXT, 13, 0,0, NULLP, NULLP, NULLP, szMeterInfo, 0},
};
#elif(LCD_SHOW_MODE == LSM_CSG_LCT)
const WIN_STRUCT g_wsSMM[LCT_MENU_SIZE+2] = 
{
	{CT_MENU, 0, PS_WIN_CENT,0, szMenuDesc[0], &bShowMenu[0], MenuFunSelect, NULLP, (long)&s_nMpNo[0]},//size传地址
	{CT_MENU, 2, PS_WIN_CENT,0, szMenuDesc[1], &bShowMenu[1], MenuFunSelect, NULLP, (long)&s_nMpNo[1]},
	{CT_MENU, 4, PS_WIN_CENT,0, szMenuDesc[2], &bShowMenu[2], MenuFunSelect, NULLP, (long)&s_nMpNo[2]},
	{CT_MENU, 6, PS_WIN_CENT,0, szMenuDesc[3], &bShowMenu[3], MenuFunSelect, NULLP, (long)&s_nMpNo[3]},
	{CT_MENU, 8, PS_WIN_CENT,0, szMenuDesc[4], &bShowMenu[4], MenuFunSelect, NULLP, (long)&s_nMpNo[4]},
	{CT_MENU, 10,PS_WIN_CENT,0, szMenuDesc[5], &bShowMenu[5], MenuFunSelect, NULLP, (long)&s_nMpNo[5]},
	{CT_ROW, 12|PS_ROW_CENT,  4,1, NULLP, NULLP, NULLP, NULLP, 12},
	{CT_TXT, 13, 0,0, NULLP, NULLP, NULLP, szMeterInfo, 0},
};
#endif
///////////////////////////////////////////////////////////////
//	函 数 名 : MeterSelectMp
//	函数功能 : 
//	处理过程 : 
//	备    注 : 
//	作    者 : 王加友
//	时    间 : 2009年10月20日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void MeterSelectMp(HPARA hPara)
{
TWin *pWin=WinOpenOnDesk();
TDCCfg *p;

	CHECKPTR0(pWin);
	bySelType = (BYTE)(DWORD)hPara;
	p=&pWin->iCfg;

 	p->fOnCreate = OnCreate;
 	p->fOnPaint = OnPaint;

	SetWinStruct(p, g_wsSMM, ArraySize(g_wsSMM), 1);
	g_LCDMPNo = 0;
	WinOnActive(pWin);
}

void OnCreate(HPARA hPara)
{
#if((LCD_SHOW_MODE == LSM_CSG_CON))
	SetMenuMax( MAX_MP_NUM-1,MENUS_SIZE);
#elif(LCD_SHOW_MODE == LSM_CSG_LCT)
	SetMenuMax( LCT_MP_NUM,LCT_MENU_SIZE);
	
#endif 
}


#if(LCD_SHOW_MODE == LSM_CSG_CON)
void OnPaint(HPARA hPara,int nPage)
{
WORD wNo=0;
int nInd = 0, nCnt = 0;
DWORD dwFlag = 0,dwPara[2]={0};
char *ruleArray[] = {"DLT645-97","DLT645-07","广东97","广东07","威胜","兰吉尔B","兰吉尔D","EDMI","ABB","埃托利","EMAIL","其他"};
char *ValidArray[] = {"无效","有效"};
  
	SetLineInfo( FONT16,0 );
	nCnt = 0;
	for(wNo=MP_STARTNO+1;wNo<MAX_MP_NUM;wNo++)  
	{
		if ( ++nCnt<=nPage*MENUS_SIZE )
		{//不属于本页
			continue;
		}
		ShowMenu( &g_wsSMM[nInd++], "%03d", wNo );
		if (nInd>=MENUS_SIZE)
		{
			break;
		}
	}
	nInd = GetCurSelInd(MENUS_SIZE);
	if (nInd<0||nInd>ArraySize(g_wsSMM))
	{
		return;
	}
	dwFlag = BIT0|BIT4;
	mp_CSGGetMPPara((WORD)s_nMpNo[nInd],dwFlag,dwPara);
	if (dwPara[0])
	{
		if (dwPara[0] > 1)
			dwPara[0] = 0;
		if (dwPara[1] > 11)
			dwPara[1] = 11;
		DF_sprintf(szMeterInfo, "%s 规约:%s",ValidArray[dwPara[0]],ruleArray[dwPara[1]]);
	}
	else
	{
		DF_sprintf(szMeterInfo, " 该计量点当前无效!");
	}	
}

void MenuFunSelect(HPARA hPara)
{
	g_LCDMPNo = *(WORD*)hPara;

	if (bySelType==MS_MP_MODIFY)
	{//维护电表信息
		ModifyMeterPara(hPara);
	}
	else 
	{
		if(!mp_IsValid(g_LCDMPNo))
			return;
		if (bySelType==MS_MP_REAL)
		{//查看实时数据
			MeterRealData();
		}
		else if (bySelType==MS_MP_DAY)
		{//实时数据-日数据
			MeterDayData();
		}
		else if (bySelType == MS_MP_MONTH)
		{//实时数据-月数据
			MeterMonData();
		}
		else if (bySelType == MS_MP_HIS)
		{//查看历史数据
			MeterHisData();
		}
		else if (bySelType == MS_MP_DIRECT)
		{
			MeterDirectData();
		}
	}

}
#elif(LCD_SHOW_MODE ==LSM_CSG_LCT)
void OnPaint(HPARA hPara,int nPage)
{
BYTE byMPNo;
char *ruleArray[] = {"DLT645-97","DLT645-07","广东97","广东07","威胜","兰吉尔B","兰吉尔D","EDMI","ABB","埃托利","EMAIL","其他"};
char *ValidArray[] = {"无效","有效"};
DWORD dwFlag = 0,dwPara[2]={0};
TMP *pMP;
int nInd=0;
int nCnt = 0;

	nCnt = 0;
	for(byMPNo=MP_STARTNO;byMPNo<LCT_MP_NUM;byMPNo++)  
	{
		pMP	= pGetMP(byMPNo);
		if ( ++nCnt<=nPage*LCT_MENU_SIZE )
		{//不属于本页
			continue;
		}
		if(pMP->byValid)
		{
			switch(pMP->byType)
			{
			case MP_METER :	ShowMenu( &g_wsSMM[nInd++], "测点%02d[485 表]",byMPNo );	break;
			case MP_PULSE : ShowMenu( &g_wsSMM[nInd++], "测点%02d[脉冲量]",byMPNo );	break;
			case MP_SAMPLE: ShowMenu( &g_wsSMM[nInd++], "测点%02d[交  采]",byMPNo );    break;
			case MP_ANALOG: ShowMenu( &g_wsSMM[nInd++], "测点%02d[模拟量]",byMPNo );    break;
			case MP_CALCUL: ShowMenu( &g_wsSMM[nInd++], "测点%02d[计算量]",byMPNo );    break;
			case MP_FPOINTER: ShowMenu( &g_wsSMM[nInd++], "测点%02d[指示器]",byMPNo );    break;
			default:		ShowMenu( &g_wsSMM[nInd++], "测点%02d[无  效]",byMPNo );	break;
			}
		}
		else
			ShowMenu( &g_wsSMM[nInd++], "测点%02d[无  效]",byMPNo );

		if (nInd>=LCT_MENU_SIZE)
		{
			break;
		}
	}
	nInd = GetCurSelInd(LCT_MENU_SIZE);
	if (nInd<0||nInd>ArraySize(g_wsSMM))
	{
		return;
	}
	dwFlag = BIT0|BIT4;
	mp_CSGGetMPPara((WORD)s_nMpNo[nInd],dwFlag,dwPara);
	if (dwPara[0])
	{
		DF_sprintf(szMeterInfo, "%s 规约:%s",ValidArray[dwPara[0]],ruleArray[dwPara[1]]);
	}
	else
	{
		DF_sprintf(szMeterInfo, " 该计量点当前无效!");
	}	
}

void MenuFunSelect(HPARA hPara)
{
	g_LCDMPNo = *(WORD*)hPara;
	if (bySelType==MS_MP_MODIFY)
	{//维护电表信息
		ModifyMeterPara(hPara);
	}
	else if (bySelType==MS_MP_REAL)
	{//查看实时数据
		MeterRealData();
	}
	else if (bySelType==MS_MP_DAY)
	{//实时数据-日数据
		MeterDayData();
	}
	else if (bySelType == MS_MP_MONTH)
	{//实时数据-月数据
		MeterMonData();
	}
	else if (bySelType == MS_MP_HIS)
	{//查看历史数据
	//	MeterHisData();
	}
	else if (bySelType == MS_MP_ENGY)
	{
		ViewMpEngy();
	}
	else if(bySelType == MS_MP_LIMIT)
	{
		SetLimitPara(hPara);
	}
	else if(bySelType == MS_MP_DYDX)
	{
		ViewDYDXstat();
	}
	else if(bySelType == MS_MP_DLJX)
	{
		ViewDLJXstat();
	}
	else if(bySelType == MS_MP_DYXX)
	{
		ViewDYXXstat();
	}
}
#endif

void OnCycleKey(HPARA hPara,DWORD dwKey)
{
WORD wInd=0;
TMP *pMP;

#if(LCD_SHOW_MODE == LSM_CSG_CON)	
	switch(dwKey)
	{
	case KEY_LEFT:
		for(wInd=0; wInd<MAX_MP_NUM; ++wInd)
		{
			--g_LCDMPNo;
			if (g_LCDMPNo==0) 
			{
				g_LCDMPNo = MAX_MP_NUM;
			}
			pMP = pGetMP(g_LCDMPNo);
			if(pMP==NULLP)
				continue;
			if( (pMP->byType != MP_METER) && (pMP->byType != MP_SAMPLE) )
				continue;
			if(pMP->byValid)
				break;
		}
		WinOnPaint();
		return;
	case KEY_RIGHT:
		for(wInd=0; wInd<MAX_MP_NUM; ++wInd)
		{
			++g_LCDMPNo;
			if (g_LCDMPNo>MAX_MP_NUM) 
			{
				g_LCDMPNo = 1;
			}
			pMP = pGetMP(g_LCDMPNo);
			if(pMP==NULLP)
				continue;
			if( (pMP->byType != MP_METER) && (pMP->byType != MP_SAMPLE) )
				continue;
			if(pMP->byValid)
				break;
		}
		WinOnPaint();
		return;
	}
#endif
	DefaultOnKey(hPara, dwKey, FALSE);
}
#endif