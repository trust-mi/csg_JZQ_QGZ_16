#if(0)///////////////////////////////////////////////////////////////
//	文 件 名 : SetCommPara.c 
//	文件功能 : 
//	作    者 : 赵红军
//	创建时间 : 2014年7月21日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 :
/*	历史记录 : 
zd  2015年9月30日 终端有关终端设置本地网络时，重新刷新下终端网卡地址
*/
#endif///////////////////////////////////////////////////////////////
#include "Flats.h"
#if(MD_CSG2015)
//#if(LCD_SHOW_MODE==LSM_CSG_CON)
static BYTE getTypeID(int iSel);
static int getIDbyType(BYTE byPara);
static BOOL IPGetDW(char *szIP,DWORD *IpAddr);
static BOOL ChkPort(char *szPort, DWORD *dwPort);

static char IPMGroup[16],IPBGroup1[16],IPBGroup2[16],SrvGroup[16],LocalIP[16],LocalMask[16],LocalGate[16];
static char IPPortM[6],IPPortB1[6],IPPortB2[6],SrvPort[6],ListenPort[6],BHostTick[4],szApn[17],szUser[33],szPass[33];

static TListCtrl lsModeMIP={0,7},lsModeBIP1={0,7},lsModeBIP2={0,7};
static TListCtrl lsTcpUdp={0,2},lsWorkMode={0,3},lsGetIP={0,2};

static void OnChannelType(HPARA hObj);
static void OnTcpUdp(HPARA hObj);
static void OnWorkMode(HPARA hObj);
static void OnGetIP(HPARA hObj);

static void OnBtnOk(HPARA hObj);
static void OnCreate(HPARA hPara);
static void OnDestroy(HPARA hPara);
extern BOOL sys_CSGComParaRead(WORD wFlag,WORD *pPara);
extern BOOL sys_IPPortRead(WORD wFlag,DWORD *pPara);
extern BOOL sys_APNParaRead(WORD wFlag,char *pPara);
extern BOOL sys_SysParaRead(WORD wFlag,DWORD *pPara);

extern BOOL sys_CSGComParaWrite(WORD wFlag,WORD *pPara);
extern BOOL sys_IPPortWrite(WORD wFlag,DWORD *pPara);
extern BOOL sys_APNParaWrite(WORD wFlag,char *pPara);
extern BOOL sys_SysParaWrite(WORD wFlag,DWORD *pPara);

