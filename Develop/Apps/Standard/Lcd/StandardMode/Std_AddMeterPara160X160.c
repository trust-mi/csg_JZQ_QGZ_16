///////////////////////////////////////////////////////////////
//	文 件 名 : Std_AddMeterPara160X160.c
//	文件功能 : 
//	作    者 : 赵红军
//	创建时间 : 2014年7月21日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 :
//	历史记录 : 
//	2014.6.19  zhj  修改添加测量点时用户类号的显示方式，兼容河南定义
///////////////////////////////////////////////////////////////
#include "Flats.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#if(LCD_SHOW_MODE==LSM_STD)
extern BOOL bWeiHuRouter;
extern void CheckPass( FV_H fvh );
extern BYTE gbyPassOK;
extern BYTE byPubNum;
static void OnCreate(HPARA hPara);
static void OnBtnAsk(HPARA hPara);
void OnRuleSel(HPARA hObj);
void OnMeterTypeSel(HPARA hObj);
void OnSmallTypeSel(HPARA hObj);
void OnTouchaoTypeSel(HPARA hObj);
void ChoosePort(HPARA hObj);
static void OnBtnOk(HPARA hObj);
static WORD GetIdleMPNo(void);
void OnBaudSel(HPARA hObj);

//显示规约和表底层规约转换
typedef struct SHOW_DRIVER
{
	BYTE byShow;	//list下拉下标
	BYTE byDrive;	//对应METER参数
	char *szDesc;	//描述
}SHOW_DRIVER;

SHOW_DRIVER sdRule[] = 
{
	{0,  10,"97国标"},
	{1,  28,"07国标"},
#if(MTP_JC != NULLP)
	#if(LCD_EN)
	{2,  0,	"Sample"}
	#else
	{2,  0,	"交流采样"}
	#endif
#endif
};

SHOW_DRIVER sdPort[] = 
{
#if(LCD_EN)
 	{0,  3,	"PLC"},
	{1,  1,	"1#RS485"},
	{2,  2,	"2#RS485"},
 #if(MTP_JC!=NULLP)
	{3,  0,	"Sample Port"}
  #endif
#else
	{0,  3,	"载波无线口"},
	{1,  1,	"1#485端口"},
	{2,  2,	"2#485端口"},
#if(MTP_JC!=NULLP)
	{3,  0,	"交采端口"},
#endif
#endif
};	

