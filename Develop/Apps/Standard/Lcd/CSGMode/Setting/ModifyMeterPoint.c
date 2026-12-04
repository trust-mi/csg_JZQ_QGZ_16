#if(0)///////////////////////////////////////////////////////////////
//	文 件 名 : ModifyMeterPoint.c 
//	文件功能 : 
//	作    者 : 孙宏伟
//	创建时间 : 2015年4月20日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 :
/*	历史记录 :
YBJ 2015年9月30日 增加101规约
*/ 
#endif///////////////////////////////////////////////////////////////
#include "Flats.h"
#if(LCD_SHOW_MODE==LSM_CSG_CON || LCD_SHOW_MODE == LSM_CSG_LCT)
extern WORD g_LCDMPNo;
extern void CheckPass( FV_H fvh );
extern BYTE gbyPassOK;
extern BOOL IsVipEnough(WORD wMPNo);
static void OnCreate(HPARA hPara);
static void OnBtnOk(HPARA hPara);
static void OnDestroy(HPARA hPara);
static char  BMpNo[5];				//测量点编号
static char  BMeteraddress[13];		//测量点地址
static char  BCLLAddress[13];		//采集器地址
static char	 BMpRate[4];			//最大费率数
static char  BCT[5];				//CT变比
static char  BPT[5];				//PT变比
static char  BVol[6];				//额定电压
static char  BCur[8];				//额定电流
static char	 szUser[9];				//用户名
static char  szPwd[9];				//密码
static TListCtrl lsVailid = {0,2};	//0 无效 1 有效
static TListCtrl lsRule={0,12};		//00H：DL/T645-1997规约；01H：DL/T645-2007规约；02H：广东97电表规约；03H：广东07电表规约；
									//04H：威胜自定义规约；05H：兰吉尔B表规约；06H：兰吉尔D表规约；07H：EDMI表规约；
									//08H：ABB方表规约；09H：埃托利表规约；0AH：EMAIL表规约；0BH：其他规约
#if(MD_LPK101 == YES)
static TListCtrl lsMPProp={0,6};	//测量点性质： 01:485表，02:模拟量，03:脉冲量，04:计算值 05 交流采样 06故障指示器
#else
static TListCtrl lsMPProp={0,5};	//测量点性质： 01:485表，02:模拟量，03:脉冲量，04:计算值 05 交流采样
#endif
#if(MD_LPK101 == NO)
static TListCtrl lsMPType={0,3};
#else
static TListCtrl lsMPType={0,3+4};	//电能表类型：01，	单相电子表；02，多功能表 03,其他类型，04,A指示器 05 B 06 C 07 E
#endif
static TListCtrl lsPorts ={0,6};	//00H~1EH表示485端口1~31；1FH表示载波通道；20H表示无线；30H表示其他。
static TListCtrl lsBaud	={0,7};		//通信波特率/300；缺省为4即1200bps; 300/600/1200/2400/4800/9600/19200
static TListCtrl lsChk	={0,3};		//0：无校验；1：偶校验；2：奇校验；缺省为偶校验;
static TListCtrl lsStop	={0,3};		//0：1位；1：1.5位；2：2位；缺省1
static TListCtrl lsData	={0,4};		//数据位，5,6,7,8；缺省8位；
static TListCtrl lsMaster={0,2};	//总分类型：0，用户表；1，总表
static TListCtrl lsVIP	={0,2};		//重点用户属性：0，普通用户；1，重点用户
static TListCtrl lsPull	={0,2};		//拉闸1功能：0，不带拉闸；1，带拉闸；
static TListCtrl lsConn	={0,3};		//测量点接线方式：01单相，03:三相三线；04:三相四线

extern void OnValidSel(HPARA hObj);
extern void OnRuleSel(HPARA hObj);
extern void OnMPPropSel(HPARA hObj);
extern void OnTypeSel(HPARA hObj);
extern void OnPortSel(HPARA hObj);
extern void OnBaudSel(HPARA hObj);
extern void OnChkSel(HPARA hObj);
extern void OnDataSel(HPARA hObj);
extern void OnStopSel(HPARA hObj);
extern void OnMasterSel(HPARA hObj);
extern void OnVIPSel(HPARA hObj);
extern void OnPullSel(HPARA hObj);
extern void OnConnSel(HPARA hObj);

