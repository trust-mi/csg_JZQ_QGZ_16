///////////////////////////////////////////////////////////////
//	文 件 名 : ViewEvent.c  
//	文件功能 : 事件记录
//	作    者 : 孙宏伟
//	创建时间 : 2015年3月01日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 :
//	历史记录 : 
///////////////////////////////////////////////////////////////
#include "Flats.h"
#include "../../LCDcfg.h"
#if(MD_CSG2015)
#if(LCD_SHOW_MODE==LSM_CSG_LCT)
static int	EventType;
static void OnPaint(HPARA hPara,int nPage);
static void OnCreate(HPARA hPara);
static void ViewXlERC(int nPage);
static void ViewProgERC(int nPage);
static void ViewERD3(int nPage);
//static void ViewLosVolERC(int nPhrase,int nPage);
//static void ViewLosCurERC(int nPage);
//static void ViewOutPhrERC(int nPage);
static void ViewPowerCutERC(int nPage);
static void ViewClearERC(int nPage);
static void ViewTimingERC(int nPage);
static void ViewMeterOnERC(int nPage);
static void ViewMeterOpenERC(int nPage);
static void ViewDoorCloseERC(int nPage);
static void ViewAuthErrERC(int nPage);
static void VieNOERC(int nPage);
extern BOOL csgGetEventNo(WORD wType,DWORD * pNoBuf,BYTE *pbyCount);
extern void csgGetEventByNo(DWORD dwNo,TCsgEvent *pEvent);
extern WIN_STRUCT g_wsTxt[WS_TXT_SIZE+8];
TCsgEvent tmpEvent;
DWORD dwNoBuf[10]={0};
BYTE byEventNo;

void ViewEventRecord(HPARA hPara)
{
TWin *pWin = WinOpenOnDesk();
TDCCfg *p;

	CHECKPTR0(pWin);
	p=&pWin->iCfg;
	EventType = (int)(HPARA)hPara;
	p->fOnPaint = OnPaint;
//	p->fOnCreate = OnCreate;
	SetWinStruct( p,g_wsTxt, ArraySize(g_wsTxt), 1 );//1
	WinOnActive(pWin);
}

void OnPaint(HPARA hPara,int nPage)
{
int nInd = 0;
TTime time={0};
TSysCfg *pSys=&gSysCfg;
TAlmType *p=NULLP;
int nPhrase = 1;//相别
BYTE byEventType[12] ={0};

	SetLineInfo(FONT16,0);
	if( nPage == 0)
	{
		csgGetEventNo((WORD)EventType,dwNoBuf,&byEventNo);
	}
	if(byEventNo == 0)
	{
		SetPageMax( 1 );
		VieNOERC(0);
	}
	else
	{
//		SetPageMax(10);
//		csgGetEventByNo((DWORD)dwNoBuf[(BYTE)nPage],&tmpEvent);
		if(EventType == ERC_PROG)
		{
			csgGetEventByNo((DWORD)dwNoBuf[(BYTE)nPage/2],&tmpEvent);
			SetPageMax(byEventNo*2);
		}
		else
		{
			csgGetEventByNo((DWORD)dwNoBuf[(BYTE)nPage],&tmpEvent);
			SetPageMax(byEventNo);
		}
		switch(EventType)
		{
		case ERC_XL			: ViewXlERC(nPage+1);				break;//03
		case ERC_PROG		: ViewProgERC(nPage+1);				break;//01
		case ERC_POWER_CUT	: ViewPowerCutERC(nPage+1);			break;//0a
		case ERC_TIMING		: ViewTimingERC(nPage+1);				break;//10
		case ERC_AUTH_ERR	: ViewAuthErrERC(nPage+1);				break;//13
		case ERC_LOS_VOL_A	:
		case ERC_LOS_VOL_B	:
		case ERC_LOS_VOL_C	: //ViewLosVolERC( EventType, nPage+1);	break;//04-05-06
		case ERC_LOS_CUR_A	: 
		case ERC_LOS_CUR_B	: 
		case ERC_LOS_CUR_C	: //ViewLosCurERC( EventType, nPage+1);	break;//07-08-09
		case ERC_OUT_PHR_A	:
		case ERC_OUT_PHR_B	:
		case ERC_OUT_PHR_C	: //0dViewOutPhrERC( EventType, nPage+1);	break;//0b-0c-
		case ERC_CLEAR		: //ViewClearERC(nPage);				break;//0f
		case ERC_MP_ON		: //ViewMeterOnERC(nPage+1);				break;//11
		case ERC_MP_OPEN	: //ViewMeterOpenERC(nPage+1);			break;//12
		case ERC_DOOR_CLOSE	: ViewERD3(nPage+1);	break;//ViewDoorCloseERC(nPage+1);			break;//15
		default				: SetPageMax(1);VieNOERC(EventType);		break;
		}
	}
}
void OnCreate(HPARA hPara)
{

BYTE nCnt = 0;

	SetPageMax( 10 );	
}

