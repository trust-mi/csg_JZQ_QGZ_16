#if(0)//////////////////////////////////////////////////////////////
//	文 件 名 : ViewMPRealData.c 
//	文件功能 : 
//	作    者 : 孙宏伟
//	创建时间 : 
//	项目名称 ：版本管理
//	操作系统 : 
//	备    注 : 
/*	历史记录 :
zd  2015年9月30日 
YBJ 2015年9月30日 增加101规约的显示
*/ 
#endif///////////////////////////////////////////////////////////////
#include "Flats.h"
#include<math.h>
#if(MD_CSG2015)
extern WORD g_LCDMPNo;
extern void OnCycleKey(HPARA hPara,DWORD dwkey);
static DWORD dwMPType;
static const char *UDesc[] = {"Ua", "Ub", "Uc"};
static const char *IDesc[] = {"Ia", "Ib", "Ic"};
static const char *ABCDesc[] = {"总", " A", " B", " C"};
static const char *FVDec[] = {"总","尖","峰","平","谷"};
static void DispPara();
static void DispU();
static void DispI();
static void DisFrequency();
static void DispImpActive();
static void DispExpActive();
static void DispImpReactive();
static void DispExpReactive();
static void DispActPower();
static void DispReactPower();
static void DispPowerFac();
static void DispQuad1();
static void DispQuad2();
static void DispQuad3();
static void DispQuad4();
static void MonthDemand();
static void DispURect();
static void DispIRect();
extern BOOL mp_CSGGetMPPara(WORD wMPNo,DWORD dwFlag,DWORD *pPara);
extern BOOL IsZbMP(WORD wMPNo);
extern BOOL mpReadCJTime(WORD wMPNo,DWORD dwNo,DWORD *pdwTime);
static void OnConDataPaint(HPARA hPara,int nPage);//单相表
//负控
static void OnLCTRealPaint(HPARA hPara,int nPage);//实时数据
static void OnDestroy(HPARA hPara);
extern WIN_STRUCT g_wsTxt[WS_TXT_SIZE+8];
extern BYTE byLineShow;
///////////////////////////////////////////////////////////////
void MeterRealData(void)
{
TWin *pWin=WinOpenOnDesk();
TDCCfg *p;
TMP *pMP=pGetMP(g_LCDMPNo);
	
	dwMPType = 0;
	CHECKPTR0(pWin);
	CHECKPTR0(pMP);
	p = &(pWin->iCfg);
#if(LCD_SHOW_MODE ==LSM_CSG_CON)
	mp_CSGGetMPPara(g_LCDMPNo,BIT5,&dwMPType);	
	p->fOnPaint  = OnConDataPaint;
#elif(LCD_SHOW_MODE == LSM_CSG_LCT)
	p->fOnPaint  = OnLCTRealPaint;
#endif
	p->hObj = (HPARA)g_LCDMPNo;
	p->fOnDestroy = OnDestroy;
	p->fOnKey = OnCycleKey;
	p->fOnTimeOut	= StdTimeOut;

	SetWinStruct(p, g_wsTxt, WS_TXT_SIZE, 1/*16|MASK_PAGE_SHOW*/);
	WinOnActive(pWin);	
}

void OnDestroy(HPARA hPara)
{
	byLineShow = 0;
}

void OnConDataPaint(HPARA hPara,int nPage)
{
int nInd = 0;
DWORD dwValue=0,dwTime=0,dwFlag = BIT0;
WORD wMPNo = g_LCDMPNo;
TMP *pMP = pGetMP(g_LCDMPNo);
TXL xl={0};
TSysCfg *pSys = &gSysCfg;
char szLAddr[17]={0};
	
	memset(szLAddr,0,sizeof(szLAddr));
	mp_CSGGetMPPara(g_LCDMPNo,dwFlag,&dwValue);
	if(dwValue == 0)
	{
		SetPageMax(1);
		DF_sprintf( g_wsTxt[nInd++].szBuf, " " );
		DF_sprintf( g_wsTxt[nInd++].szBuf, " " );
        DF_sprintf( g_wsTxt[nInd++].szBuf, "实时数据 " );
		DF_sprintf( g_wsTxt[nInd++].szBuf, " " );
        DF_sprintf( g_wsTxt[nInd++].szBuf, "该计量点无效!" );
		return;
	}
	byLineShow = 0;
	DF_sprintf( szLAddr, "%06x-%06x" ,pSys->dwCityCode,pSys->dwFKAddr);
	if (dwMPType == 1)
	{
		SetPageMax(7);
		switch(nPage)
		{
		case 0:	DispImpActive();	break;
		case 1:	DispExpActive();	break;
		case 2:	DispU();			break;
		case 3:	DispI();			break;
		case 4:	DispActPower();		break;
		case 5:	DispReactPower();	break;
		case 6:	DispPowerFac();		break;
		default:	return;			break;
		}
	}
	else if (dwMPType ==2)
	{
		SetPageMax(14);
		switch(nPage)
		{
		case 0:	DispImpActive();	break;
		case 1:	DispImpReactive();	break;
		case 2:	DispExpActive();	break;
		case 3:	DispExpReactive();	break;
		case 4:	MonthDemand();		break;
		case 5:	DispQuad1();		break;
		case 6:	DispQuad2();		break;
		case 7:	DispQuad3();		break;
		case 8:	DispQuad4();		break;
		case 9:	DispU();			break;
		case 10: DispI();			break;
		case 11: DispActPower();	break;
		case 12: DispReactPower();	break;
		case 13: DispPowerFac();	break;
		}
	}
	else
	{
		SetPageMax(9);
		switch(nPage)
		{
		case 0:	DispImpActive();	break;
		case 1:	DispImpReactive();	break;
		case 2:	DispExpActive();	break;
		case 3:	DispExpReactive();	break;
		case 4:	DispU();			break;
		case 5:	DispI();			break;
		case 6:	DispActPower();		break;
		case 7:	DispReactPower();	break;
		case 8:	DispPowerFac();		break;
		}
	}
}