SHOW_DRIVER sdType[] = 
{
#if(LCD_EN)
	{0,  0x50,	"Commen MP"},
	{1,  0x60,	"Transformer"},
	{2,  0x00,	"Default MP"},
	{3,  0x30,	"Business MP"},
#else
	{0,  0x50,	"普通用户"},
	{1,  0x60,	"公变用户"},
	{2,  0x00,	"默认类型"},
	{3,  0x30,	"三相工商户"},
	{4,  0x40,	"单相工商户"},
#endif
};
SHOW_DRIVER smType[] = 
{
#if(MUSER == MAR_HE_NAN)	//zhj 2014.6.19
	{0,  0x01,	"小类1"},
	{1,  0x02,	"小类2"},
	{2,  0x03,	"小类3"},
	{3,  0x04,	"小类4"},
	{4,  0x05,	"小类5"},
#else
	{0,  0x00,	"默认采集项1"},
	{1,  0x01,	"单相采集项"},
	{2,  0x02,	"三相采集项"},
	{3,  0x03,	"测试项"},
#endif
};
SHOW_DRIVER sdTouchao[] = 
{
	{0,  0x00,	"是"},
	{1,  0x01,	"否"},
};
static char  BMeteraddress[13];
static char  BCLLAddress[13];
static char  BMpNo[5];
#if(MTP_JC==NULLP)
static TListCtrl lsPorts ={0,3};
static TListCtrl lsRule={0,2};
#else
static TListCtrl lsPorts ={0,4};
static TListCtrl lsRule={0,3};
#endif
static TListCtrl lsMeterType={0,5};
TListCtrl lsBaud={0,8};
#if(MUSER == MAR_HE_NAN)	//zhj 2014.6.19
static TListCtrl lsSmallType={0,5};
#else
static TListCtrl lsSmallType={0,4};
#endif
static TListCtrl lsTouChao = {0,2};
const WIN_STRUCT g_wsAMP[] = 
{
	{CT_STATIC, 0|PS_ROW_CENT,1,0, "测量点号", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_DIT,	0,9,10, NULLP,	NULLP, NULLP, BMpNo, 4},

	{CT_STATIC, 2|PS_ROW_CENT,0,0, "表地址", NULL, NULL, NULL, 0},
	{CT_EDIT|CT_E_DIT,	2,6,13, NULL,	NULL, NULL, BMeteraddress, 12},
	
	{CT_STATIC,4|PS_ROW_CENT,0,0, "通讯速率", NULL, NULL, NULL, 0},
	{CT_LISTCTRL,	4,9,10, NULL, &lsBaud, OnBaudSel, NULL, 0},

	{CT_STATIC, 6|PS_ROW_CENT,0,0, "通讯端口", NULL, NULL, NULL, 0},
	{CT_LISTCTRL,	6,9,10, NULL,	&lsPorts, ChoosePort, NULL, 0},

	{CT_STATIC, 8|PS_ROW_CENT,0,0, "通讯规约", NULL, NULL, NULL, 0},
	{CT_LISTCTRL,	8,9,10, NULL,	&lsRule, OnRuleSel, NULL, 0},

	{CT_PAGE,0,0,0,NULLP,NULLP,NULLP,NULLP,0},
	
	{CT_STATIC, 0|PS_ROW_CENT,0,0, "采集器", NULL, NULL, NULL, 0},
	{CT_EDIT|CT_E_DIT,0,6,13, NULL,	NULL,NULL,  BCLLAddress, 12},

	{CT_STATIC, 2|PS_ROW_CENT,0,0, "用户大类", NULL, NULL, NULL, 0},
	{CT_LISTCTRL,2,8,11, NULL,	&lsMeterType,OnMeterTypeSel, NULL, 0},

	{CT_STATIC, 4|PS_ROW_CENT,0,0, "用户小类", NULL, NULL, NULL, 0},
	{CT_LISTCTRL,4,8,11, NULL,	&lsSmallType,OnSmallTypeSel, NULL, 0},

	{CT_STATIC, 6|PS_ROW_CENT,0,0, "是否投抄", NULL, NULL, NULL, 0},
	{CT_LISTCTRL,6,8,11, NULL,	&lsTouChao,OnTouchaoTypeSel, NULL, 0},

	{CT_BTN_OK,	8,3,6,	"加表",	NULL,	OnBtnOk,	NULL,	0},
	{CT_BTN_CANCEL,	8,11,6,	"取消",	NULL,	NULL,		NULL,	0},
};

void AddMeterPara(HPARA hUser)
{
TWin *pWin;
TDCCfg *p;
TSysCfg *pSysCfg=&gSysCfg;

	if((gbyPassOK == 0)&&(pSysCfg->dwLcdPass!=0xFFFFFFFF))
	{
		CheckPass( AddMeterPara );
		return;
	}
	pWin=WinOpenOnDesk();
	CHECKPTR0(pWin);
	p=&pWin->iCfg;
	p->fOnCreate = OnCreate;

	SetWinStruct(p, g_wsAMP, ArraySize(g_wsAMP), 2|MASK_PAGE_SHOW );
	SetLineInfoEx(FONT16,8, p);
	WinOnActive(pWin);
}

void OnCreate(HPARA hPara)
{
WORD wMPNo=0;

	//测量点号
	wMPNo	= GetIdleMPNo();
	if(wMPNo > MAX_MP_NUM)
	{
		WinClose();
#if(LCD_EN)
		MsgBox("警告:","没有空余测量点号!!!");
#else
	    MsgBox("ERROR:","No Empty Num!!!");
#endif
		return;
	}
	DF_sprintf(BMpNo,"%d",wMPNo);
    //表计地址
	memset(&BMeteraddress,0,sizeof(BMeteraddress));
	//规约列表  
	lsRule.nSelectID	= 1;
   //端口号	
    lsPorts.nSelectID	= 0;
	//波特率
	lsBaud.nSelectID	= 3;
	//表类型
    lsMeterType.nSelectID = 0;
	//采集器地址
	memset(&BCLLAddress,0,sizeof(BCLLAddress));
}