/************************************************************************/
/* 无事件提示信息					                                    */
/************************************************************************/
void VieNOERC(int nPage)
{
int nIndex = 0;

	SetTxtStyle(0,PS_WIN_LEFT);
	DF_sprintf(g_wsTxt[nIndex++].szBuf," ");
	DF_sprintf(g_wsTxt[nIndex++].szBuf," ");
	DF_sprintf(g_wsTxt[nIndex++].szBuf," ");
	if(nPage == 0)
		DF_sprintf(g_wsTxt[nIndex++].szBuf,"    无此事件产生!");
	else
		DF_sprintf(g_wsTxt[nIndex++].szBuf,"  无E20100%X事件!",(BYTE)nPage);
}

/************************************************************************/
/* 查看最近10次最大需量清零事件信息                                     */
/************************************************************************/
void ViewXlERC(int nPage)
{
int nIndex = 0;
TTime Time;
//TCsgEvent tmpEvent;

	SetTxtStyle(0,PS_WIN_LEFT);
//	csgGetEventByNo((DWORD)dwNoBuf[(BYTE)nPage],&tmpEvent);
	Sec2Time(tmpEvent.dwTime,&Time);
	DF_sprintf(g_wsTxt[nIndex++].szBuf,"  需量清零记录列表");
	DF_sprintf(g_wsTxt[nIndex++].szBuf,"  手动需量清零事件");
	DF_sprintf(g_wsTxt[nIndex++].szBuf,"  ");
	DF_sprintf(g_wsTxt[nIndex++].szBuf,"序号:  %02d/%02d",nPage,byEventNo);
	DF_sprintf(g_wsTxt[nIndex++].szBuf,"MP  :  %04d",tmpEvent.wMPNo);
	DF_sprintf(g_wsTxt[nIndex++].szBuf,"发生时间:");
	DF_sprintf(g_wsTxt[nIndex++].szBuf,"%04d-%02d-%02d  %02d:%02d:%02d",Time.wYear,Time.Mon,Time.Day,Time.Hour,Time.Min,Time.Sec);	
}

/************************************************************************/
/* 查看最近10次编程事件信息                                             */
/************************************************************************/
void ViewProgERC(int nPage)
{//结构体未明确
int nIndex = 0;
BYTE byI;
TTime Time ={0};
DWORD dwCode;

	//todo 读取数据
	SetTxtStyle(0,PS_WIN_LEFT);
	Sec2Time(tmpEvent.ERD.ERD1.dwTime,&Time);
	if(nPage%2 == 1)
	{
		DF_sprintf(g_wsTxt[nIndex++].szBuf," 发生时间:");
		DF_sprintf(g_wsTxt[nIndex++].szBuf," %04d-%02d-%02d %02d:%02d:%02d",Time.wYear,Time.Mon,Time.Day,Time.Hour,Time.Min,Time.Sec);	
		DF_sprintf(g_wsTxt[nIndex++].szBuf," 序号: %02d/%02d MP:%04d",(nPage+1)/2,byEventNo,tmpEvent.wMPNo);
		for(byI=0;byI<(tmpEvent.ERD.ERD1.byDINum>=4?4:tmpEvent.ERD.ERD1.byDINum);byI++)
		{	
			dwCode = tmpEvent.ERD.ERD1.dwDI[byI];
			if(dwCode)
			{
				DF_sprintf(g_wsTxt[nIndex++].szBuf,"  %d. %08x",byI+1,dwCode);
			}
			else
				DF_sprintf(g_wsTxt[nIndex++].szBuf,"  %d. --------",byI+1);
		}
		for(;byI<4;byI++)
		{
			DF_sprintf(g_wsTxt[nIndex++].szBuf,"  %d. --------",byI+1);
		}
	}
	if(nPage%2 == 0)
	{
		for(byI=4;byI<(tmpEvent.ERD.ERD1.byDINum>=10?10:tmpEvent.ERD.ERD1.byDINum);byI++)
		{
			dwCode = tmpEvent.ERD.ERD1.dwDI[byI];
			if(dwCode)
			{
				DF_sprintf(g_wsTxt[nIndex++].szBuf,"  %d. %08x",byI+1,dwCode);
			}
			else
				DF_sprintf(g_wsTxt[nIndex++].szBuf,"  %d. --------",byI+1);

		}
		for(;byI<10;byI++)
		{
			DF_sprintf(g_wsTxt[nIndex++].szBuf,"  %d. --------",byI+1);
		}
	}

}