/************************************************************************/
/* 负荷管理终端                                                         */
/************************************************************************/
void OnLCTRealPaint(HPARA hPara,int nPage)
{
TSysCfg *pSys = &gSysCfg;
int nInd = 0;
DWORD dwValue,dwTime=0;
DWORD dwFlag = BIT0;//|BIT1|BIT2|BIT3|BIT4|BIT12|BIT13;
WORD wMPNo = g_LCDMPNo;
TMP *pMP = pGetMP(g_LCDMPNo);
char szLAddr[17]={0};
	
	memset(szLAddr,0,sizeof(szLAddr));
	mp_CSGGetMPPara(g_LCDMPNo,dwFlag,&dwValue);
	if(dwValue == 0)
	{
		SetPageMax(1);
		DF_sprintf( g_wsTxt[nInd++].szBuf, " " );
		DF_sprintf( g_wsTxt[nInd++].szBuf, " " );
        DF_sprintf( g_wsTxt[nInd++].szBuf, "实时数据 " );
		DF_sprintf( g_wsTxt[nInd++].szBuf, " " );
        DF_sprintf( g_wsTxt[nInd++].szBuf, "该计量点无效!" );
		return;
	}
	SetPageMax(9);
	byLineShow = 0;
	DF_sprintf( szLAddr, "%06x-%06x" ,pSys->dwCityCode,pSys->dwFKAddr);
	switch(nPage)
	{
	case 0:	DispPara();		break;
	case 1:	DispU();		break;
	case 2:	DispI();		break;
	case 3:	DisFrequency();	break;
	case 4:	DispURect();	break;
	case 5:	DispIRect();	break;
	case 6:	DispActPower();	break;
	case 7:	DispReactPower();	break;
	case 8:	DispPowerFac();	break;
	}
}

