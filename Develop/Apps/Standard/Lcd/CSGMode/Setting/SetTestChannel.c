///////////////////////////////////////////////////////////////
//	文 件 名 : SetTestChannel.c 
//	文件功能 : 测试通道设置
//	作    者 : 孙宏伟
//	创建时间 : 2015年3月4日
//	项目名称 ：版本管理
//	操作系统 : 
//	备    注 : 
//	历史记录 : 
///////////////////////////////////////////////////////////////
#include "Flats.h"
#if(MD_CSG2015)
#include "../../LCDcfg.h"
static void OnCreate(HPARA hPara);
static void OnPortSlt(HPARA hObj);
static void OnBaudSlt(HPARA hObj);
static void OnStopSlt(HPARA hObj);
static void OnDataSlt(HPARA hObj);
static void OnChkSlt(HPARA hObj);
static void OnFuncSlt(HPARA hObj);
static void OnBtnOk(HPARA hObj);
extern BOOL sys_GetDwnPortCfg(BYTE byPortNo,TPortSetCfg *pCfg);
extern BOOL sys_CfgDwnPort(BYTE byPortNo,BYTE byPortContrl,DWORD dwPortRate,BYTE byFunc);
static TListCtrl lsPort={0,2},lsFunc = {0,4},lsBaud={0,7},lsStop={0,3},lsData={0,4},lsChk={0,3};
static BYTE byNo;

const WIN_STRUCT g_wsTC[] = 
{
	{CT_STATIC, 1|PS_ROW_CENT,0,0, "波特率:", NULLP, NULLP, NULLP, 0},
	{CT_LISTCTRL,1,7,11, NULLP,	&lsBaud, OnBaudSlt, NULLP, 0},
	{CT_STATIC, 3|PS_ROW_CENT,0,0, "停止位:", NULLP, NULLP, NULLP, 0},
	{CT_LISTCTRL,3,7,11, NULLP,	&lsStop, OnStopSlt, NULLP, 0},
	{CT_STATIC, 5|PS_ROW_CENT,0,0, "数据位:", NULLP, NULLP, NULLP, 0},
	{CT_LISTCTRL,5,7,11, NULLP,	&lsData, OnDataSlt, NULLP, 0},
	{CT_STATIC, 7|PS_ROW_CENT,0,0, "校验位:", NULLP, NULLP, NULLP, 0},
	{CT_LISTCTRL,7,7,11, NULLP,	&lsChk, OnChkSlt, NULLP, 0},
	{CT_STATIC, 9|PS_ROW_CENT,0,0, "功  能:", NULLP, NULLP, NULLP, 0},
	{CT_LISTCTRL,9,7,11, NULLP,	&lsFunc, OnFuncSlt, NULLP, 0},

	{CT_BTN,	12,PS_WIN_CENT|PS_FORWAD|4,6, "确定", NULLP, OnBtnOk, NULLP, BTN_MOD_TC},
	{CT_BTN_CANCEL,	12,PS_WIN_CENT|4,6, "取消",NULLP, NULL, NULLP, 0},
};

void SetTestChanel(HPARA hUser)
{
TWin *pWin = WinOpenOnDesk();
TDCCfg *p;

	CHECKPTR0(pWin);
	byNo = (BYTE)hUser;
	p=&pWin->iCfg;
	p->fOnCreate = OnCreate;
	SetWinStruct(p, g_wsTC, ArraySize(g_wsTC),1);
	WinOnActive(pWin);
}
void OnCreate(HPARA hPara)
{
TPortSetCfg pPortCfg;
BYTE byOffset=0;
int iOff;	
	if (sys_GetDwnPortCfg(byNo,&pPortCfg))
	{
		lsFunc.nSelectID = (int)pPortCfg.byFunc;
		//lsBaud.nSelectID = (pPortCfg.dwPortRate <=0)? 3:((int)(pPortCfg.dwPortRate/300-1));
		
		byOffset = (pPortCfg.dwPortRate <=0)? 3:((int)(pPortCfg.dwPortRate/300));
		for ( iOff = 0;iOff<16;iOff++)
		{
			if ((byOffset>>iOff) == 0)
			{
				lsBaud.nSelectID = ((iOff-1)>=0)?(iOff-1):0;
				break;
			}
		}
		lsData.nSelectID = (int)(pPortCfg.byPortContrl&0x03);
		if (pPortCfg.byPortContrl&BIT3)
		{
			if (pPortCfg.byPortContrl & BIT2)
			{
				lsChk.nSelectID = 2;
			}
			else
			{
				lsChk.nSelectID = 1;
			}
		}
		else
		{
			lsChk.nSelectID = 0;
		}
		lsStop.nSelectID = (int)((pPortCfg.byPortContrl & 0x30)>>4);
	}
	else
	{
		lsFunc.nSelectID = 0;
		lsBaud.nSelectID = 3;
		lsChk.nSelectID  = 1;
		lsData.nSelectID = 3;
		lsStop.nSelectID = 0;

	}
}