const WIN_STRUCT g_wsSComm[] = 
{
	{CT_STATIC, 0|PS_ROW_CENT,0,0, "主通道类型", NULLP, NULLP, NULLP, 0},
	{CT_LISTCTRL,0,10,9, NULLP,	&lsModeMIP, OnChannelType, NULLP, 0},
	{CT_STATIC, 2|PS_ROW_CENT,0,0, "IP", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_IP,	2,3,16, NULLP,	NULLP, NULLP, IPMGroup, 15},
	{CT_STATIC, 4|PS_ROW_CENT,0,0, "端口", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_DIT,	4,8,11, NULLP,	NULLP, NULLP, IPPortM, 5},
	
	{CT_STATIC, 6|PS_ROW_CENT,0,0, "备用一类型", NULLP, NULLP, NULLP, 0},
	{CT_LISTCTRL,6,10,9, NULLP,	&lsModeBIP1, OnChannelType, NULLP, 0},
	{CT_STATIC, 8|PS_ROW_CENT,0,0, "IP", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_IP,	8,3,16, NULLP,	NULLP, NULLP, IPBGroup1, 15},
	{CT_STATIC, 10|PS_ROW_CENT,0,0, "端口", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_DIT,	10,8,11, NULLP,	NULLP, NULLP, IPPortB1, 5},
	
	{CT_PAGE,	0,0,0,  NULLP,	NULLP, NULLP, NULLP, 0},
	
	{CT_STATIC, 0|PS_ROW_CENT,0,0, "备用二类型", NULLP, NULLP, NULLP, 0},
	{CT_LISTCTRL,0,10,9, NULLP,	&lsModeBIP2, OnChannelType, NULLP, 0},
	{CT_STATIC, 2|PS_ROW_CENT,0,0, "IP", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_IP,	2,3,16, NULLP,	NULLP, NULLP, IPBGroup2, 15},
	{CT_STATIC, 4|PS_ROW_CENT,0,0, "端口", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_DIT,	4,8,11, NULLP,	NULLP, NULLP, IPPortB2, 5},
	
	{CT_STATIC, 6|PS_ROW_CENT,0,0, "服务器地址", NULLP, NULLP, NULLP, 0},
	{CT_STATIC, 8|PS_ROW_CENT,0,0, "IP", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_IP,	8,3,16, NULLP,	NULLP, NULLP, SrvGroup, 15},
	{CT_STATIC, 10|PS_ROW_CENT,0,0, "端口", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_DIT,	10,8,11, NULLP,	NULLP, NULLP, SrvPort, 5},
	
	{CT_PAGE,	0,0,0,  NULLP,	NULLP, NULLP, NULLP, 0},
	
	{CT_STATIC, 0|PS_ROW_CENT,0,0, "APN", NULLP, NULLP, NULLP, 0},
	{CT_EDIT,	0,4,15, NULLP,	NULLP, NULLP, szApn, 16},
	
	{CT_STATIC, 2|PS_ROW_CENT,0,0, "用户", NULLP, NULLP, NULLP, 0},
	{CT_EDIT,	2,4,15, NULLP,	NULLP, NULLP, szUser, 32},

	{CT_STATIC, 4|PS_ROW_CENT,0,0, "密码", NULLP, NULLP, NULLP, 0},
	{CT_EDIT,	4,4,15, NULLP,	NULLP, NULLP, szPass, 32},

	{CT_STATIC, 6|PS_ROW_CENT,0,0, "心跳周期", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_DIT,6,9,7, NULLP,	NULLP, NULLP, BHostTick, 3},
	{CT_STATIC, 6|PS_ROW_CENT,17,0, "分", NULLP, NULLP, NULLP, 0},

	{CT_STATIC, 8|PS_ROW_CENT,0,0, "连接模式", NULLP, NULLP, NULLP, 0},
	{CT_LISTCTRL,8,8,11, NULLP,	&lsTcpUdp, OnTcpUdp, NULLP, 0},

	{CT_STATIC, 10|PS_ROW_CENT,0,0, "工作模式", NULLP, NULLP, NULLP, 0},
	{CT_LISTCTRL,10,8,11, NULLP,	&lsWorkMode, OnWorkMode, NULLP, 0},

	{CT_PAGE,	0,0,0,  NULLP,	NULLP, NULLP, NULLP, 0},

	{CT_STATIC, 0|PS_ROW_CENT,1,0, "终端 I P:", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_IP,	2,3,16, NULLP,	NULLP, NULLP, LocalIP, 15},
	{CT_STATIC, 4|PS_ROW_CENT,1,0, "子网掩码:", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_IP,6,3,16, NULLP,	NULLP, NULLP, LocalMask, 15},
	{CT_STATIC, 8|PS_ROW_CENT,1,0, "网关地址:", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_IP,10,3,16, NULLP,	NULLP, NULLP, LocalGate, 15},
	
	{CT_PAGE,	0,0,0,  NULLP,	NULLP, NULLP, NULLP, 0},
	
	{CT_STATIC, 0|PS_ROW_CENT,0,0, "本地端口", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_DIT,	0,10,9, NULLP,	NULLP, NULLP, ListenPort, 5},

	{CT_STATIC, 2|PS_ROW_CENT,0,0, "IP获取方式", NULLP, NULLP, NULLP, 0},
	{CT_LISTCTRL,2,10,9, NULLP,	&lsGetIP, OnGetIP, NULLP, 0},

	{CT_BTN_OK,	9,PS_WIN_CENT|PS_FORWAD|4,6, "设置", NULLP, OnBtnOk, NULLP, 0},
	{CT_BTN_CANCEL,	9,PS_WIN_CENT|4,6, "取消",NULLP, NULLP, NULLP, 0},
};