//计量点参数
void DispPara()
{
int nIndex=0;
const char *MPValid[] = {"无效","有效"};
#if(MD_LPK101)
const char *MPProp[] = {"485表","模拟量","脉冲量","计算值","交流采样","故障指示"};
#else
const char *MPProp[] = {"485表","模拟量","脉冲量","计算值","交流采样"};
#endif
const char *MPRule[] = {"97规约","07规约","广东97规约","广东07规约","威胜规约","兰吉尔B表","兰吉尔D表","EDMI表规约"};
const char *MPChk[] = {"1位","1.5位","2位"};
WORD wMPNo = g_LCDMPNo;
DWORD dwValue[7]={0};
DWORD dwFlag = BIT0|BIT1|BIT2|BIT3|BIT4|BIT12|BIT13;
	
//	mp_CSGGetMPPara(g_LCDMPNo,dwFlag,&dwValue);
	SetLineInfo( FONT16, 0 );
	SetTxtStyle( 0, PS_WIN_LEFT );

	mp_CSGGetMPPara(wMPNo,dwFlag,&dwValue[0]);
	DF_sprintf(g_wsTxt[nIndex++].szBuf, "状  态: %s",MPValid[dwValue[0]]);
#if(MD_LPK101)
	if (dwValue[1] == 0x1f)
	{
		dwValue[1] = 6;
	}
#endif
	DF_sprintf(g_wsTxt[nIndex++].szBuf, "性  质: %s",MPProp[dwValue[1]-1]);
	DF_sprintf(g_wsTxt[nIndex++].szBuf, "表地址: %04x%08x",dwValue[3],dwValue[2]);
	if((dwValue[1] == 5)
		||(dwValue[1] == 6))
	{//交采
		DF_sprintf(g_wsTxt[nIndex++].szBuf, "规约号: ");
		DF_sprintf(g_wsTxt[nIndex++].szBuf, "端口号: ");
		DF_sprintf(g_wsTxt[nIndex++].szBuf, "波特率: ");
		DF_sprintf(g_wsTxt[nIndex++].szBuf, "校验位: ");
	}
	else
	{
		DF_sprintf(g_wsTxt[nIndex++].szBuf, "规约号: %s",MPRule[dwValue[4]]);
		DF_sprintf(g_wsTxt[nIndex++].szBuf, "端口号: RS485_%d",dwValue[5]+1);
		DF_sprintf(g_wsTxt[nIndex++].szBuf, "波特率: %d",HHBYTE(dwValue[6])*300);
		DF_sprintf(g_wsTxt[nIndex++].szBuf, "校验位: %s",MPChk[LLBYTE(dwValue[6])]);
	}
}
//显示电压
void DispU()
{
int nInd=0,w;
DWORD dwValue=0,dwTime=0;
WORD wMPNo = g_LCDMPNo;
TTime time;
long AI;
	SetLineInfo(FONT16,6);
	SetTxtStyle( 0, PS_WIN_LEFT );
	DF_sprintf( g_wsTxt[nInd++].szBuf, "      电压 (V)" );
	for ( w=0; w<3; ++w )
	{
		if(mpReadAI(wMPNo,w ,&AI))
		{
			if (!IsACSupply())
				AI = 0;
			AI /= 10;
			DF_sprintf(g_wsTxt[nInd++].szBuf,"    %s:   %3d.%d", UDesc[w], AI/10,AI%10);
		}
		else
			DF_sprintf( g_wsTxt[nInd++].szBuf,"    %s:   ---.-", UDesc[w] );
	}
	if (mpReadCJTime(wMPNo,8,&dwTime))
	{
		Sec2Time(dwTime,&time);
		if(dwTime == 0)
			DF_sprintf( g_wsTxt[nInd++].szBuf, " 时间xx/xx/xx xx:xx" );
		else
			DF_sprintf( g_wsTxt[nInd++].szBuf, " 时间%02d/%02d/%02d %02d:%02d", time.wYear%100,time.Mon, time.Day, time.Hour, time.Min );
	}
	else
		DF_sprintf( g_wsTxt[nInd++].szBuf, " 时间xx/xx/xx xx:xx" );
}
//显示电流
void DispI()
{
int nInd=0,w;
DWORD dwValue=0,dwTime=0;
WORD wMPNo = g_LCDMPNo;
TTime time;
long AI;
	SetLineInfo(FONT16,6);
	SetTxtStyle( 0, PS_WIN_LEFT );
	DF_sprintf( g_wsTxt[nInd++].szBuf, "      电流 (A)" );
	for ( w=0; w<3; ++w )
	{
		if(mpReadAI(wMPNo,w+3 ,&AI))
		{
			if (!IsACSupply())
				AI = 0;
			if(AI < 0)
			{
				AI	= 0-AI;
				DF_sprintf(g_wsTxt[nInd++].szBuf,"    %s: -%3d.%03d",IDesc[w],AI/1000,AI%1000);
			}
			else
			{
				if(AI > 800000)
					AI	= AI-800000;
				DF_sprintf(g_wsTxt[nInd++].szBuf,"    %s:  %3d.%03d",IDesc[w],AI/1000,AI%1000);
			} 				
		}
		else
			DF_sprintf( g_wsTxt[nInd++].szBuf,"    %s:  ---.---",IDesc[w] );
	}
	if (mpReadCJTime(wMPNo,8,&dwTime))
	{
		Sec2Time(dwTime,&time);
		if(dwTime == 0)
			DF_sprintf( g_wsTxt[nInd++].szBuf, " 时间xx/xx/xx xx:xx" );
		else
			DF_sprintf( g_wsTxt[nInd++].szBuf, " 时间%02d/%02d/%02d %02d:%02d", time.wYear%100,time.Mon, time.Day, time.Hour, time.Min );
	}
	else
		DF_sprintf( g_wsTxt[nInd++].szBuf, " 时间xx/xx/xx xx:xx" );
}
void DisFrequency()
{
int nInd=0;
DWORD dwTime=0;
WORD wMPNo = g_LCDMPNo;
TTime time;
long AI;
	SetLineInfo(FONT16,6);
	SetTxtStyle( 0, PS_WIN_LEFT );
	DF_sprintf( g_wsTxt[nInd++].szBuf, "      频率 (Hz)" );
	DF_sprintf( g_wsTxt[nInd++].szBuf, " " );
	if(mpReadAI(wMPNo,29 ,&AI))
	{
		if (!IsACSupply())
			AI = 0;
		DF_sprintf(g_wsTxt[nInd++].szBuf,"       %2d.%02d",AI/1000,(AI%1000)/10);				
	}
	else
		DF_sprintf( g_wsTxt[nInd++].szBuf,"       ---.---" );
	DF_sprintf( g_wsTxt[nInd++].szBuf, " " );
	if (mpReadCJTime(wMPNo,8,&dwTime))
	{
		Sec2Time(dwTime,&time);
		if(dwTime == 0)
			DF_sprintf( g_wsTxt[nInd++].szBuf, " 时间xx/xx/xx xx:xx" );
		else
			DF_sprintf( g_wsTxt[nInd++].szBuf, " 时间%02d/%02d/%02d %02d:%02d", time.wYear%100,time.Mon, time.Day, time.Hour, time.Min );
	}
	else
		DF_sprintf( g_wsTxt[nInd++].szBuf, " 时间xx/xx/xx xx:xx" );
}
//正向有功
void DispImpActive()
{
int nInd=0,w;
DWORD dwValue=0,dwTime=0;
WORD wMPNo = g_LCDMPNo;
TTime time;
	SetLineInfo(FONT16,1);
	SetTxtStyle( 0, PS_WIN_LEFT );		
	DF_sprintf( g_wsTxt[nInd++].szBuf, "正向有功电能示值 KWh" );
	for(w=0;w<5;w++)
	{
		if(mpReadCI(wMPNo,w,&dwValue))
		{
			DF_sprintf( g_wsTxt[nInd++].szBuf, "    %s: %6d.%02d", FVDec[w],dwValue/1000, (dwValue/10)%100 );
		}
		else
		{
			DF_sprintf( g_wsTxt[nInd++].szBuf, "    %s: ------.--" ,FVDec[w]);
		}
	}
	
	if (mpReadCJTime(wMPNo,0,&dwTime))
	{
		Sec2Time(dwTime,&time);
		if(dwTime == 0)
			DF_sprintf( g_wsTxt[nInd++].szBuf, " 时间xx/xx/xx xx:xx" );
		else
			DF_sprintf( g_wsTxt[nInd++].szBuf, " 时间%02d/%02d/%02d %02d:%02d", time.wYear%100,time.Mon, time.Day, time.Hour, time.Min );
	}
	else
		DF_sprintf( g_wsTxt[nInd++].szBuf, " 时间xx/xx/xx xx:xx" );
}
//反向有功
void DispExpActive()
{
int nInd=0,w;
DWORD dwValue=0,dwTime=0;
WORD wMPNo = g_LCDMPNo;
TTime time;
	SetLineInfo(FONT16,1);
	SetTxtStyle( 0, PS_WIN_LEFT );
	DF_sprintf( g_wsTxt[nInd++].szBuf, "反向有功电能示值 KWh" );
	for(w=0;w<5;w++)
	{
		if(mpReadCI(wMPNo,w+5,&dwValue))
		{
			DF_sprintf( g_wsTxt[nInd++].szBuf, "    %s: %6d.%02d", FVDec[w],dwValue/1000, (dwValue/10)%100 );
		}
		else
		{
			DF_sprintf( g_wsTxt[nInd++].szBuf, "    %s: ------.--" ,FVDec[w]);
		}
	}
	if (mpReadCJTime(wMPNo,1,&dwTime))
	{
		Sec2Time(dwTime,&time);
		if(dwTime == 0)
			DF_sprintf( g_wsTxt[nInd++].szBuf, " 时间xx/xx/xx xx:xx" );
		else
			DF_sprintf( g_wsTxt[nInd++].szBuf, " 时间%02d/%02d/%02d %02d:%02d", time.wYear%100,time.Mon, time.Day, time.Hour, time.Min );
	}
	else
		DF_sprintf( g_wsTxt[nInd++].szBuf, " 时间xx/xx/xx xx:xx" );
}