/************************************************************************/
/* 查看最近10次失压、失流、断流事件信息                                             */
/************************************************************************/
void ViewERD3(int nPage)
{
int nIndex = 0;
TTime Time;

	SetTxtStyle(0,PS_WIN_LEFT);
	DF_sprintf(g_wsTxt[nIndex++].szBuf,"序号: %02d/%02d MP:%04d",nPage,byEventNo,tmpEvent.wMPNo);
	Sec2Time(tmpEvent.ERD.ERD3.dwSTime,&Time);
	DF_sprintf(g_wsTxt[nIndex++].szBuf,"起:%02d-%02d-%02d %02d:%02d:%02d",Time.wYear%2000,Time.Mon,Time.Day,Time.Hour,Time.Min,Time.Sec);
	if((tmpEvent.ERD.ERD3.dwETime != 0xFFFFFFFF)&&(tmpEvent.ERD.ERD3.dwETime != 0))
	{
		Sec2Time(tmpEvent.ERD.ERD3.dwETime,&Time);
		DF_sprintf(g_wsTxt[nIndex++].szBuf,"止:%02d-%02d-%02d %02d:%02d:%02d",Time.wYear%2000,Time.Mon,Time.Day,Time.Hour,Time.Min,Time.Sec);
		DF_sprintf(g_wsTxt[nIndex++].szBuf,"正有增 : %6d.%02d",tmpEvent.ERD.ERD3.DD[0]/1000,(tmpEvent.ERD.ERD3.DD[0]/10)%100 );
		DF_sprintf(g_wsTxt[nIndex++].szBuf,"反有增 : %6d.%02d",tmpEvent.ERD.ERD3.DD[1]/1000,(tmpEvent.ERD.ERD3.DD[1]/10)%100);
		DF_sprintf(g_wsTxt[nIndex++].szBuf,"组合1增: %6d.%02d",tmpEvent.ERD.ERD3.DD[2]/1000,(tmpEvent.ERD.ERD3.DD[2]/10)%100 );
		DF_sprintf(g_wsTxt[nIndex++].szBuf,"组合2增: %6d.%02d",tmpEvent.ERD.ERD3.DD[3]/1000,(tmpEvent.ERD.ERD3.DD[3]/10)%100 );
	}
	else
	{
		DF_sprintf(g_wsTxt[nIndex++].szBuf,"止:xx-xx-xx xx:xx:xx");
		DF_sprintf(g_wsTxt[nIndex++].szBuf,"正有增 : ------.--");
		DF_sprintf(g_wsTxt[nIndex++].szBuf,"反有增 : ------.--");
		DF_sprintf(g_wsTxt[nIndex++].szBuf,"组合1增: ------.--");
		DF_sprintf(g_wsTxt[nIndex++].szBuf,"组合2增: ------.--");
	}
}