extern void TransMeterAddr(const char *szAddr, WORD *rAddrEx, DWORD *rAddr);
extern void TransCLLAddrHex(const char *szAddr, WORD *rAddrEx, DWORD *rAddr);
extern BOOL mp_CSGGetMPPara(WORD wMPNo,DWORD dwFlag,DWORD *pPara);
extern BOOL mp_CSGCfgMPPara(WORD wMPNo,DWORD dwFlag,DWORD *pPara);

const WIN_STRUCT g_wsMMP[] = 
{	
	{CT_STATIC, 0|PS_ROW_CENT,0,0, "测量点状态", NULLP, NULLP, NULLP, 0},
	{CT_LISTCTRL,0,11,8, NULLP,	&lsVailid, OnValidSel, NULLP, 0},
	
	{CT_STATIC, 2|PS_ROW_CENT,0,0, "表地址", NULL, NULL, NULL, 0},
	{CT_EDIT|CT_E_DIT,2,6,13, NULL,	NULL, NULL,BMeteraddress, 12},
	
	{CT_STATIC, 4|PS_ROW_CENT,0,0, "通讯规约", NULL, NULL, NULL, 0},
	{CT_LISTCTRL,4,9,10, NULL,	&lsRule, OnRuleSel, NULL, 0},
	
	{CT_STATIC, 6|PS_ROW_CENT,0,0, "测量点性质", NULL, NULL, NULL, 0},
	{CT_LISTCTRL,6,10,9, NULL,	&lsMPProp, OnMPPropSel, NULL, 0},
	
	{CT_STATIC,  8|PS_ROW_CENT,0,0, "电能表类型", NULL, NULL, NULL, 0},
	{CT_LISTCTRL,8,10,9, NULL,	&lsMPType, OnTypeSel, NULL, 0},

	{CT_STATIC, 10|PS_ROW_CENT,0,0, "采集器", NULL, NULL, NULL, 0},
	{CT_EDIT|CT_E_DIT,10,6,13, NULL,	NULL,NULL,  BCLLAddress, 12},
	
	{CT_PAGE,0,0,0,NULLP,NULLP,NULLP,NULLP,0},
	
	{CT_STATIC, 0|PS_ROW_CENT,0,0, "通讯端口", NULL, NULL, NULL, 0},
	{CT_LISTCTRL,0,9,10, NULL,	&lsPorts, OnPortSel, NULL, 0},
	
	{CT_STATIC,2|PS_ROW_CENT,0,0, "通讯速率", NULL, NULL, NULL, 0},
	{CT_LISTCTRL,2,9,10, NULL, &lsBaud, OnBaudSel, NULL, 0},
	
	{CT_STATIC,4|PS_ROW_CENT,0,0, "校验位", NULL, NULL, NULL, 0},
	{CT_LISTCTRL,4,9,10, NULL, &lsChk, OnChkSel, NULL, 0},
	
	{CT_STATIC,6|PS_ROW_CENT,0,0, "数据位", NULL, NULL, NULL, 0},
	{CT_LISTCTRL,6,9,10, NULL, &lsData, OnDataSel, NULL, 0},
	
	{CT_STATIC,8|PS_ROW_CENT,0,0, "停止位", NULL, NULL, NULL, 0},
	{CT_LISTCTRL,8,9,10, NULL, &lsStop, OnStopSel, NULL, 0},

	{CT_STATIC, 10|PS_ROW_CENT,0,0, "接线方式", NULL, NULL, NULL, 0},
	{CT_LISTCTRL,10,9,10, NULL,	&lsConn, OnConnSel, NULL, 0},
	

	
	{CT_PAGE,0,0,0,NULLP,NULLP,NULLP,NULLP,0},
	
	{CT_STATIC, 0|PS_ROW_CENT,0,0, "总分类型", NULL, NULL, NULL, 0},
	{CT_LISTCTRL,0,9,10, NULL,	&lsMaster, OnMasterSel, NULL, 0},
	
	{CT_STATIC,2|PS_ROW_CENT,0,0, "用户属性", NULL, NULL, NULL, 0},
	{CT_LISTCTRL,2,9,10, NULL, &lsVIP, OnVIPSel, NULL, 0},
	
	{CT_STATIC,4|PS_ROW_CENT,0,0, "拉闸功能", NULL, NULL, NULL, 0},
	{CT_LISTCTRL,4,9,10, NULL, &lsPull, OnPullSel, NULL, 0},
	
	{CT_STATIC,6|PS_ROW_CENT,0,0, "最大费率数", NULL, NULL, NULL, 0},
	{CT_EDIT|CT_E_DIT,6,10,9, NULL, NULL, NULL, BMpRate, 3},
	
	{CT_STATIC,8|PS_ROW_CENT,0,0, "CT变比", NULL, NULL, NULL, 0},
	{CT_EDIT|CT_E_DIT,8,9,10, NULL, NULL, NULL, BCT, 4},
	
	{CT_STATIC, 10|PS_ROW_CENT,0,0, "PT变比", NULL, NULL, NULL, 0},
	{CT_EDIT|CT_E_DIT,10,9,10, NULL,NULL,NULL,  BPT, 4},
	
	{CT_PAGE,0,0,0,NULLP,NULLP,NULLP,NULLP,0},
	

	
	{CT_STATIC,0|PS_ROW_CENT,0,0, "额定电压", NULL, NULL, NULL, 0},
	{CT_EDIT|CT_E_FLT,0,9,8, NULL, NULL, NULL, BVol, 5},
	{CT_STATIC,0|PS_ROW_CENT,18,0, "V", NULL, NULL, NULL, 0},
	
	{CT_STATIC,2|PS_ROW_CENT,0,0, "额定电流", NULL, NULL, NULL, 0},
	{CT_EDIT|CT_E_FLT,2,9,8, NULL, NULL, NULL, BCur, 7},
	{CT_STATIC,2|PS_ROW_CENT,18,0, "A", NULL, NULL, NULL, 0},

	{CT_STATIC,4|PS_ROW_CENT,0,0, "用户名", NULL, NULL, NULL, 0},
	{CT_EDIT,4,9,10, NULL, NULL, NULL, szUser, 8},
	
	{CT_STATIC,6|PS_ROW_CENT,0,0, "密码", NULL, NULL, NULL, 0},
	{CT_EDIT,6,9,10, NULL, NULL, NULL, szPwd, 8},
	
	{CT_BTN_OK,	9,3,6,	"修改",	NULL,	OnBtnOk,	NULL,	0},
	{CT_BTN_CANCEL,	9,11,6,	"取消",	NULL,	NULLP,		NULL,	0},
};