//将字符串表地址转换为WORDDWORD BCD码
void TransMeterAddr( const char *szAddr, WORD *rAddrEx, DWORD *rAddr )
{
int nLen, i;
WORD wAddrEx = 0;
DWORD dwAddr =0;

	CHECKPTR0(rAddrEx);
	CHECKPTR0(rAddr);
	CHECKPTR0(szAddr);

	nLen = strlen(szAddr);
	for(i=0;i<min(nLen,8);i++)
	{
		dwAddr += ((szAddr[nLen-i-1]-'0')<<(4*i));
	}
	for(i=8;i<nLen;i++)
	{
		wAddrEx += ((szAddr[nLen-i-1]-'0')<<(4*(i-8)));
	}
	*rAddrEx = wAddrEx;
	*rAddr = dwAddr;
}

//将字符串表地址转换集中器 BCD码
void TransCLLAddr( const char *szAddr, BYTE *rCLLAddr, DWORD dwCLLSize )
{
	int nLen, i;

	CHECKPTR0(szAddr);
	CHECKPTR0(rCLLAddr);
	
	memset( rCLLAddr, 0, dwCLLSize );
	nLen=strlen(szAddr);
	for(i=0;i<nLen;i++)
	{
		if (i%2)
		{
			rCLLAddr[i/2] |= (szAddr[nLen-i-1]-'0')<<4;
		}
		else
			rCLLAddr[i/2] = szAddr[nLen-i-1]-'0';
	}
}