//正向无功
void DispImpReactive()
{
int nInd=0,w;
DWORD dwValue=0,dwTime=0;
WORD wMPNo = g_LCDMPNo;
TTime time;
	SetLineInfo(FONT16,1);
	SetTxtStyle( 0, PS_WIN_LEFT );
	DF_sprintf( g_wsTxt[nInd++].szBuf, "正向无功电能示值KVarh" );
	for(w=0;w<5;w++)
	{
		if(mpReadCI(wMPNo,w+10,&dwValue))
		{
			DF_sprintf( g_wsTxt[nInd++].szBuf, "    %s: %6d.%02d", FVDec[w],dwValue/1000, (dwValue/10)%100 );
		}
		else
		{
			DF_sprintf( g_wsTxt[nInd++].szBuf, "    %s: ------.--" ,FVDec[w]);
		}
	}
	if (mpReadCJTime(wMPNo,2,&dwTime))
	{
		Sec2Time(dwTime,&time);
		if(dwTime == 0)
			DF_sprintf( g_wsTxt[nInd++].szBuf, " 时间xx/xx/xx xx:xx" );
		else
			DF_sprintf( g_wsTxt[nInd++].szBuf, " 时间%02d/%02d/%02d %02d:%02d", time.wYear%100,time.Mon, time.Day, time.Hour, time.Min );
	}
	else
		DF_sprintf( g_wsTxt[nInd++].szBuf, " 时间xx/xx/xx xx:xx" );
}

