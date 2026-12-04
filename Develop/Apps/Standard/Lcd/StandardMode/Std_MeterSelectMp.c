//选择测量点号
#include "Flats.h"
#if(LCD_SHOW_MODE==LSM_STD)
extern void MeterRealData(void);
extern void ViewMeterPara(void);
extern void ModifyMeterPara(HPARA hPara);
extern void DeleteMeterPara(HPARA hPara);
extern void ViewDirectData(void);

extern void MeterDayData(void);
extern void MeterMonData(void);
extern BYTE GetShowByDrive(WORD byDrive, BYTE byType);
extern char* GetShowDesc( WORD byShow, BYTE byType );
extern int GetCurSelInd( int CtrlsPerPage );
extern BOOL mt_ReadData(WORD wMPNo, WORD wDataType, WORD wStart, WORD wNum, DWORD* pdwData);
extern BYTE JCAddr[6];	//交采测量点地址缓存

WORD g_LCDMPNo;		//当前选择的测量点号或总加组号
static void OnPaint(HPARA hPara,int nPage);
static void OnCreate(HPARA hPara);

static char szMenuDesc[MENUS_SIZE][5];
static BOOL bShowMenu[MENUS_SIZE] = {0};
static long s_nMpNo[MENUS_SIZE] = {0};
static char szMenuStatus[MENUS_SIZE][31];

static void MenuFunSelect(HPARA);
static char szTxt[2][31];
static BYTE bySelType=0;

const WIN_STRUCT g_wsSMM[MENUS_SIZE+3] = 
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

	{CT_ROW, 10|PS_ROW_CENT,  4,1, NULLP, NULLP, NULLP, NULLP, 12},
	{CT_TXT, 11, 0,0, NULLP, NULLP, NULLP, szTxt[0], 0},
	{CT_TXT, 13, 0,0, NULLP, NULLP, NULLP, szTxt[1], 0},
};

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
	WinOnActive(pWin);
}

void MenuFunSelect(HPARA hPara)
{
TMP *pMP;

	g_LCDMPNo = *(WORD*)hPara;
	pMP		= pGetMP(g_LCDMPNo);
	if ( bySelType==0 && pMP!=NULLP )
	{//显示电量
	//	if((pMeter->dwAttr&IS_MET_KHB)||(pMeter->dwAttr&IS_MET_PB))
		{//其他表只需要有功电量(已显示)
			MeterRealData();
		}
	}
	else if (bySelType==1)
	{//显示参数
		ViewMeterPara();
	}
	else if (bySelType==2)
	{//修改表地址
		ModifyMeterPara(hPara);
	}
	else if (bySelType==3)
	{//删除表计
		DeleteMeterPara(hPara);
	}
	else if (bySelType==4)
	{//直抄表
		ViewDirectData();
	}
	else if (bySelType==5)
	{//日数据
        MeterDayData();
	}
	else if (bySelType==6)
	{
        MeterMonData();
	}
}
///////////////////////////////////////////////////////////////
//	函 数 名 : OnCreate
//	函数功能 : 
//	处理过程 : 
//	备    注 : 
//	作    者 : WFG
//	时    间 : 2010年9月8日
//	返 回 值 : void
//	参数说明 : HPARA hPara
///////////////////////////////////////////////////////////////
void OnCreate(HPARA hPara)
{
WORD wNo=0;
int nCnt = 0;
TMP *pMP;
 
	for(wNo=MP_STARTNO;wNo<MAX_MP_NUM;wNo++)  
	{
		pMP = pGetMP(wNo);
		if(pMP->byValid == 0)
		   continue;
		nCnt++;
	}
	SetMenuMax( nCnt,MENUS_SIZE);
}