/************************************************************************/
/* 查看最近10次失压事件信息                                             */
/************************************************************************/
/*void ViewLosVolERC(int nPhrase,int nPage)
{
int nIndex = 0;
TTime Time;

	SetTxtStyle(0,PS_WIN_LEFT);
	DF_sprintf(g_wsTxt[nIndex++].szBuf,"序号: %02d   个数:%03d",nPage,byEventNo);
	Sec2Time(tmpEvent.ERD.ERD3.dwSTime,&Time);
	DF_sprintf(g_wsTxt[nIndex++].szBuf,"开:%02d-%02d-%02d %02d:%02d:%02d",Time.wYear,Time.Mon,Time.Day,Time.Hour,Time.Min,Time.Sec);
	Sec2Time(tmpEvent.ERD.ERD3.dwETime,&Time);
	DF_sprintf(g_wsTxt[nIndex++].szBuf,"结:%02d-%02d-%02d %02d:%02d:%02d",Time.wYear,Time.Mon,Time.Day,Time.Hour,Time.Min,Time.Sec);
	DF_sprintf(g_wsTxt[nIndex++].szBuf,"正有增 : %05d",tmpEvent.ERD.ERD3.DD[0]);
	DF_sprintf(g_wsTxt[nIndex++].szBuf,"反有增 : %05d",tmpEvent.ERD.ERD3.DD[1]);
	DF_sprintf(g_wsTxt[nIndex++].szBuf,"组合1增: %05d",tmpEvent.ERD.ERD3.DD[2]);
	DF_sprintf(g_wsTxt[nIndex++].szBuf,"组合2增: %05d",tmpEvent.ERD.ERD3.DD[3]);
}*/

/************************************************************************/
/* 查看最近10次失流事件信息                                             */
/************************************************************************/
/*void ViewLosCurERC(int nPhrase,int nPage)
{
int nIndex = 0;
TTime Time;

	SetTxtStyle(0,PS_WIN_LEFT);
	DF_sprintf(g_wsTxt[nIndex++].szBuf,"序号: %02d   个数:%03d",nPage,byEventNo);
	Sec2Time(tmpEvent.ERD.ERD3.dwSTime,&Time);
	DF_sprintf(g_wsTxt[nIndex++].szBuf,"开:%02d-%02d-%02d %02d:%02d:%02d",Time.wYear,Time.Mon,Time.Day,Time.Hour,Time.Min,Time.Sec);
	Sec2Time(tmpEvent.ERD.ERD3.dwETime,&Time);
	DF_sprintf(g_wsTxt[nIndex++].szBuf,"结:%02d-%02d-%02d %02d:%02d:%02d",Time.wYear,Time.Mon,Time.Day,Time.Hour,Time.Min,Time.Sec);
	DF_sprintf(g_wsTxt[nIndex++].szBuf,"正有增 : %05d-%d",tmpEvent.ERD.ERD3.DD[0],tmpEvent.ERD.ERD3.DD[0]%10);
	DF_sprintf(g_wsTxt[nIndex++].szBuf,"反有增 : %05d-%d",tmpEvent.ERD.ERD3.DD[1],tmpEvent.ERD.ERD3.DD[1]%10);
	DF_sprintf(g_wsTxt[nIndex++].szBuf,"组合1增: %05d-%d",tmpEvent.ERD.ERD3.DD[2],tmpEvent.ERD.ERD3.DD[2]%10);
	DF_sprintf(g_wsTxt[nIndex++].szBuf,"组合2增: %05d-%d",tmpEvent.ERD.ERD3.DD[3],tmpEvent.ERD.ERD3.DD[3]%10);
}*/


/************************************************************************/
/* 查看最近10次断相事件信息                                             */
/************************************************************************/
/*void ViewOutPhrERC(int nPhrase,int nPage)
{
int nIndex = 0;
	//todo 读取数据
	SetTxtStyle(0,PS_WIN_LEFT);
	DF_sprintf(g_wsTxt[nIndex++].szBuf,"序号: %02d   个数:%03d",nPage,nPage);
	DF_sprintf(g_wsTxt[nIndex++].szBuf,"开:%02d-%02d-%02d %02d:%02d:%02d",nPage,nPage);
	DF_sprintf(g_wsTxt[nIndex++].szBuf,"结:%02d-%02d-%02d %02d:%02d:%02d",nPage,nPage);
	DF_sprintf(g_wsTxt[nIndex++].szBuf,"正有增 : %05d-%d",nPage,nPage%10);
	DF_sprintf(g_wsTxt[nIndex++].szBuf,"反有增 : %05d-%d",nPage,nPage%10);
	DF_sprintf(g_wsTxt[nIndex++].szBuf,"组合1增: %05d-%d",nPage,nPage%10);
	DF_sprintf(g_wsTxt[nIndex++].szBuf,"组合2增: %05d-%d",nPage,nPage%10);
}*/