//反向无功
void DispExpReactive()
{
int nInd=0,w;
DWORD dwValue=0,dwTime=0;
WORD wMPNo = g_LCDMPNo;
TTime time;
	SetLineInfo(FONT16,1);
	SetTxtStyle( 0, PS_WIN_LEFT );
	DF_sprintf( g_wsTxt[nInd++].szBuf,"反向无功电能示值KVarh");
	for(w=0;w<5;w++)
	{
		if(mpReadCI(wMPNo,w+15,&dwValue))
		{
			DF_sprintf( g_wsTxt[nInd++].szBuf, "    %s: %6d.%02d", FVDec[w],dwValue/1000, (dwValue/10)%100 );
		}
		else
		{
			DF_sprintf( g_wsTxt[nInd++].szBuf, "    %s: ------.--" ,FVDec[w]);
		}
	}
	if (mpReadCJTime(wMPNo,3,&dwTime))
	{
		Sec2Time(dwTime,&time);
		if(dwTime == 0)
			DF_sprintf( g_wsTxt[nInd++].szBuf, " 时间xx/xx/xx xx:xx" );
		else
			DF_sprintf( g_wsTxt[nInd++].szBuf, " 时间%02d/%02d/%02d %02d:%02d", time.wYear%100,time.Mon, time.Day, time.Hour, time.Min );
	}
	else
		DF_sprintf( g_wsTxt[nInd++].szBuf, " 时间xx/xx/xx xx:xx" );
}
//有功功率
void DispActPower()
{
int nInd=0,w;
DWORD dwValue=0,dwTime=0;
WORD wMPNo = g_LCDMPNo;
TTime time;
long AI;
	SetLineInfo(FONT16,3);
	SetTxtStyle( 0, PS_WIN_LEFT );
	DF_sprintf( g_wsTxt[nInd++].szBuf, "    有功功率 (KW)" );
	for ( w=0; w<4; ++w )
	{
		if(mpReadAI(wMPNo,w+6 ,&AI))
		{
			if (!IsACSupply())
				AI = 0;
			if(AI < 0)
			{
				AI = 0-AI;
				DF_sprintf(g_wsTxt[nInd++].szBuf,"    %s:-%2d.%04d", ABCDesc[w], AI/10000,AI%10000);
			}
			else
			{
				if(AI > 800000)
					AI	= AI-800000;
				DF_sprintf(g_wsTxt[nInd++].szBuf,"    %s: %2d.%04d", ABCDesc[w], AI/10000,AI%10000);
			}
		}
		else
			DF_sprintf(g_wsTxt[nInd++].szBuf,"    %s: --.----", ABCDesc[w]);
	}
	if (mpReadCJTime(wMPNo,8,&dwTime))
	{
		Sec2Time(dwTime,&time);
		if(dwTime == 0)
			DF_sprintf( g_wsTxt[nInd++].szBuf, " 时间xx/xx/xx xx:xx" );
		else
			DF_sprintf( g_wsTxt[nInd++].szBuf, " 时间%02d/%02d/%02d %02d:%02d", time.wYear%100,time.Mon, time.Day, time.Hour, time.Min );
	}
	else
		DF_sprintf( g_wsTxt[nInd++].szBuf, " 时间xx/xx/xx xx:xx" );

}