void SetCommPara(HPARA hUser)
{
TWin *pWin;
TDCCfg *p;

	pWin=WinOpenOnDesk();
	if(NULLP==pWin)
		return ;
	SetCanAutoClose(FALSE);	
	p=&pWin->iCfg;
	p->fOnCreate = OnCreate;
	p->fOnDestroy = OnDestroy;
	SetLineInfoEx(FONT16, 4, p );
	SetWinStruct( p, g_wsSComm, ArraySize(g_wsSComm), 5);
	WinOnActive(pWin);
}

void OnCreate(HPARA hPara)
{
WORD	wFlag=0,wTypePara[3]={0};
DWORD	dwIPPara[13]={0},dwParaEx[4]={0};

	wFlag = BIT0|BIT1|BIT2;
	sys_CSGComParaRead(wFlag,wTypePara);
	lsModeMIP.nSelectID = getIDbyType((BYTE)wTypePara[0]);
	lsModeBIP1.nSelectID = getIDbyType((BYTE)wTypePara[1]);
	lsModeBIP2.nSelectID = getIDbyType((BYTE)wTypePara[2]);

	wFlag = 0;
	wFlag = BIT0|BIT1|BIT2|BIT3|BIT4|BIT6|BIT7|BIT8|BIT9|BIT10|BIT11|BIT12;
	sys_IPPortRead(wFlag,dwIPPara);

	//主
	DF_sprintf(IPMGroup,"%03d.%03d.%03d.%03d",HHBYTE(dwIPPara[0]),HLBYTE(dwIPPara[0]),LHBYTE(dwIPPara[0]),LLBYTE(dwIPPara[0]) );
	DF_sprintf(IPPortM,"%d",dwIPPara[1]);
	//备1
	DF_sprintf(IPBGroup1,"%03d.%03d.%03d.%03d",HHBYTE(dwIPPara[2]),HLBYTE(dwIPPara[2]),LHBYTE(dwIPPara[2]),LLBYTE(dwIPPara[2]) );
	DF_sprintf(IPPortB1,"%d",dwIPPara[3]);
	//网关
	DF_sprintf(LocalGate,"%03d.%03d.%03d.%03d",HHBYTE(dwIPPara[4]),HLBYTE(dwIPPara[4]),LHBYTE(dwIPPara[4]),LLBYTE(dwIPPara[4]));
	//服务器
	DF_sprintf(SrvGroup,"%03d.%03d.%03d.%03d",HHBYTE(dwIPPara[5]),HLBYTE(dwIPPara[5]),LHBYTE(dwIPPara[5]),LLBYTE(dwIPPara[5]));
	DF_sprintf(SrvPort,"%d",dwIPPara[6]);
	//备2
	DF_sprintf(IPBGroup2,"%03d.%03d.%03d.%03d",HHBYTE(dwIPPara[7]),HLBYTE(dwIPPara[7]),LHBYTE(dwIPPara[7]),LLBYTE(dwIPPara[7]));
	DF_sprintf(IPPortB2,"%d",dwIPPara[8]);
	//本地IP
	DF_sprintf(LocalIP,"%03d.%03d.%03d.%03d",HHBYTE(dwIPPara[9]),HLBYTE(dwIPPara[9]),LHBYTE(dwIPPara[9]),LLBYTE(dwIPPara[9]));
	//子网掩码
	DF_sprintf(ListenPort,"%d",dwIPPara[10]);
	DF_sprintf(LocalMask,"%03d.%03d.%03d.%03d",HHBYTE(dwIPPara[11]),HLBYTE(dwIPPara[11]),LHBYTE(dwIPPara[11]),LLBYTE(dwIPPara[11]));
	//APN
	sys_APNParaRead(BIT0,szApn);
	if(szApn[0]==0)
		DF_sprintf(szApn,"CMNET");
	szApn[16] = '\0';	
	//USER
	sys_APNParaRead(BIT1,szUser);
	if(szUser[0]==0)
		DF_sprintf(szUser,"CARD");
	szUser[32] = '\0';
	//Password
	sys_APNParaRead(BIT2,szPass);
	if(szPass[0]==0)
		DF_sprintf(szPass,"CARD");
	szPass[32] = '\0';
	
	wFlag = 0;
	wFlag = BIT0|BIT3|BIT4|BIT7;
	sys_SysParaRead(wFlag,dwParaEx);
 	DF_sprintf(BHostTick,"%d",dwParaEx[0]);
 	lsTcpUdp.nSelectID		= (int)dwParaEx[1];
	lsWorkMode.nSelectID	= (int)dwParaEx[2];
	lsGetIP.nSelectID		= (int)dwParaEx[3];
}