/************************************************************************/
/* 查看最近10次掉电/上电事件信息                                        */
/************************************************************************/
void ViewPowerCutERC(int nPage)
{//OK
int nIndex = 0;
TTime Time;

	SetTxtStyle(0,PS_WIN_LEFT);
	DF_sprintf(g_wsTxt[nIndex++].szBuf," 掉电/上电记录列表");
	DF_sprintf(g_wsTxt[nIndex++].szBuf,"   ");
	DF_sprintf(g_wsTxt[nIndex++].szBuf," 序   号: %02d/%02d",nPage,byEventNo);
	DF_sprintf(g_wsTxt[nIndex++].szBuf," 停电时间:");
	Sec2Time(tmpEvent.ERD.ERD4.dwStopTime,&Time);
	DF_sprintf(g_wsTxt[nIndex++].szBuf," %04d-%02d-%02d %02d:%02d:%02d",Time.wYear,Time.Mon,Time.Day,Time.Hour,Time.Min,Time.Sec);
	DF_sprintf(g_wsTxt[nIndex++].szBuf," 上电时间:");
	if((tmpEvent.ERD.ERD4.dwUpTime != 0xFFFFFFFF)&&(tmpEvent.ERD.ERD3.dwETime != 0))
	{
		Sec2Time(tmpEvent.ERD.ERD4.dwUpTime,&Time);
		DF_sprintf(g_wsTxt[nIndex++].szBuf," %04d-%02d-%02d %02d:%02d:%02d",Time.wYear,Time.Mon,Time.Day,Time.Hour,Time.Min,Time.Sec);
	}
	else
		DF_sprintf(g_wsTxt[nIndex++].szBuf," xxxx-xx-xx xx:xx:xx");
}

/************************************************************************/
/* 查看最近10次清零事件信息                                             */
/************************************************************************/
void ViewClearERC(int nPage)
{
int nIndex = 0;
	SetTxtStyle(0,PS_WIN_LEFT);
	DF_sprintf(g_wsTxt[nIndex++].szBuf," 清零记录列表");
	DF_sprintf(g_wsTxt[nIndex++].szBuf,"   ");
	DF_sprintf(g_wsTxt[nIndex++].szBuf," 序号: %02d/%02d MP:%04d",nPage,byEventNo,tmpEvent.wMPNo);
	DF_sprintf(g_wsTxt[nIndex++].szBuf," 时间:");
	DF_sprintf(g_wsTxt[nIndex++].szBuf," %04d-%02d-%02d %02d:%02d:%02d",nPage,nPage,nPage,nPage,nPage,nPage);
}

/************************************************************************/
/* 查看最近10次校时事件信息                                             */
/************************************************************************/
void ViewTimingERC(int nPage)
{
int nIndex = 0;
TTime Time;
	SetTxtStyle(0,PS_WIN_LEFT);
	DF_sprintf(g_wsTxt[nIndex++].szBuf,"   校时记录列表");
	DF_sprintf(g_wsTxt[nIndex++].szBuf,"   ");
	DF_sprintf(g_wsTxt[nIndex++].szBuf," 序号: %02d/%02d MP:%04d",nPage,byEventNo,tmpEvent.wMPNo);
	DF_sprintf(g_wsTxt[nIndex++].szBuf," 时间:");
	Sec2Time(tmpEvent.ERD.ERD9.dwTime,&Time);
	DF_sprintf(g_wsTxt[nIndex++].szBuf," %04d-%02d-%02d %02d:%02d:%02d",Time.wYear,Time.Mon,Time.Day,Time.Hour,Time.Min,Time.Sec);
	if (tmpEvent.ERD.ERD9.DD[0] == 0xFFFFFFFF)
	{
		DF_sprintf(g_wsTxt[nIndex++].szBuf," 正有:-----.--");
	}
	else
	{
		DF_sprintf(g_wsTxt[nIndex++].szBuf," 正有:%05d.%02d",tmpEvent.ERD.ERD9.DD[0]/1000,(tmpEvent.ERD.ERD9.DD[0]/10)%100);
	}
	if (tmpEvent.ERD.ERD9.DD[1] == 0xFFFFFFFF)
	{
		DF_sprintf(g_wsTxt[nIndex++].szBuf," 反有:-----.--");
	}
	else
	{
		DF_sprintf(g_wsTxt[nIndex++].szBuf," 反有:%05d.%02d",tmpEvent.ERD.ERD9.DD[1]/1000,(tmpEvent.ERD.ERD9.DD[1]/10)%100);
	}
	
}