//无功功率
void DispReactPower()
{
int nInd=0,w;
DWORD dwValue=0,dwTime=0;
WORD wMPNo = g_LCDMPNo;
TTime time;
long AI;
	SetLineInfo(FONT16,3);
	SetTxtStyle( 0, PS_WIN_LEFT );
	DF_sprintf( g_wsTxt[nInd++].szBuf, "    无功功率 (KVar)" );
	for ( w=0; w<4; ++w )
	{
		if(mpReadAI(wMPNo,w+10 ,&AI))
		{
			if (!IsACSupply())
				AI = 0;
			if(AI < 0)
			{
				AI = 0-AI;
				DF_sprintf(g_wsTxt[nInd++].szBuf,"    %s:-%2d.%04d", ABCDesc[w],AI/10000,AI%10000);
			}
			else
			{
				if(AI > 800000)
					AI	= AI-800000;
				DF_sprintf(g_wsTxt[nInd++].szBuf,"    %s: %2d.%04d", ABCDesc[w],AI/10000,AI%10000);
			}
		}
	else
		DF_sprintf(g_wsTxt[nInd++].szBuf,"    %s: --.----", ABCDesc[w]);
	}
	if (mpReadCJTime(wMPNo,8,&dwTime))
	{
		Sec2Time(dwTime,&time);
		if(dwTime == 0)
			DF_sprintf( g_wsTxt[nInd++].szBuf, " 时间xx/xx/xx xx:xx" );
		else
			DF_sprintf( g_wsTxt[nInd++].szBuf, " 时间%02d/%02d/%02d %02d:%02d", time.wYear%100,time.Mon, time.Day, time.Hour, time.Min );
	}
	else
		DF_sprintf( g_wsTxt[nInd++].szBuf, " 时间xx/xx/xx xx:xx" );
}