void OnBtnOk(HPARA hObj)
{
BYTE byTmp=0;
WORD  wFlag = 0,wParaType[3]={0} ;
DWORD	dwIPPara[13]={0}, dwParaEx[4]={0};
	//介质类型
	wFlag = BIT0|BIT1|BIT2;
	wParaType[0] = getTypeID(lsModeMIP.nSelectID);
	wParaType[1] = getTypeID(lsModeBIP1.nSelectID);
	wParaType[2] = getTypeID(lsModeBIP2.nSelectID);
	sys_CSGComParaWrite(wFlag,wParaType);

	wFlag = 0;
	wFlag = BIT0|BIT1|BIT2|BIT3|BIT4|BIT6|BIT7|BIT8|BIT9|BIT10|BIT11|BIT12;
	if (!IPGetDW(IPMGroup,&dwIPPara[0]))
		return;

	if (!IPGetDW(IPBGroup1,&dwIPPara[2]))
		return;
	
	if (!IPGetDW(LocalGate,&dwIPPara[4]))
		return;
	if (!IPGetDW(SrvGroup,&dwIPPara[5]))
		return;
	//主通道端口                              备用1端口                             服务器端口
	if ((!ChkPort(IPPortM,&dwIPPara[1])) || (!ChkPort(IPPortB1,&dwIPPara[3])) || (!ChkPort(SrvPort,&dwIPPara[6]))
		//    备用2端口                            监听端口
		|| (!ChkPort(IPPortB2,&dwIPPara[8])) || (!ChkPort(ListenPort,&dwIPPara[10])))
		return;

	if (!IPGetDW(IPBGroup2,&dwIPPara[7]))
		return;
	
	if (!IPGetDW(LocalIP,&dwIPPara[9]))
		return;

	if (!IPGetDW(LocalMask,&dwIPPara[11]))
		return;
	sys_IPPortWrite(wFlag,dwIPPara);

	if(szApn[0]==0)
	{
		sys_APNParaWrite(BIT0,"CMNET");
	}
	else
	{
		sys_APNParaWrite(BIT0,szApn);
	}
	//user
	if (szUser[0]==0)
	{
		sys_APNParaWrite(BIT1,"CARD");
	}
	else
	{
		sys_APNParaWrite(BIT1,szUser);
	}
/*#if(!FUNC_WIFI)
	if (szPass[0]==0)
	{
		if(!IsWifiModule())
			sys_APNParaWrite(BIT2,"CARD");
	}
	else
#endif*/
	{
		sys_APNParaWrite(BIT2,szPass);
	}
	wFlag = 0;
	wFlag = BIT0|BIT3|BIT4|BIT7;
	
 	//心跳
	byTmp = a2i(BHostTick,strlen(BHostTick));
	if (byTmp == 0)
	{
		byTmp = 15;
	}
 	dwParaEx[0] = (DWORD)byTmp;
	dwParaEx[1] = (DWORD)(lsTcpUdp.nSelectID);
	dwParaEx[2] = (DWORD)(lsWorkMode.nSelectID);
	dwParaEx[3] = (DWORD)(lsGetIP.nSelectID);
	sys_SysParaWrite(wFlag,dwParaEx);
	FreshUartPort();
	FreshNetPort();
}

void OnDestroy(HPARA hPara)
{
	SetCanAutoClose(TRUE);
}