//液晶修改表，没有此测量点则增加
BOOL LCD_ModifyMeter(WORD wMPNo, char *szMeterAddr, char *szCLLAddr, int nRule, int nPort, int nType,int nSmall,int ntc,BOOL addFlag)
{
UMPCfg Cfg;
DWORD dwAddr;
WORD wAddrEx;
TMP *pMP;
	
	memset(&Cfg,0,sizeof(UMPCfg));
	//表地址
	TransMeterAddr( szMeterAddr, &wAddrEx, &dwAddr );
	//采集器地址
	TransCLLAddr( szCLLAddr, Cfg.Met.byCHLAddr, 6 );
	//表计通讯规约
	//用户类型
	Cfg.Met.byUserType = (sdType[nType].byDrive|smType[nSmall].byDrive);
	Cfg.Met.wDrvID	= sdRule[nRule].byDrive;
	Cfg.Met.byRunOrStop = sdTouchao[ntc].byDrive;
	switch(lsBaud.nSelectID)
	{
	default: Cfg.Met.dwBaud	= 1200;	break;
	case  0: Cfg.Met.dwBaud	= 300;	break;
	case  1: Cfg.Met.dwBaud	= 600;	break;
	case  3: Cfg.Met.dwBaud	= 2400;	break;
	case  4: Cfg.Met.dwBaud	= 4800;	break;
	case  5: Cfg.Met.dwBaud	= 9600;	break;
	}

	Cfg.Met.wAddrEx	= wAddrEx;
	Cfg.Met.dwAddr	= dwAddr;

	Cfg.Met.byPortNo= sdPort[nPort].byDrive;
	Cfg.Met.wNo	= GetMetIdleNo(wMPNo);
	Cfg.Met.byFvNum	= 4;
	Cfg.Met.byBits_Dec = 2;
	Cfg.Met.byBits_Int = 6;
	pMP	= pGetMP(wMPNo);
	if(Cfg.Met.wDrvID==0x00) 
		pMP->byType=MP_SAMPLE;
	else
		pMP->byType=MP_METER;
	if( (pMP->byType != MP_SAMPLE)&&(pMP->byType != MP_METER) )
		return FALSE;
	if( addFlag )
	{
		pMP->byValid=1;
		if( 0xFFFF==GetJCMPNo() && (pMP->byType==MP_SAMPLE) )
		{			
			return sys_AddMP(wMPNo,pMP->byType,&Cfg) ;
		}
		if( (byPubNum >(MAX_MULTIMETER_NUM-2)) && ( (Cfg.Met.byUserType==0x60) || (Cfg.Met.byUserType==0x10) || (Cfg.Met.byUserType==0x20) || ((Cfg.Met.byUserType==0x00)&&(Cfg.Met.byPortNo>0 && Cfg.Met.byPortNo<4)) ) )
		{
			pMP->byValid=0;
#if(LCD_EN)
			MsgBox("ERROR", "PUBLIC METER NUM!!");
#else
			MsgBox("警告", "公变数量错误!!");
#endif
			MySleep(2000);
			WinClose();
			return TRUE;
		}
		if ( (0xFFFF!=GetJCMPNo()) && (pMP->byType==MP_SAMPLE) )
		{//已有交采
			pMP->byValid=0;
#if(LCD_EN)
			MsgBox("ERROR", "Sample Exits!!");
#else
			MsgBox("警告", "交采已存在!!");
#endif
			MySleep(2000);
			WinClose();
			return TRUE;
		}
	}	
	if( sys_AddMP(wMPNo,pMP->byType,&Cfg) )
	{
		WriteMPCfgs();
	#if(MOS_LINUX)
		sync();
	#endif
	}
	else
		return FALSE;
	return TRUE;
}
void OnBtnAsk(HPARA hPara)
{
	AckMsgBox("提示", "请确认保存修改",OnBtnOk,  NULL, NULL, NULL);
}
void OnBtnOk(HPARA hObj)
{
WORD wMPNo = a2i( BMpNo, strlen(BMpNo) );
TMP *pMP=pGetMP(wMPNo);
	
	if(NULLP == pMP)
	{
#if(LCD_EN)
		MsgBox( "Note","Invalid MPNo!!!" );
#else
		MsgBox( "提示","测量点输入无效!!!" );
#endif
		return;
	}
	if(pMP->byValid )
	{
#if(LCD_EN)
		MsgBox( "Note","Invalid MPNo!!!" );
#else
		MsgBox( "提示","该测量点已占用!!!" );
#endif
		return;
	}
	if( !LCD_ModifyMeter(wMPNo, BMeteraddress, BCLLAddress, 
		lsRule.nSelectID, lsPorts.nSelectID,lsMeterType.nSelectID,lsSmallType.nSelectID,lsTouChao.nSelectID,TRUE) )
	{
		WinClose();
	#if(LCD_EN)
		MsgBox( "Info","Set Failure!" );	
	#else
		MsgBox( "提示","设置失败!" );	
	#endif
	}
	else
		WinClose();
}
//////////////////////////////////////////////////////////////////////////
void OnRuleSel(HPARA hObj)
{
	TListInfo *p=(TListInfo *)hObj;
	p->pszMsg = sdRule[p->nSelectID].szDesc;
}

//////////////////////////////////////////////////////////////////////////
void OnMeterTypeSel(HPARA hObj)
{
	TListInfo *p=(TListInfo *)hObj;	
	p->pszMsg = sdType[p->nSelectID].szDesc;
}
void OnSmallTypeSel(HPARA hObj)
{
	TListInfo *p=(TListInfo *)hObj;	
	p->pszMsg = smType[p->nSelectID].szDesc;
}