//功率因数
void DispPowerFac()
{
int nInd=0,w;
DWORD dwValue=0,dwTime=0;
WORD wMPNo = g_LCDMPNo;
TTime time;	
long AI;
	SetLineInfo(FONT16,3);
	SetTxtStyle( 0, PS_WIN_LEFT );
	DF_sprintf( g_wsTxt[nInd++].szBuf, "      功率因数" );
	for ( w=0; w<4; ++w )
	{
		if(mpReadAI(wMPNo,w+14 ,&AI))
		{
			if (!IsACSupply())
				AI = 0;
			if(AI < 0)
			{
				AI = 0-AI;
				DF_sprintf(g_wsTxt[nInd++].szBuf,"    %s: -%d.%03d",ABCDesc[w], (AI/10)/1000,(AI/10)%1000);
			}
			else
				DF_sprintf(g_wsTxt[nInd++].szBuf,"    %s:  %d.%03d",ABCDesc[w], (AI/10)/1000,(AI/10)%1000);
		}
		else
			DF_sprintf(g_wsTxt[nInd++].szBuf,"    %s:  ---.---", ABCDesc[w]);
	}
	if (mpReadCJTime(wMPNo,8,&dwTime))
	{
		Sec2Time(dwTime,&time);
		if(dwTime == 0)
			DF_sprintf( g_wsTxt[nInd++].szBuf, " 时间xx/xx/xx xx:xx" );
		else
			DF_sprintf( g_wsTxt[nInd++].szBuf, " 时间%02d/%02d/%02d %02d:%02d", time.wYear%100,time.Mon, time.Day, time.Hour, time.Min );
	}
	else
		DF_sprintf( g_wsTxt[nInd++].szBuf, " 时间xx/xx/xx xx:xx" );
}
//一象限无功
void DispQuad1()
{
int nInd=0,w;
DWORD dwValue=0,dwTime=0;
WORD wMPNo = g_LCDMPNo;
TTime time;
	SetLineInfo(FONT16,1);
	SetTxtStyle( 0, PS_WIN_LEFT );
	DF_sprintf( g_wsTxt[nInd++].szBuf,"  一象限无功 KVarh");
	for(w=0;w<5;w++)
	{
		if(mpReadCI(wMPNo,w+20,&dwValue))
		{
			DF_sprintf( g_wsTxt[nInd++].szBuf, "    %s: %d.%02d", FVDec[w],dwValue/1000, (dwValue/10)%100 );
		}
		else
		{
			DF_sprintf( g_wsTxt[nInd++].szBuf, "    %s: ------.--" ,FVDec[w]);
		}
	}
	if (mpReadCJTime(wMPNo,8,&dwTime))
	{
		Sec2Time(dwTime,&time);
		if(dwTime == 0)
			DF_sprintf( g_wsTxt[nInd++].szBuf, " 时间xx/xx/xx xx:xx" );
		else
			DF_sprintf( g_wsTxt[nInd++].szBuf, " 时间%02d/%02d/%02d %02d:%02d", time.wYear%100,time.Mon, time.Day, time.Hour, time.Min );
	}
	else
		DF_sprintf( g_wsTxt[nInd++].szBuf, " 时间xx/xx/xx xx:xx" );
}
//二象限无功
void DispQuad2()
{
int nInd=0,w;
DWORD dwValue=0,dwTime=0;
WORD wMPNo = g_LCDMPNo;
TTime time;
	SetLineInfo(FONT16,1);
	SetTxtStyle( 0, PS_WIN_LEFT );
	DF_sprintf( g_wsTxt[nInd++].szBuf,"  二象限无功 KVarh");
	for(w=0;w<5;w++)
	{
		if(mpReadCI(wMPNo,w+25,&dwValue))
		{
			DF_sprintf( g_wsTxt[nInd++].szBuf, "    %s: %d.%02d", FVDec[w],dwValue/1000, (dwValue/10)%100 );
		}
		else
		{
			DF_sprintf( g_wsTxt[nInd++].szBuf, "    %s: ------.--" ,FVDec[w]);
		}
	}
	if (mpReadCJTime(wMPNo,8,&dwTime))
	{
		Sec2Time(dwTime,&time);
		if(dwTime == 0)
			DF_sprintf( g_wsTxt[nInd++].szBuf, " 时间xx/xx/xx xx:xx" );
		else
			DF_sprintf( g_wsTxt[nInd++].szBuf, " 时间%02d/%02d/%02d %02d:%02d", time.wYear%100,time.Mon, time.Day, time.Hour, time.Min );
	}
	else
		DF_sprintf( g_wsTxt[nInd++].szBuf, " 时间xx/xx/xx xx:xx" );	
}
//三象限无功
void DispQuad3()
{
int nInd=0,w;
DWORD dwValue=0,dwTime=0;
WORD wMPNo = g_LCDMPNo;
TTime time;	
	SetLineInfo(FONT16,1);
	SetTxtStyle( 0, PS_WIN_LEFT );
	DF_sprintf( g_wsTxt[nInd++].szBuf,"  三象限无功 KVarh");
	for(w=0;w<5;w++)
	{
		if(mpReadCI(wMPNo,w+30,&dwValue))
		{
			DF_sprintf( g_wsTxt[nInd++].szBuf, "    %s: %d.%02d", FVDec[w],dwValue/1000, (dwValue/10)%100 );
		}
		else
		{
			DF_sprintf( g_wsTxt[nInd++].szBuf, "    %s: ------.--" ,FVDec[w]);
		}	
	}	
	if (mpReadCJTime(wMPNo,8,&dwTime))
	{
		Sec2Time(dwTime,&time);
		if(dwTime == 0)
			DF_sprintf( g_wsTxt[nInd++].szBuf, " 时间xx/xx/xx xx:xx" );
		else
			DF_sprintf( g_wsTxt[nInd++].szBuf, " 时间%02d/%02d/%02d %02d:%02d", time.wYear%100,time.Mon, time.Day, time.Hour, time.Min );
	}
	else
		DF_sprintf( g_wsTxt[nInd++].szBuf, " 时间xx/xx/xx xx:xx" );
}
//四象限无功
void DispQuad4()
{
int nInd=0,w;
DWORD dwValue=0,dwTime=0;
WORD wMPNo = g_LCDMPNo;
TTime time;	

	SetLineInfo(FONT16,1);
	SetTxtStyle( 0, PS_WIN_LEFT );
	DF_sprintf( g_wsTxt[nInd++].szBuf,"  四象限无功 KVarh");
	for(w=0;w<5;w++)
	{
		if(mpReadCI(wMPNo,w+35,&dwValue))
		{
			DF_sprintf( g_wsTxt[nInd++].szBuf, "    %s: %d.%02d", FVDec[w],dwValue/1000, (dwValue/10)%100 );
		}
		else
		{
			DF_sprintf( g_wsTxt[nInd++].szBuf, "    %s: ------.--" ,FVDec[w]);
		}
	}
	if (mpReadCJTime(wMPNo,8,&dwTime))
	{
		Sec2Time(dwTime,&time);
		if(dwTime == 0)
			DF_sprintf( g_wsTxt[nInd++].szBuf, " 时间xx/xx/xx xx:xx" );
		else
			DF_sprintf( g_wsTxt[nInd++].szBuf, " 时间%02d/%02d/%02d %02d:%02d", time.wYear%100,time.Mon, time.Day, time.Hour, time.Min );
	}
	else
				DF_sprintf( g_wsTxt[nInd++].szBuf, " 时间xx/xx/xx xx:xx" );
}