/**********************************************************/
/*有线网络IP地址获取方式    			       	          */
/*FF无效； 02：GPRS/CDMA；03：PSTN；04：Ethernet；		  */
/* 06：RS232/RS485；07：CSD； 08：Radio；	  	          */
/**********************************************************/
void OnChannelType(HPARA hObj)
{
TListInfo *p=(TListInfo *)hObj;
	switch(p->nSelectID)
	{
	case 0:	p->pszMsg = "无效";		break;
	case 1:	p->pszMsg = "GPRS";		break;
	case 2:	p->pszMsg = "PSTN";		break;
	case 3:	p->pszMsg = "Ethernet";	break;
	case 4:	p->pszMsg = "RS232";	break;
	case 5:	p->pszMsg = "CSD";		break;
	case 6:	p->pszMsg = "Radio";	break;
	default : p->pszMsg = "";   break;
	}
}

/**********************************************************/
/*TCPDP模式					  			       	          */
/*0：TCP									        	  */
/*1：UDP									  	          */
/**********************************************************/
void OnTcpUdp(HPARA hObj)
{
TListInfo *p=(TListInfo *)hObj;
	
	if(p->nSelectID)
		p->pszMsg = "UDP";
	else
		p->pszMsg = "TCP";
}

/**********************************************************/
/*连接模式					  			       	          */
/*0：混合模式								        	  */
/*1：客户机模式								  	          */
/*2：服务器模式								  	          */
/**********************************************************/
void OnWorkMode(HPARA hObj)
{
TListInfo *p=(TListInfo *)hObj;
	
	switch(p->nSelectID)
	{
	case 0: p->pszMsg = "混合模式";break;
	case 1: p->pszMsg = "客户机模式";break;
	case 2: p->pszMsg = "服务器模式";break;
	}
}

/**********************************************************/
/*IP获取模式				  			       	          */
/*0：手动设置IP地址							        	  */
/*1：自动设置IP地址							  	          */
/**********************************************************/
void OnGetIP(HPARA hObj)
{
TListInfo *p=(TListInfo *)hObj;
	if (p->nSelectID)
	{
		p->pszMsg = "自动设置";	
	}
	else
	{
		p->pszMsg = "手动设置";	
	}
}

//根据选择顺序获取方式定义
BYTE getTypeID(int iSel)
{
	BYTE byType = 0;
	switch(iSel)
	{
	case 1:		byType=0x02;		break;
	case 2:		byType=0x03;		break;
	case 3:		byType=0x04;		break;
	case 4:		byType=0x06;		break;
	case 5:		byType=0x07;		break;
	case 6:		byType=0x08;		break;
	case 0:
	default:	byType=0xFF;		break;
	}
	return byType;
}

int getIDbyType(BYTE byPara)
{////根据定义方式获取顺序
	int iRet = 0;
	switch(byPara)
	{
	case 2:		iRet = 1;	break;
	case 3:		iRet = 2;	break;
	case 4:		iRet = 3;	break;
	case 6:		iRet = 4;	break;
	case 7:		iRet = 5;	break;
	case 8:		iRet = 6;	break;
	case 0xFF:
	default:	iRet = 4;	break;
	}
	return iRet;
}
/************************************************************************/
/* IP转换成Dword,并判断合法性                                           */
/************************************************************************/
BOOL IPGetDW(char *szIP,DWORD *IpAddr)
{
int i=0;
DWORD dwIP = 0;
WORD  wIPTmp = 0;
	for( i=0;i<4;i++)
	{
		dwIP <<= 8;
		wIPTmp = a2i(&szIP[i*4], 3);
		if( wIPTmp>= 0x100 )//检查IP每字段是否合法,如果>=256则为非法
		{
			MsgBox("提示","IP非法");
			MySleep(1500);
			return FALSE;
		}
		else
		{
			dwIP |= wIPTmp;
		}
	}	
	*IpAddr = dwIP;
	return TRUE;
}

/************************************************************************/
/* 端口转换成Dword，并检测合法性							            */
/************************************************************************/
BOOL ChkPort(char *szPort, DWORD *dwPort)
{
DWORD dwTmp = 0; 

	dwTmp = a2i(szPort,strlen(szPort));
	if((dwTmp>65535) || (dwTmp<0))
	{
		MsgBox("提示","端口非法");
		MySleep(1500);
		return FALSE;
	}
	*dwPort = dwTmp;
	return TRUE;
}
#endif