void OnBtnOk(HPARA hObj)
{
BYTE byFunc,byPortCtl,byTmp = 0;
DWORD dwRate;
	
	byFunc = (BYTE)lsFunc.nSelectID;
	byPortCtl = (BYTE)(lsData.nSelectID);//数据位  0~3 ：5~8
	switch(lsChk.nSelectID)
	{
	case 0:		byTmp = 0;	break;
	case 1:		byTmp = 2;	break;
	case 2:		byTmp = 3;	break;
	}
	byPortCtl |= byTmp<<2;				//校验位  0~2 ： 无 偶 奇
	byTmp = (BYTE)lsStop.nSelectID;
	byPortCtl |= byTmp<<4;
	dwRate = (DWORD)((1<<lsBaud.nSelectID)*300);
		//(DWORD)((lsBaud.nSelectID+1)*300);

	if (sys_CfgDwnPort(byNo,byPortCtl,dwRate,byFunc))
	{
		MsgBox("提示","保存成功!");
		MySleep(1500);
		WinClose();
		WinClose();
	}
	else
	{
		MsgBox("提示","保存成功!");
		MySleep(1500);
		WinClose();
	}
	WinClose();
}


void OnPortSlt(HPARA hObj)
{
TListInfo *p=(TListInfo *)hObj;
	
	if (p->nSelectID)
	{
		p->pszMsg = "RS 485-II";
	}
	else
	{
		p->pszMsg = "RS 485-I";
	}

}
void OnBaudSlt(HPARA hObj)
{
TListInfo *p=(TListInfo *)hObj;
	
	switch(p->nSelectID)
	{
	case 0: p->pszMsg = "300";	break;
	case 1: p->pszMsg = "600";	break;
	case 2: p->pszMsg = "1200";	break;
	case 3: p->pszMsg = "2400";	break;
	case 4: p->pszMsg = "4800";	break;
	case 5: p->pszMsg = "9600";	break;
	case 6: p->pszMsg = "19200";break;
	}
}
void OnStopSlt(HPARA hObj)
{
TListInfo *p=(TListInfo *)hObj;
	
	switch(p->nSelectID)
	{
	case 0: p->pszMsg = "1位";	break;
	case 1: p->pszMsg = "1.5位";	break;
	case 2: p->pszMsg = "2位";	break;
	}
}
void OnDataSlt(HPARA hObj)
{
TListInfo *p=(TListInfo *)hObj;
	
	switch(p->nSelectID+5)
	{
	case 5: p->pszMsg = "5";	break;
	case 6: p->pszMsg = "6";	break;
	case 7: p->pszMsg = "7";	break;
	case 8: p->pszMsg = "8";	break;
	}
}
void OnChkSlt(HPARA hObj)
{
TListInfo *p=(TListInfo *)hObj;
	
	switch(p->nSelectID)
	{
	case 0: p->pszMsg = "无校验";	break;
	case 1: p->pszMsg = "偶校验";	break;
	case 2: p->pszMsg = "奇校验";	break;
	}
}
void OnFuncSlt(HPARA hObj)
{// 0-抄表,1-485总线级联,2-485被抄,3-485上传
TListInfo *p=(TListInfo *)hObj;
	
	switch(p->nSelectID)
	{
	case 0: p->pszMsg = "抄表";	break;
	case 1: p->pszMsg = "级联";	break;
	case 2: p->pszMsg = "被抄";	break;
	case 3: p->pszMsg = "上传";	break;
	}
}
#endif