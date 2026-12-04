///////////////////////////////////////////////////////////////
//	文 件 名 : PowerCutStat.c 
//	文件功能 : 停电统计菜单文件
//	作    者 : 孙宏伟
//	创建时间 : 2015年2月6日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 :
//	历史记录 : 
///////////////////////////////////////////////////////////////
#include "Flats.h"
#if(MD_CSG2015)
#if(LCD_SHOW_MODE == LSM_CSG_LCT)
#include "../../LCDcfg.h"
static void OnPaint(HPARA hPara,int nPage);
static void OnDestroy(HPARA hPara);
static void PowerCutCurrent();
static void PowerCutDay();
static void PowerCutMonth();
static void LCDReadRSta(BYTE byNo,DWORD dwTime,DWORD *pData);
static int nType;
extern BYTE byLineShow;
extern DWORD g_dwLcdMins;
extern WIN_STRUCT g_wsTxt[WS_TXT_SIZE+8];

void ViewPowerCut(HPARA hUser)
{	
TWin *pWin = WinOpenOnDesk();
TDCCfg *p;
TSysCfg *pSysCfg=&gSysCfg;

	CHECKPTR0( pWin );
	p=&pWin->iCfg;
	SetLineInfoEx(FONT16, 0, p );
	nType = (int)(HPARA)hUser;
	p->fOnPaint  = OnPaint;
	p->fOnDestroy = OnDestroy;

	SetWinStruct( p, g_wsTxt, ArraySize(g_wsTxt), 1 );
	WinOnActive(pWin);
}

void OnDestroy(HPARA hPara)
{
	byLineShow = 0;
}

void OnPaint(HPARA hPara,int nPage)
{
	switch(nType)
	{
	default:
	case POWER_CUT_CUR:	PowerCutCurrent();	break;
	case POWER_CUT_DAY: PowerCutDay();		break;
	case POWER_CUT_MON: PowerCutMonth();	break;
	}
}


/************************************************************************/
/* 查看当前停电统计数据                                                 */
/************************************************************************/
void PowerCutCurrent()
{
int nIndex = 0;
DWORD dwData[2] = {0};

		SetTxtStyle( 0, 0|PS_WIN_LEFT );
		LCDReadRSta(0,0,dwData);
		DF_sprintf(g_wsTxt[nIndex++].szBuf,"  当日当月停电统计");
		DF_sprintf(g_wsTxt[nIndex++].szBuf,"    ");
		DF_sprintf(g_wsTxt[nIndex++].szBuf,"当日停电次数:%05d次",dwData[0]);
		DF_sprintf(g_wsTxt[nIndex++].szBuf,"累计时间:    %05d分",dwData[1]);
		DF_sprintf(g_wsTxt[nIndex++].szBuf,"    ");
		LCDReadRSta(1,0,dwData);
		DF_sprintf(g_wsTxt[nIndex++].szBuf,"当月停电次数:%05d次",dwData[0]);
		DF_sprintf(g_wsTxt[nIndex++].szBuf,"累计时间:    %05d分",dwData[1]);
}

void LCDReadRSta(BYTE byNo,DWORD dwTime,DWORD *pData)
{//byNo 0日冻结；1月冻结
TTime Time;
DWORD dwData,dwData1,dwData2;
BOOL nRT;

	if(0 == dwTime)
	{
		nRT = sys_ReadRSta(7,byNo,&pData[0]);
		nRT = sys_ReadRSta(6,byNo,&pData[1]);
	}
	else
	{
		Min2Time(dwTime,&Time);
		if(byNo)
		{
			nRT = sys_ReadMStaMM(MTP_STA,&Time,7,(BYTE *)&pData[0]);
			nRT = sys_ReadMStaMM(MTP_STA,&Time,6,(BYTE *)&pData[1]);
		}
		else
		{
			nRT = sys_ReadDStaMM(MTP_STA,&Time,7,(BYTE *)&pData[0]);
			nRT = sys_ReadDStaMM(MTP_STA,&Time,6,(BYTE *)&pData[1]);
		}
	}
	if(!nRT)
	{
		pData[0] = 0x00;
		pData[1] = 0x00;
	}
}
/************************************************************************/
/* 查看历史日停电统计数据                                               */
/************************************************************************/
void PowerCutDay()
{
int nIndex = 0;
DWORD dwData[2]={0};

	SetTxtStyle( 0, 0|PS_WIN_LEFT );
	LCDReadRSta(0,g_dwLcdMins,dwData);
	DF_sprintf(g_wsTxt[nIndex++].szBuf," 历史日停电统计数据");
	DF_sprintf(g_wsTxt[nIndex++].szBuf," ");
	DF_sprintf(g_wsTxt[nIndex++].szBuf,"停电次数: %05d",dwData[0]);
	DF_sprintf(g_wsTxt[nIndex++].szBuf,"累计时间: %05d 分",dwData[1]);
}


/************************************************************************/
/* 查看历史月停电统计数据                                               */
/************************************************************************/
void PowerCutMonth()
{
int nIndex = 0;
DWORD dwData[2]={0};

	SetTxtStyle( 0, 0|PS_WIN_LEFT );
	LCDReadRSta(1,g_dwLcdMins,dwData);
	DF_sprintf(g_wsTxt[nIndex++].szBuf," 历史月停电统计数据");
	DF_sprintf(g_wsTxt[nIndex++].szBuf," ");
	DF_sprintf(g_wsTxt[nIndex++].szBuf,"停电次数 : %05d",dwData[0]);
	DF_sprintf(g_wsTxt[nIndex++].szBuf,"累计时间 : %05d 分",dwData[1]);
}
#endif//#if(LCD_SHOW_MODE == LSM_CSG_LCT)
#endif//#if(MD_CSG2015)