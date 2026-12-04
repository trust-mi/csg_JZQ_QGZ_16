///////////////////////////////////////////////////////////////
//	文 件 名 : Std_DeskTop_160X160.c
//	文件功能 :
//	作    者 : Administrator
//	创建时间 : 2014年6月12日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 :
//	历史记录 : 
//	2014.6.11 zhj	状态条“正在抄表”改为判断载波端口
//					按湖北用户要求标题栏G标志改为上线前闪烁
//	2014.6.21 zhj	按河南用户要求增加时钟电池欠压的提示
///////////////////////////////////////////////////////////////
#include "Flats.h"
#include "string.h"
#if(LCD_SHOW_MODE==LSM_STD)
#include "../../GB2008/GB2008DataDef.h"

#if(CYCLE_DISP)
extern void CycleDisp(BOOL bDisp);
extern BOOL ReadLcdCfg(void);
#endif
extern void OpenMainMenu(void);
extern HPARA GetWork(void);
extern BYTE GetGBEventNum(BYTE byType);
extern void USBFunc(HPARA hUser);
BOOL Open_DeskTop(void);

extern FV_V fWinFreshTitle;
extern TWin *pWinDeskTop;
extern BOOL bLocalWriteEnable;//仿真使用
extern WORD g_LCDMPNo;
extern BOOL	EnablePopWin;
extern WORD gWPortStat;  
extern DWORD dwLastKeyTime,gdwR485CJTime,gdwPlcCJTime; //zhj 2014.6.11
BYTE gbyPassOK =0;	//0-未通过密码校验；1-普通用户；2-高级用户；3-厂家用户
static void OnPaint(HPARA hPara,int nPage);
static void OnKey(HPARA hPara,DWORD dwKey);
static char szTitle[50];
static void FreshTitle(void);
static void OnTimeOut(HPARA hPara);
char szMainStatus[60]={0};	//主状态栏

#define	EV_VIP		1	//重要事件
#define	EV_COMMON	2	//一般事件

BOOL Open_DeskTop(void)
{
TWin *pWin;
TDCCfg *p;

	pWin=WinOpen();
	if(NULL==pWin)
		return FALSE;
	pWinDeskTop = pWin;
	DF_sprintf(szTitle,"V%02X.%02X", (MVER_SOFTWARE>>8)&0xFF,(MVER_SOFTWARE)&0xFF));
	p=&pWin->iCfg;
	p->fOnTimeOut	= StdTimeOut;
	p->fOnKey		= OnKey;
	p->fOnPaint		= OnPaint;
	pWin->ipszTitle = szTitle;
#if (CYCLE_DISP)
	ReadLcdCfg();
#endif
	fWinFreshTitle = FreshTitle;
	WinOnActive(pWin);
	return TRUE;
}

void OnPaint(HPARA hPara,int nPage)
{
char buf[50];
TTime Time;
static BOOL bUsbOld=FALSE;

	if( (gWPortStat&BIT7) != bUsbOld )  //检测U盘
	{
		bUsbOld = (gWPortStat&BIT7) ;
		if(bUsbOld && (gdwRunCount>20000))
		{
			ClearWin();
			USBFunc(0);
			return;
		}
	}
	SetCanAutoClose(FALSE);	
	TxtOutEx(3,PS_WIN_CENT, "低压集抄集中器",FONT16);
	GetTime(&Time);
	DF_sprintf(buf,"%4d-%02d-%02d",Time.wYear,Time.Mon,Time.Day);
	TxtOutEx(8,PS_WIN_CENT,buf,FONT16);
	DF_sprintf(buf,"%02d:%02d:%02d", Time.Hour, Time.Min,Time.Sec);
	TxtOutEx(10,PS_WIN_CENT,buf,FONT16);
}

void OnKey(HPARA hPara,DWORD dwKey)
{
	SetCanAutoClose(TRUE);
	switch(dwKey)
	{
	case KEY_ENT:
		gbyPassOK=0;
		OpenMainMenu();
		return;
	default:
#if(CYCLE_DISP)
		CycleDisp(FALSE);
#endif
		return;
	}
	WinOnPaint();
}