void ModifyMeterPara(HPARA hPara)
{
TWin *pWin=WinOpenOnDesk();
TDCCfg *p;
	
	CHECKPTR0(pWin);
	SetCanAutoClose(FALSE);	
	p=&pWin->iCfg;
	p->fOnCreate = OnCreate;
	p->fOnDestroy = OnDestroy;
	SetWinStruct(p,g_wsMMP, ArraySize(g_wsMMP), 4|MASK_PAGE_SHOW);
	SetLineInfoEx(FONT16, 4, p );
	WinOnActive(pWin);
}

void OnCreate(HPARA hPara)
{
TMP *pMP = pGetMP(g_LCDMPNo);
WORD wFlag = 0;
int nTmp = 0,iOff,iCount;
BYTE byOffset,byDefault = 0;
DWORD dwFlag = 0xFFFF,dwPara[14]={0},dwParaEx[5] = {0};

	CHECKPTR0(pMP);
	DF_sprintf(BMpNo,"%d",g_LCDMPNo);
	wFlag = BIT0|BIT1|BIT2|BIT4|BIT5;
	mp_CSGGetMPPara(g_LCDMPNo,dwFlag,dwPara);
	mp_BaseCfgRead(g_LCDMPNo,wFlag,dwParaEx);
	for (iCount=0;iCount<14;iCount++)
	{//根据读出的参数来判断该计量点是否修改过，没修改过的话则显示默认值，修改过则按照原来存储的显示
		if (iCount<5)
		{
			if (dwParaEx[iCount] !=0)
			{
				byDefault = 1;
				break;
			}
		}
		if((iCount==1)||(iCount==5)||(iCount ==8))//1、5、8会默认成数值，不参与判断
			continue;
		if (dwPara[iCount] !=0)
		{
			byDefault = 1;
			break;
		}
	}
	if (byDefault)//修改过的计量点
	{
		//测量点状态 1有效
		if (dwPara[0])//该计量点有效，初始化保存的值
			lsVailid.nSelectID	=	(int)dwPara[0];
		else
			lsVailid.nSelectID	=	0;
		//性质
		nTmp	= (int)(dwPara[1]-1);

		if(nTmp == (0x1f - 1))
			lsMPProp.nSelectID = 5;  //故障指示器
		else
			lsMPProp.nSelectID	=	(nTmp>=0)?nTmp:0;

		//表计地址
		if (dwPara[3]==0)
		{
			DF_sprintf(BMeteraddress,"%x",dwPara[2]);
		}
		else
		{
			DF_sprintf(BMeteraddress,"%x%08x",dwPara[3],dwPara[2]);
		}
		//规约
		lsRule.nSelectID	=	(int)(dwPara[4]);
		//电能表类型
		nTmp = (int)(dwPara[5]-1);
		if(nTmp >= (0xfA -1))
		{
			nTmp = nTmp - 0xf9 +3;
		}
		lsMPType.nSelectID	=	(nTmp>=0)?nTmp:0;
		//总分
		lsMaster.nSelectID	=	(int)(dwPara[6]);
		//重点
		lsVIP.nSelectID		=	(int)(dwPara[7]);
		//拉闸
		lsPull.nSelectID	=	(int)(dwPara[8]);
		//最大费率数
		DF_sprintf(BMpRate,"%02d",dwPara[9]);
		//采集器地址
		if (dwPara[11]==0)
		{
			DF_sprintf(BCLLAddress,"%0x",dwPara[10]);
		}
		else
		{
			DF_sprintf(BCLLAddress,"%x%08x",dwPara[11],dwPara[10]);
		}
		
		//端口号
		switch(dwPara[12])
		{
		case 0x01: lsPorts.nSelectID = 1; break;
		case 0x02: lsPorts.nSelectID = 2; break;
		case 0x1F: lsPorts.nSelectID = 3; break;
		case 0x20: lsPorts.nSelectID = 4; break;
		case 0x30: lsPorts.nSelectID = 5; break;
		default:
		case 0x00: lsPorts.nSelectID = 0; break;
		}
		//波特率 校验位  数据位 停止位 
		byOffset = HHBYTE(dwPara[0xd]);
		for ( iOff = 0;iOff<16;iOff++)
		{
			if ((byOffset>>iOff) == 0)
			{
				lsBaud.nSelectID = ((iOff-1)>=0)?(iOff-1):0;
				break;
			}
		}
		lsChk.nSelectID		=	(int)(HLBYTE(dwPara[13]));
		nTmp = (int)(LHBYTE(dwPara[13])-5);
		lsData.nSelectID	=	(nTmp>=0)?nTmp:0;
		lsStop.nSelectID	=	(int)(LLBYTE(dwPara[13]));
		DF_sprintf(BVol,"%03d.%d",(dwParaEx[0]/100),((dwParaEx[0]/10)%10));
		DF_sprintf(BCur,"%03d.%03d",(dwParaEx[1]/1000),(dwParaEx[1]%1000));
		switch(dwParaEx[2])
		{
		case 3:	lsConn.nSelectID = 1;	break;
		case 4:	lsConn.nSelectID = 2;	break;
		default:
		case 1:	lsConn.nSelectID = 0;	break;
		}
		DF_sprintf(BPT,"%04d",dwParaEx[3]);
		DF_sprintf(BCT,"%04d",dwParaEx[4]);
		mp_MeterStrCfgRead(g_LCDMPNo,0,szPwd);
		mp_MeterStrCfgRead(g_LCDMPNo,1,szUser);		
	}
	else//未修改的计量点，采用默认参数
	{
		lsVailid.nSelectID	=	0;  //默认无效
		lsRule.nSelectID	=	1;  //
		lsMPProp.nSelectID	=	0;  //
		lsVIP.nSelectID		=	1;  //
		lsBaud.nSelectID	=	2;  //
		lsChk.nSelectID		=	1;  //
		lsStop.nSelectID	=	0;  //
		lsData.nSelectID	=	3;  //
		DF_sprintf(BCLLAddress,"0");   //
		DF_sprintf(BMeteraddress,"0"); //
		DF_sprintf(BVol,"220.0");	   //
		DF_sprintf(BCur,"005.000");    //
		DF_sprintf(BPT,"0001");		   //
		DF_sprintf(BCT,"0001");		   //
		memset(szUser,0,sizeof(szUser));  //
		memset(szPwd,0,sizeof(szPwd));    //
		
		if (g_LCDMPNo<9)//多功能表默认参数
		{
			lsMPType.nSelectID	=	1;
			lsMaster.nSelectID	=	1;
			lsPull.nSelectID	=	0;
			lsPorts.nSelectID	=	0;
			lsConn.nSelectID	=	2;
			DF_sprintf(BMpRate,"4");
		}
		else//单相表默认参数
		{
			lsMPType.nSelectID	=	0;
			lsMaster.nSelectID	=	0;
			lsPull.nSelectID	=	1;
			lsPorts.nSelectID	=	3;
			lsConn.nSelectID	=	0;
			DF_sprintf(BMpRate,"1");
		}
	}
}