void MonthDemand()
{
int nInd=0,w;
DWORD dwValue=0,dwTime=0;
WORD wMPNo = g_LCDMPNo;
TXL xl={0};
	SetLineInfo(FONT16,1);
	DF_sprintf( g_wsTxt[nInd++].szBuf, "  月最大需量 (KW)" );
	for ( w=0; w<2; ++w )
	{
		if (mpReadXL(wMPNo,1<<w,&xl))
		{
			DF_sprintf(g_wsTxt[nInd++].szBuf,"正向需量%s %d.%04d", FVDec[w], xl.dwValue/10000,xl.dwValue%10000);
			DF_sprintf( g_wsTxt[nInd++].szBuf, " ");
			DF_sprintf( g_wsTxt[nInd++].szBuf, "时间%02d/%02d/%02d %02d:%02d", xl.Time.wYear%100,xl.Time.Mon,xl.Time.Day,xl.Time.Hour,xl.Time.Min);
		}
		else
		{
			DF_sprintf(g_wsTxt[nInd++].szBuf,"正向需量%s --.----", FVDec[w]);
			DF_sprintf(g_wsTxt[nInd++].szBuf,"  ");		
			DF_sprintf( g_wsTxt[nInd++].szBuf, "时间xx/xx/xx xx:xx" );
		}
		}
}
//电压相位角
void DispURect()
{
int nInd=0,w;
DWORD dwValue=0,dwTime=0;
WORD wMPNo = g_LCDMPNo;
long AI;
TTime time;	
	SetLineInfo(FONT16,6);
	SetTxtStyle( 0, PS_WIN_LEFT );
	DF_sprintf( g_wsTxt[nInd++].szBuf, "    电压相位角(°)" );
	for ( w=1; w<4; ++w )
	{
		if(mpReadAI(wMPNo,w+18 ,&AI))
		{
			if (!IsACSupply())
				AI = 0;
			if(AI < 0)
			{
				AI = 0-AI;
				DF_sprintf(g_wsTxt[nInd++].szBuf,"    %s:-%3d.%d", ABCDesc[w], AI/100,(AI%100)/10);
			}
			else
			{
				if(AI > 800000)
					AI	= AI-800000;
				DF_sprintf(g_wsTxt[nInd++].szBuf,"    %s: %3d.%d", ABCDesc[w], AI/100,(AI%100)/10);
			}
		}
		else
			DF_sprintf(g_wsTxt[nInd++].szBuf,"    %s: ---.-", ABCDesc[w]);
	}
	if (mpReadCJTime(wMPNo,8,&dwTime))
	{
		Sec2Time(dwTime,&time);
		if(dwTime == 0)
			DF_sprintf( g_wsTxt[nInd++].szBuf, " 时间xx/xx/xx xx:xx" );
		else
			DF_sprintf( g_wsTxt[nInd++].szBuf, " 时间%02d/%02d/%02d %02d:%02d", time.wYear%100,time.Mon, time.Day, time.Hour, time.Min );
	}
	else
		DF_sprintf( g_wsTxt[nInd++].szBuf, " 时间xx/xx/xx xx:xx" );
}
//电流相位角
void DispIRect()
{
int nInd=0,w;
DWORD dwValue=0,dwTime=0;
WORD wMPNo = g_LCDMPNo;
long AI;
TTime time;	
	SetLineInfo(FONT16,6);
	SetTxtStyle( 0, PS_WIN_LEFT );
	DF_sprintf( g_wsTxt[nInd++].szBuf, "    电流相位角(°)" );
	for ( w=1; w<4; ++w )
	{
		if(mpReadAI(wMPNo,w+21 ,&AI))
		{
			if (!IsACSupply())
				AI = 0;
			if(AI < 0)
			{
				AI = 0-AI;
				DF_sprintf(g_wsTxt[nInd++].szBuf,"    %s:-%3d.%d", ABCDesc[w],AI/100,(AI%100)/10);
			}
			else
			{
				if(AI > 800000)
					AI	= AI-800000;
				DF_sprintf(g_wsTxt[nInd++].szBuf,"    %s: %3d.%d", ABCDesc[w],AI/100,(AI%100)/10);
			}
		}
		else
			DF_sprintf(g_wsTxt[nInd++].szBuf,"    %s: ---.-", ABCDesc[w]);
	}
	if (mpReadCJTime(wMPNo,8,&dwTime))
	{
		Sec2Time(dwTime,&time);
		if(dwTime == 0)
			DF_sprintf( g_wsTxt[nInd++].szBuf, " 时间xx/xx/xx xx:xx" );
		else
			DF_sprintf( g_wsTxt[nInd++].szBuf, " 时间%02d/%02d/%02d %02d:%02d", time.wYear%100,time.Mon, time.Day, time.Hour, time.Min );
	}
	else
				DF_sprintf( g_wsTxt[nInd++].szBuf, " 时间xx/xx/xx xx:xx" );
}


#endif
