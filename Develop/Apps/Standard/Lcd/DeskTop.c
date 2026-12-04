///////////////////////////////////////////////////////////////
//	文 件 名 : DeskTop.c 
//	文件功能 : 桌面
//	作    者 : 孙宏伟
//	创建时间 : 2015年02月05日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 :
//	历史记录 : 
///////////////////////////////////////////////////////////////
#include "Flats.h"
#if(MD_CSG2015)
#include "string.h"
BOOL Open_DeskTop(void);
static void OnPaint(HPARA hPara,int nPage);
static void OnKey(HPARA hPara,DWORD dwKey);
static void FreshTitle(void);
static void OnTimeOut(HPARA hPara);
extern void OpenMainMenu(void);
extern DWORD csgGetAlmNum(WORD wType,TTime *pSTime,TTime *pETime);
extern BYTE ReadAlmInfo(void);
extern DWORD csgAllAlmCnt(void);
extern void USBFunc(HPARA hUser);
extern FV_V fWinFreshTitle;
extern TWin *pWinDeskTop;
extern WORD g_LCDMPNo;
extern WORD gWPortStat;  
extern DWORD gdwPlcCJTime; 
extern BOOL bLocalWriteEnable;

static char szTitle[50];
static char szMainStatus[60]={0};	//主状态栏

char szTxt[WS_TXT_SIZE][31];
BYTE byLineShow=0;
BYTE gbyPassOK =0;	//0-未通过密码校验；1-普通用户；2-高级用户；3-厂家用户

const WIN_STRUCT g_wsTxt[WS_TXT_SIZE+8] = //因此结构共用，故修改时注意TXT结构大小
{
	{CT_TXT, 0|PS_ROW_CENT, PS_WIN_CENT,0, NULL, NULL, NULL, szTxt[0], 31},
	{CT_TXT, 2|PS_ROW_CENT, PS_WIN_CENT,0, NULL, NULL, NULL, szTxt[1], 31},
	{CT_TXT, 4|PS_ROW_CENT, PS_WIN_CENT,0, NULL, NULL, NULL, szTxt[2], 31},
	{CT_TXT, 6|PS_ROW_CENT, PS_WIN_CENT,0, NULL, NULL, NULL, szTxt[3], 31},
	{CT_TXT, 8|PS_ROW_CENT, PS_WIN_CENT,0, NULL, NULL, NULL, szTxt[4], 31},
	{CT_TXT, 10|PS_ROW_CENT,PS_WIN_CENT,0, NULL, NULL, NULL, szTxt[5], 31},
	{CT_TXT, 12|PS_ROW_CENT,PS_WIN_CENT,0, NULL, NULL, NULL, szTxt[6], 31},
	{CT_COL, 2,5,1,NULL,&byLineShow,NULL,NULL,6*16},
	{CT_COL, 2,12,1,NULL,&byLineShow,NULL,NULL,6*16},
	{CT_ROW, 2,0,1,NULL,&byLineShow,NULL,NULL,MLCD_WIDTH},
	{CT_ROW, 4,0,1,NULL,&byLineShow,NULL,NULL,MLCD_WIDTH},
	{CT_ROW, 6,0,1,NULL,&byLineShow,NULL,NULL,MLCD_WIDTH},
	{CT_ROW, 8,0,1,NULL,&byLineShow,NULL,NULL,MLCD_WIDTH},
	{CT_ROW, 10,0,1,NULL,&byLineShow,NULL,NULL,MLCD_WIDTH},
	{CT_ROW, 12,0,1,NULL,&byLineShow,NULL,NULL,MLCD_WIDTH}
};

BOOL Open_DeskTop(void)
{
TWin *pWin;
TDCCfg *p;

	pWin=WinOpen();
	if(NULL==pWin)
		return FALSE;
	pWinDeskTop = pWin;
	DF_sprintf(szTitle,"V%02X.%02X", (MVER_SOFTWARE>>8)&0xFF,(MVER_SOFTWARE)&0xFF);
	p=&pWin->iCfg;
	p->fOnTimeOut	= StdTimeOut;
	p->fOnKey		= OnKey;
	p->fOnPaint		= OnPaint;
	pWin->ipszTitle = szTitle;
	fWinFreshTitle = FreshTitle;
	WinOnActive(pWin);
	return TRUE;
}