/************************************************************************/
/* 查看最近10次表端钮盒开启事件信息                                     */
/************************************************************************/
void ViewMeterOnERC(int nPage)
{
int nIndex = 0;
	SetTxtStyle(0,PS_WIN_LEFT);
	DF_sprintf(g_wsTxt[nIndex++].szBuf,"表端钮盖开启记录列表");
	DF_sprintf(g_wsTxt[nIndex++].szBuf,"   ");
	DF_sprintf(g_wsTxt[nIndex++].szBuf," 序号: %02d",nPage);
	DF_sprintf(g_wsTxt[nIndex++].szBuf," 时间:");
	DF_sprintf(g_wsTxt[nIndex++].szBuf," %04d-%02d-%02d %02d:%02d:%02d",nPage,nPage,nPage,nPage,nPage,nPage);
	
}

/************************************************************************/
/* 查看最近10次表盖开启事件信息                                         */
/************************************************************************/
void ViewMeterOpenERC(int nPage)
{
int nIndex = 0;
	SetTxtStyle(0,PS_WIN_LEFT);
	DF_sprintf(g_wsTxt[nIndex++].szBuf," 表盖开启记录列表");
	DF_sprintf(g_wsTxt[nIndex++].szBuf,"   ");
	DF_sprintf(g_wsTxt[nIndex++].szBuf," 序号: %02d",nPage);
	DF_sprintf(g_wsTxt[nIndex++].szBuf," 时间:");
	DF_sprintf(g_wsTxt[nIndex++].szBuf," %04d-%02d-%02d %02d:%02d:%02d",nPage,nPage,nPage,nPage,nPage,nPage);	
}

/************************************************************************/
/* 查看最近10次箱门关闭事件信息                                         */
/************************************************************************/
void ViewDoorCloseERC(int nPage)
{
int nIndex = 0;
	SetTxtStyle(0,PS_WIN_LEFT);
	DF_sprintf(g_wsTxt[nIndex++].szBuf," 箱门开启记录列表");
	DF_sprintf(g_wsTxt[nIndex++].szBuf,"   ");
	DF_sprintf(g_wsTxt[nIndex++].szBuf," 序号: %02d",nPage);
	DF_sprintf(g_wsTxt[nIndex++].szBuf," 时间:");
	DF_sprintf(g_wsTxt[nIndex++].szBuf," %04d-%02d-%02d %02d:%02d:%02d",nPage,nPage,nPage,nPage,nPage,nPage);	
}

/************************************************************************/
/* 查看最近10次消息认证错误事件信息                                     */
/************************************************************************/
void ViewAuthErrERC(int nPage)
{
int nIndex = 0;
TTime Time;
	SetTxtStyle(0,PS_WIN_LEFT);
	DF_sprintf(g_wsTxt[nIndex++].szBuf,"消息认证错误记录列表");
	DF_sprintf(g_wsTxt[nIndex++].szBuf,"   ");
	DF_sprintf(g_wsTxt[nIndex++].szBuf," 序号: %02d/%02d",nPage,byEventNo);
	DF_sprintf(g_wsTxt[nIndex++].szBuf," 时间:");
	Sec2Time(tmpEvent.dwTime,&Time);
	DF_sprintf(g_wsTxt[nIndex++].szBuf," %04d-%02d-%02d %02d:%02d:%02d",Time.wYear,Time.Min,Time.Day,Time.Hour,Time.Min,Time.Sec);
	DF_sprintf(g_wsTxt[nIndex++].szBuf," PW	 :%s",tmpEvent.ERD.ERD7.szPswd);
	DF_sprintf(g_wsTxt[nIndex++].szBuf," MSA :%03d",tmpEvent.ERD.ERD7.byMAddr);
}

#endif
#endif//#if(LCD_SHOW_MODE==LSM_CSG_CON)