void OnTouchaoTypeSel(HPARA hObj)
{
	TListInfo *p=(TListInfo *)hObj;	
	p->pszMsg = sdTouchao[p->nSelectID].szDesc;
}
//////////////////////////////////////////////////////////////////////////
void ChoosePort(HPARA hObj)
{
	TListInfo *p=(TListInfo *)hObj;	
	p->pszMsg = sdPort[p->nSelectID].szDesc;
}
//////////////////////////////////////////////////////////////////////////
BYTE GetShowByDrive(WORD byDrive, BYTE byType)
{
	int i;
	switch(byType)
	{
	case 0:
		for ( i=0; i<ArraySize(sdRule); ++i )
		{
			if (sdRule[i].byDrive == byDrive)
			{
				return sdRule[i].byShow;
			}
		}
		break;
	case 1:
		for ( i=0; i<ArraySize(sdPort); ++i )
		{
			if (sdPort[i].byDrive == byDrive)
			{
				return sdPort[i].byShow;
			}
		}
		break;
	case 2:
		for ( i=0; i<ArraySize(sdType); ++i )
		{
			if (sdType[i].byDrive == byDrive)
			{
				return sdType[i].byShow;
			}
		}
		break;
	case 3:
		for ( i=0; i<ArraySize(smType); ++i )
		{
			if (smType[i].byDrive == byDrive)
			{
				return smType[i].byShow;
			}
		}
		break;
	case 4:
		for ( i=0; i<ArraySize(sdTouchao); ++i )
		{
			if (sdTouchao[i].byDrive == byDrive)
			{
				return sdTouchao[i].byShow;
			}
		}
		break;
	}
	return 0;
}
//////////////////////////////////////////////////////////////////////////
BYTE GetDriveByShow(BYTE byShow, BYTE byType)
{
	int i;
	switch(byType)
	{
	case 0:
		for ( i=0; i<ArraySize(sdRule); ++i )
		{
			if (sdRule[i].byShow == byShow)
			{
				return sdRule[i].byDrive;
			}
		}
		break;
	case 1:
		for ( i=0; i<ArraySize(sdPort); ++i )
		{
			if (sdPort[i].byShow == byShow)
			{
				return sdPort[i].byDrive;
			}
		}
		break;
	case 2:
		for ( i=0; i<ArraySize(sdType); ++i )
		{
			if (sdType[i].byShow == byShow)
			{
				return sdType[i].byDrive;
			}
		}
		break;
	}
	return 0;
}
//////////////////////////////////////////////////////////////////////////
char* GetShowDesc( WORD byShow, BYTE byType )
{
	int i;
	switch(byType)
	{
	case 0:
		for ( i=0; i<ArraySize(sdRule); ++i )
		{
			if (sdRule[i].byShow == byShow)
			{
				return sdRule[i].szDesc;
			}
		}
		break;
	case 1:
		for ( i=0; i<ArraySize(sdPort); ++i )
		{
			if (sdPort[i].byShow == byShow)
			{
				return sdPort[i].szDesc;
			}
		}
		break;
	case 2:
		for ( i=0; i<ArraySize(sdType); ++i )
		{
			if (sdType[i].byShow == byShow)
			{
				return sdType[i].szDesc;
			}
		}
		break;
	}
	return "\0";
}

///////////////////////////////////////////////////////////////
//	函 数 名 : GetIdleMPNo
//	函数功能 : 从系统中获得一个空余的测量点号
//	处理过程 : 
//	备    注 : 
//	作    者 : jjy
//	时    间 : 2011年4月27日
//	返 回 值 : WORD
//	参数说明 : void
///////////////////////////////////////////////////////////////
WORD GetIdleMPNo(void)
{
WORD wNo; 
TMP *pMP;

   for(wNo=MP_STARTNO;wNo<MAX_MP_NUM;wNo++)
   {
        pMP = pGetMP(wNo);
		if(pMP->byValid == TRUE)
			continue;
         return wNo;
   }
   return 0xFFFF;
}

void OnBaudSel(HPARA hObj)
{
TListInfo *p=(TListInfo *)hObj;

	switch(p->nSelectID)
	{
	case 0:	p->pszMsg = "300";	break;
	case 1:	p->pszMsg = "600";	break;
	case 2:	p->pszMsg = "1200";	break;
	case 3:	p->pszMsg = "2400";	break;
	case 4:	p->pszMsg = "4800";	break;
	case 5:	p->pszMsg = "9600";	break;
	case 6:	p->pszMsg = "19200";	break;
	}
}
#endif