void OnPaint(HPARA hPara,int nPage)
{
char buf[50];
TTime Time;
	SetCanAutoClose(FALSE);	
	memset(buf,0,sizeof(buf));
	TxtOutEx(3,PS_WIN_CENT, "中国南方电网公司",FONT16);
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
			strcat(szMainStatus,"终端正在抄表...");
		}
		else
		{//登录状态
			if(Var.byLogStat & BIT0)
			{
				if(Var.byCardStatus == AT_MT_STS_ToM)
					strcat(szMainStatus,"登录主IP!");
				else if(Var.byCardStatus == AT_MT_STS_ToB)
					strcat(szMainStatus,"登录备1IP!");
				else if(Var.byCardStatus == AT_MT_STS_ToB2)
					strcat(szMainStatus,"登录备2IP!");
			}
			else if(Var.byLogStat & BIT1)
			{//网络
				if(Var.byNetStatus == AT_MT_STS_ToM)
					strcat(szMainStatus,"登录主IP!");
				else if(Var.byNetStatus == AT_MT_STS_ToB)
					strcat(szMainStatus,"登录备1IP!");	
				else if(Var.byNetStatus == AT_MT_STS_ToB2)
					strcat(szMainStatus,"登录备2IP!");
			}
			else if(Var.byLinkStat & BIT0)
			{
				if(Var.byCardStatus == AT_MT_STS_ToM)
					strcat(szMainStatus,"登录主IP...");
				else if(Var.byCardStatus == AT_MT_STS_ToB)
					strcat(szMainStatus,"登录备1IP...");
				else if(Var.byCardStatus == AT_MT_STS_ToB2)
					strcat(szMainStatus,"登录备2IP...");
			}
			else if(Var.byLinkStat & BIT1)
			{//网络
				if(Var.byNetStatus == AT_MT_STS_ToM)
					strcat(szMainStatus,"登录主IP...");
				else if(Var.byNetStatus == AT_MT_STS_ToB)
					strcat(szMainStatus,"登录备1IP...");	
				else if(Var.byNetStatus == AT_MT_STS_ToB2)
					strcat(szMainStatus,"登录备2IP...");	
			}
		}
	}
	else
	{
		switch(Var.byCardStatus)
		{
		case AT_STS_MT_CHECK	: strcat(szMainStatus,"模块识别...");		break;
		case AT_STS_POWEROFF	: strcat(szMainStatus,"模块重联...");		break;
		case AT_STS_POWERON		: strcat(szMainStatus,"重联开始...");		break;
		case AT_STS_MT_ON		: strcat(szMainStatus,"模块开机...");		break;
		case AT_STS_MT_SIM		: strcat(szMainStatus,"查询SIM卡...");		break;
		case AT_STS_MT_SIGAL	: strcat(szMainStatus,"检查信号强度...");	break;
		case AT_STS_MT_CREG		: strcat(szMainStatus,"网络注册...");		break;
		case AT_STS_MT_MODLE	: strcat(szMainStatus,"查询当前模式...");	break;
		case AT_STS_MT_APN		: strcat(szMainStatus,"配置连接参数...");	break;
		case AT_STS_MT_NETACT	: strcat(szMainStatus,"动态IP分配...");		break;
		case AT_STS_MT_READY	: strcat(szMainStatus,"模块就绪...");		break;
		case AT_MT_STS_ToM		: strcat(szMainStatus,"登录主IP...");		break;
		case AT_MT_STS_ToB		: strcat(szMainStatus,"登录备1IP...");		break;
		case AT_MT_STS_ToB2		: strcat(szMainStatus,"登录备2IP...");		break;
		case AT_MT_WAIT_ToNEXT	: strcat(szMainStatus,"下次拨号等待中...");	break;
		case WIFI_NAME_PWD		: strcat(szMainStatus,"配置用名和密码...");	break;
		case WIFI_STA			: strcat(szMainStatus,"配置模块类别...");	break;
		case WIFI_Z				: strcat(szMainStatus,"等待参数生效...");	break;
		case WIFI_A				: strcat(szMainStatus,"查询模块状态...");	break;
		case WIFI_NO_NAME		: strcat(szMainStatus,"无效WIFI!!!");		break;
		default					:
			DF_sprintf(szMainStatus,"未知[%d]...",Var.byCardStatus);			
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
DWORD dwAlmCnt=0;
//.BYTE byERC,;
//.TTime Time;
BYTE Buf[30];
char Buf1[4];

//仿真时显示所有标志
#if(MOS_MSVC)
	Var.byModuleSignal	= 31;
//	Var.byLogStat = 2;
//	Var.byLinkStat = 2;
	Var.wModuleType = MW(MT_AT,AT_CDMA);
	Var.byGPRSMode = 3;
	Var.byCardStatus = AT_MT_WAIT_ToNEXT;
#endif
  	memset(szTitle,0,sizeof(szTitle));
	if((HIBYTE(Var.wModuleType) == MT_AT)
//#if(FUNC_WIFI)
		||(HIBYTE(Var.wModuleType) == MT_WIFI)
//#endif
		)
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
				||(LOBYTE(Var.wModuleType) == AT_CDMA)
				||(LOBYTE(Var.wModuleType) == AT_WIFI))
			{//获得GPRS或CDMA信号强度值	
//#if(FUNC_WIFI)
				if((LOBYTE(Var.wModuleType) == AT_WIFI))
				{
					if((Var.byModuleSignal < 20) || (Var.byModuleSignal>100))
						strcat(szTitle,"\\|\1q");
					else if(Var.byModuleSignal < 40 )
						strcat(szTitle,"\\|\1r");
					else if(Var.byModuleSignal < 60 )
						strcat(szTitle,"\\|\1s");
					else if(Var.byModuleSignal < 80 )
						strcat(szTitle,"\\|\1t");
					else
						strcat(szTitle,"\\|\1u");
				}
				else
//#endif
				{
					if((Var.byModuleSignal < 8) || (Var.byModuleSignal>31))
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
			}
			else
				strcat(szTitle,"  ");
			if((LOBYTE(Var.wModuleType) == AT_GPRS)
				||(LOBYTE(Var.wModuleType) == AT_CDMA)||(LOBYTE(Var.wModuleType) == AT_PSTN)
//		#if(FUNC_WIFI)
				||(LOBYTE(Var.wModuleType) == AT_WIFI)
//		#endif
				)
			{
				if(LOBYTE(Var.wModuleType) == AT_GPRS)
				{
					if((Var.byLogStat&BIT0) || (gSysTime.Sec%2)) //zhj 2014.6.11 上线前闪烁
					{
						if(Var.byGPRSMode == 4)
							strcat(szTitle,"4G");//4G
						else if(Var.byGPRSMode == 3)	
							strcat(szTitle,"3G");//3G
						else 
							strcat(szTitle,"\2j");//G
					}
					else
						strcat(szTitle,"  ");
				}
				else if(LOBYTE(Var.wModuleType) == AT_CDMA)
				{
					if((Var.byLogStat&BIT0) || (gSysTime.Sec%2)) //zhj 2014.6.11 上线前闪烁
					{
						if(Var.byGPRSMode == 4)
							strcat(szTitle,"4C");//4G
						if(Var.byGPRSMode == 3)	
							strcat(szTitle,"3C");//3G
						else 
							strcat(szTitle,"\2k");//C
					}
					else
						strcat(szTitle,"  ");
				}
				else if(LOBYTE(Var.wModuleType) == AT_PSTN)
				{
					strcat(szTitle,"\3s");//L	
				}
//			#if(FUNC_WIFI)
				else if(LOBYTE(Var.wModuleType) == AT_WIFI)
				{
					if((Var.byLogStat&BIT0) || (gSysTime.Sec%2)) //zhj 2014.6.11 上线前闪烁
						strcat(szTitle,"\5d");
					else
						strcat(szTitle,"  ");
				}
//			#endif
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
	//strcat(szTitle," ");

////////显示告警数据//////////////

//	dwAlmCnt = csgGetAlmNum(0x10FF,NULL,NULL);
	dwAlmCnt = csgAllAlmCnt();
	if (dwAlmCnt>0)
	{
		if(0==((nShowFreq/2)%2))
		{
			strcat(szTitle,"\2x");
		}
		else
		{
			DF_sprintf(Buf,"%02X",ReadAlmInfo());
			strcat(szTitle,Buf);
		}
	}
	else
	{
		strcat(szTitle,"  ");
	}

////////////////////显示编程标志////////////////////
	if (bLocalWriteEnable)
	{
		strcat(szTitle,"\2i");//显示编程图标
	}
	else
		strcat(szTitle,"  ");

    //5.测量点号
	if(g_LCDMPNo != 0)
	{
		DF_sprintf(Buf,"%04d",g_LCDMPNo);
		strcat(szTitle," ");
		strcat(szTitle,Buf);
		//strcat(szTitle,"|");
	}
	else
	{
		strcat(szTitle,"　");
	}

	SetTitleEx(0,0,szTitle, pWinDeskTop);
	FreshMainStatusBar();
	++nShowFreq;
}

#endif