static void FreshMainStatusBar(void)
{//刷新状态条
	memset(szMainStatus,0,sizeof(szMainStatus));
	if(Var.byLinkStat)
	{//网络已连接
		if((DWORD)(gdwRunCount-gdwPlcCJTime) < 10000) //zhj 2014.6.11 改为判断载波抄表状态
		{
			strcpy(szMainStatus,"终端正在抄表...");
		}
		else
		{
			if(Var.byLinkStat & BIT0)
			{//GPRS登录
				if(Var.byCardStatus == AT_MT_STS_ToM)
				{
					if(Var.byLogStat & BIT0)
						strcpy(szMainStatus,"登录主IP!");
					else
						strcpy(szMainStatus,"登录主IP...");
				}
				else 
				{
					if(Var.byLogStat & BIT0)
						strcpy(szMainStatus,"登录备IP!");
					else
						strcpy(szMainStatus,"登录备IP...");
				}	
			}
			else //.if(Var.byLinkStat & BIT1)
			{//网络登录
				if(Var.byNetStatus == AT_MT_STS_ToM)
				{
					if(Var.byLogStat & BIT1)
						strcpy(szMainStatus,"登录主IP!");
					else
						strcpy(szMainStatus,"登录主IP...");
				}
				else 
				{
					if(Var.byLogStat & BIT1)
						strcpy(szMainStatus,"登录备IP!");
					else
						strcpy(szMainStatus,"登录备IP...");
				}
			}			
		}
	}
	else
	{
		switch(Var.byCardStatus)
		{
		case AT_STS_POWEROFF: strcpy(szMainStatus,"连接失败..."); break;
		case AT_STS_POWERON : strcpy(szMainStatus,"重新连接..."); break;
		case AT_STS_MT_ON   : strcpy(szMainStatus,"模块开机..."); break;
		case AT_STS_MT_SIM	: strcpy(szMainStatus,"检查SIM卡...");	break;
		case AT_STS_MT_SIGAL: strcpy(szMainStatus,"搜索信号...");	break;
		case AT_STS_MT_CREG : strcpy(szMainStatus,"网络注册...");		break;
		case AT_STS_MT_APN	: strcpy(szMainStatus,"配置连接参数...");	break;
		case AT_STS_MT_NETACT:strcpy(szMainStatus,"分配动态IP...");		break;
		case AT_STS_MT_READY: strcpy(szMainStatus,"模块就绪");		break;
		default: //检查485抄表状态
			//.strcpy(szMainStatus,"模块识别...");
			break;
		}
	}
	if(!IsNullBuf(szMainStatus,sizeof(szMainStatus))) //zhj 2014.9.11
		SetStatus(0,PS_WIN_LEFT,szMainStatus);
}

///////////////////////////////////////////////////////////////
//	函 数 名 : FreshTitle
//	函数功能 : 刷新标题栏 同时刷新状态栏
//	处理过程 : 
//	备    注 : 
//	作    者 : 王加友
//	时    间 : 2009年10月26日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void FreshTitle(void)
{
static int nShowFreq=0;
BYTE byERC,Buf[30];
TTime Time;

//仿真时显示所有标志
#if(MOS_MSVC)
	Var.byModuleSignal	= 31;
	Var.byLogStat = 2;
	Var.byLinkStat = 2;
	Var.wModuleType = MW(MT_AT,AT_GPRS);
#endif
  	memset(szTitle,0,sizeof(szTitle));
	if(HIBYTE(Var.wModuleType) == MT_AT)
	{//支持AT命令集
		if(Var.byLogStat & BIT1)
		{//网络连接口上线
			strcpy(szTitle,"\4d");
			strcat(szTitle,"\5d");
		}
		else
		{
			strcpy(szTitle,"\1q");//\2y
			if((LOBYTE(Var.wModuleType) == AT_GPRS)
				||(LOBYTE(Var.wModuleType) == AT_CDMA))
			{//获得GPRS或CDMA信号强度值		
				if((Var.byModuleSignal < 8)||(Var.byModuleSignal > 31 ))
					strcat(szTitle,"\\|\1q");
				else if(Var.byModuleSignal < 11 )
					strcat(szTitle,"\\|\1r");
				else if(Var.byModuleSignal < 14 )
					strcat(szTitle,"\\|\1s");
				else if(Var.byModuleSignal < 17 )
					strcat(szTitle,"\\|\1t");
				else
					strcat(szTitle,"\\|\1u");
			}
			if((LOBYTE(Var.wModuleType) == AT_GPRS)
				||(LOBYTE(Var.wModuleType) == AT_CDMA)||(LOBYTE(Var.wModuleType) == AT_PSTN))
			{
				if(LOBYTE(Var.wModuleType) == AT_GPRS)
				{
					if((Var.byLogStat&BIT0) || (gSysTime.Sec%2)) //zhj 2014.6.11 上线前闪烁
						strcat(szTitle,"\2j");//G
					else
						strcat(szTitle,"  ");
				}
				else if(LOBYTE(Var.wModuleType) == AT_CDMA)
				{
					if((Var.byLogStat&BIT0) || (gSysTime.Sec%2)) //zhj 2014.6.11 上线前闪烁
						strcat(szTitle,"\2k");//C
					else
						strcat(szTitle,"  ");
				}
				else if(LOBYTE(Var.wModuleType) == AT_PSTN)
				{
					strcat(szTitle,"\3s");//L	
				}
				else
					strcat(szTitle,"  ");
			}
		}
	}
	else if(HIBYTE(Var.wModuleType) == MT_NOAT)
	{//网络模块
		if (Var.byLogStat & BIT1)
			strcpy(szTitle,"\4d");			
		else//网络连接标识
			strcpy(szTitle,"  ");
		strcat(szTitle,"\5d");
	}
	else
	{//未连接
		strcpy(szTitle,"  ");
	}
	strcat(szTitle," ");
#if(MD_GB2008)	
	ReadLastEvent(&byERC,&Time);
	if(byERC)
	{
		if(0==((nShowFreq/2)%2))
		{
			strcat(szTitle,"\2x");
		}
		else
		{
			DF_sprintf(Buf,"%02d",ERC_VALUE(byERC));
			strcat(szTitle,Buf);
		}
	}
	else
	{
		strcat(szTitle,"  ");
	}

    //5.测量点号
	if(g_LCDMPNo != 0)
	{
		DF_sprintf(Buf,"%04d",g_LCDMPNo);
		strcat(szTitle,"|");
		strcat(szTitle,Buf);
		strcat(szTitle,"|");
	}
	else
	{
		strcat(szTitle,"　");
	}
#endif
	SetTitleEx(0,0,szTitle, pWinDeskTop);
	FreshMainStatusBar();
	++nShowFreq;
}
#endif