void OnBtnOk(HPARA hObj)
{
DWORD dwAddr,dwTmp = 0,dwFlag = 0xFFFF;
DWORD dwPara[14] = {0},dwParaEx[5]={0};
WORD wAddrEx,wFlag = 0;

	if (lsVailid.nSelectID == 0)
	{
		mp_CSGCfgMPPara(g_LCDMPNo,BIT0,dwPara);
		return;
	}

    if( lsMPProp.nSelectID == 4 )
	{
		if( (g_LCDMPNo!=GetJCMPNo()) && (GetJCMPNo()<=MAX_MP_NUM) )
		{
			MsgBox( "提示","交采已存在!" );	
			MySleep(2000);
			WinClose();
			return;
		}	
	}
	//add
	dwPara[0]	=	lsVailid.nSelectID;
	//测量点性质
	dwPara[1]	=	(DWORD)(lsMPProp.nSelectID+1);
	if(dwPara[1] == 6)
		dwPara[1] = 0x1f;
	//地址
	TransMeterAddr( BMeteraddress, &wAddrEx, &dwAddr );
	dwPara[2]	=	dwAddr;
	dwPara[3]	=	(DWORD)wAddrEx;
	//规约
	dwPara[4]	=	(DWORD)lsRule.nSelectID;
	//表类型
	dwPara[5]	=	(DWORD)(lsMPType.nSelectID+1);
	if(dwPara[5] >= 3)
	{
		dwPara[5] = 0xfA+(dwPara[5] - 4);
	}
	//总分表
	dwPara[6]	=	(DWORD)lsMaster.nSelectID;
	//重点表
	dwPara[7]	=	(DWORD)lsVIP.nSelectID;
	//拉合闸
	dwPara[8]	=	(DWORD)lsPull.nSelectID;
	//最大费率数
	dwPara[9]	=	(DWORD)a2i(BMpRate,strlen(BMpRate));
	//采集器地址
	wAddrEx = 0;
	dwAddr	= 0;
	TransMeterAddr( BCLLAddress, &wAddrEx, &dwAddr );
	dwPara[10]	=	dwAddr;
	dwPara[11]	=	(DWORD)wAddrEx;
	//端口号
	switch(lsPorts.nSelectID)
	{
	case 0:
	case 1:
	case 2:	dwPara[12]	=	(DWORD)lsPorts.nSelectID;	break;
	case 3:	dwPara[12]	=	(DWORD)0x1F;				break;
	case 4:	dwPara[12]	=	(DWORD)0x20;				break;
	case 5:	dwPara[12]	=	(DWORD)0x30;				break;
	}
	//HH 波特率  HL 校验位   LH数据位  LL停止位
	dwPara[13]	=MDW((BYTE)(1<<lsBaud.nSelectID),(BYTE)(lsChk.nSelectID),
		(BYTE)(lsData.nSelectID+5),(BYTE)(lsStop.nSelectID));
	//接线方式  
	switch(lsConn.nSelectID)
	{
	case 0: dwParaEx[2]		=	0;	break;
	case 1: dwParaEx[2]		=	3;	break;
	case 2: dwParaEx[2]		=	4;	break;
	}
	//电压
	dwParaEx[0]		=(DWORD)(a2i(&BVol[0],3) * 10   + a2i(&BVol[4],1));
	dwParaEx[0]		*= 10;
	//电流
	dwParaEx[1]		=	(DWORD)(a2i(&BCur[0],3) * 1000 + a2i(&BCur[4],3));
	dwParaEx[3]		=	(DWORD)a2i(BPT,strlen(BPT));
	dwParaEx[4]		=	(DWORD)a2i(BCT,strlen(BCT));
	wFlag = BIT0|BIT1|BIT2|BIT4|BIT5;
	
	if ((lsVIP.nSelectID==1) && IsVipEnough(g_LCDMPNo))
	{
		MsgBox("提示","重点表满,默认普通表!");
		MySleep(1500);
		WinClose();
	}
	if(mp_CSGCfgMPPara(g_LCDMPNo,dwFlag,dwPara))
	{
		mp_BaseCfgWrite(g_LCDMPNo,wFlag,dwParaEx);
		mp_MeterStrCfgWrite(g_LCDMPNo,0,szPwd);
		mp_MeterStrCfgWrite(g_LCDMPNo,1,szUser);
	}
	else
	{
		MsgBox( "提示","修改失败!" );	
		MySleep(2000);
		WinClose();
	}
}
void OnDestroy(HPARA hPara)
{
	SetCanAutoClose(TRUE);
}
#endif
 