void OnPaint(HPARA hPara,int nPage)
{
WORD wNo=0;
int nInd = 0, nCnt = 0;
DWORD dwValue; //电表值
TTime time;    //时间

TMP *pMP;
    GetTime(&time);
	if (bySelType==3)
	{//删除表计,实时刷新
		memset( bShowMenu, 0, sizeof(bShowMenu) );
		for(wNo=MP_STARTNO;wNo<MAX_MP_NUM;wNo++)  
		{
			pMP = pGetMP(wNo);
			if(pMP==NULL||pMP->byValid == 0)
			   continue;
			nCnt++;
		}
		SetMenuMax( nCnt,MENUS_SIZE );		
	}	
	SetLineInfo( FONT16,0 );
	nCnt = 0;
	for(wNo=MP_STARTNO;wNo<MAX_MP_NUM;wNo++)  
	{
		pMP = pGetMP(wNo);
		if(pMP->byValid==0)
		   continue;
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
	if(nInd==0)
	{
        DF_sprintf(szTxt[0], "   未配置电能表!!");
		return;
	}
	nInd = GetCurSelInd(MENUS_SIZE);
	if (nInd<0||nInd>ArraySize(g_wsSMM))
	{
		return;
	}
	pMP = pGetMP((WORD)s_nMpNo[nInd]);
	CHECKPTR0(pMP);
	
	if (bySelType==0)
	{//显示电量
		if(mpReadCJTime((WORD)s_nMpNo[nInd],0,&dwValue))
		{
			Sec2Time(dwValue,&time);
			if(dwValue == 0)
			{
				#if(LCD_EN)
					DF_sprintf(szTxt[0], "Time:xx-xx xx:xx" );
				#else
					DF_sprintf(szTxt[0], "抄表时间:xx-xx xx:xx" );
				#endif
			}
			else
			{
			    #if(LCD_EN)
					DF_sprintf(szTxt[0], "Time:%02d-%02d %02d:%02d", time.Mon, time.Day, time.Hour, time.Min );
				#else
					DF_sprintf(szTxt[0], "抄表时间:%02d-%02d %02d:%02d", time.Mon, time.Day, time.Hour, time.Min );
				#endif
			}
		}
		else
		{
#if(LCD_EN)
			DF_sprintf(szTxt[0], " Time:xx-xx xx:xx", time.Mon, time.Day, time.Hour, time.Min );
#else
			DF_sprintf(szTxt[0], "抄表时间:xx-xx xx:xx", time.Mon, time.Day, time.Hour, time.Min );
#endif
		}
		if(mpReadCI((WORD)s_nMpNo[nInd], 0, &dwValue))
		{
			dwValue	/= 10;
#if(LCD_EN)
			DF_sprintf(szTxt[1], " kWh:%5d.%02dkWh", dwValue/100, dwValue%100);
#else
			DF_sprintf(szTxt[1], "有功电量:%5d.%02dkWh", dwValue/100, dwValue%100);
#endif
		}
		else
#if(LCD_EN)
			DF_sprintf(szTxt[1], " kWh:-----.--kWh");
#else
			DF_sprintf(szTxt[1], "有功电量:-----.--kWh");
#endif
	}
	else
	{//显示参数
		if (pMP->byType == MP_SAMPLE)
		{
#if(LCD_EN)
			DF_sprintf( szTxt[0],"SAMPLE:%04x%08x", pMP->Cfg.Met.wAddrEx, pMP->Cfg.Met.dwAddr );
			DF_sprintf(szTxt[1], "Protocol:%s", GetShowDesc(GetShowByDrive(( BYTE)pMP->Cfg.Met.wDrvID,0),0) );
#else
			DF_sprintf( szTxt[0],"交采:%04x%08x", pMP->Cfg.Met.wAddrEx, pMP->Cfg.Met.dwAddr );
			DF_sprintf(szTxt[1], "表规约:%s", GetShowDesc(GetShowByDrive(( BYTE)pMP->Cfg.Met.wDrvID,0),0) );
#endif
		}
		else if (pMP->byType == MP_METER)
		{
#if(LCD_EN)
			DF_sprintf( szTxt[0],"Address:%04x%08x", pMP->Cfg.Met.wAddrEx, pMP->Cfg.Met.dwAddr );
			DF_sprintf(szTxt[1], "Protocol:%s", GetShowDesc(GetShowByDrive(( BYTE)pMP->Cfg.Met.wDrvID,0),0) );
#else
			DF_sprintf( szTxt[0],"表地址:%04x%08x", pMP->Cfg.Met.wAddrEx, pMP->Cfg.Met.dwAddr );
			DF_sprintf(szTxt[1], "表规约:%s", GetShowDesc(GetShowByDrive(( BYTE)pMP->Cfg.Met.wDrvID,0),0) );
#endif
		}
		else 
		{
			DF_sprintf( szTxt[0],"表地址:%04x%08x", pMP->Cfg.Met.wAddrEx, pMP->Cfg.Met.dwAddr );
			DF_sprintf(szTxt[1], "     ");
		}
	}
}
#endif