///////////////////////////////////////////////////////////////
//	文 件 名 : SetTeSetMacAddr.c 
//	文件功能 : 设置终端MAC地址
//	作    者 : 孙宏伟
//	创建时间 : 
//	项目名称 ：版本管理
//	操作系统 : 
//	备    注 : 
//	历史记录 : 
///////////////////////////////////////////////////////////////
#include "Flats.h"
#if(MD_CSG2015)
#include "../../LCDcfg.h"
static char BMACAddress[13];
static void OnCreate(HPARA hPara);
static void OnDestroy(HPARA hPara);
extern BOOL sys_SysParaWrite(WORD wFlag,DWORD *pPara);
extern BOOL sys_SysParaRead(WORD wFlag,DWORD *pPara);
static void OnBtnAddr(HPARA hObj);
extern DWORD Ascii2Hex(char *str, int nLen);

const WIN_STRUCT g_wsMAC[] = 
{
	{CT_STATIC, 2|PS_ROW_CENT,PS_WIN_CENT,0, "终端MAC地址设置", NULLP, NULLP, NULLP, 0},


	//{CT_STATIC, 8|PS_ROW_CENT,1,0, "MAC地址", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_HEX,	5,PS_WIN_CENT,13, NULLP,	NULLP, NULLP, BMACAddress, 12},

	{CT_BTN,	10,PS_WIN_CENT|PS_FORWAD|4,6, "确定", NULLP, OnBtnAddr, NULLP, BTN_MOD_ADDR},
	{CT_BTN_CANCEL,	10,PS_WIN_CENT|4,6, "取消",NULLP, NULL, NULLP, 0},
};

void SetMAClNo(HPARA hUser)
{
TWin *pWin = WinOpenOnDesk();
TDCCfg *p;

	CHECKPTR0(pWin);
   	SetCanAutoClose(FALSE);	
	p=&pWin->iCfg;
	p->fOnDestroy = OnDestroy;
	p->fOnCreate = OnCreate;
	SetWinStruct(p, g_wsMAC, ArraySize(g_wsMAC),1);
	WinOnActive(pWin);
}

void OnCreate(HPARA hPara)
{
WORD wFlag = 0;
DWORD dwAddr[2]= {0};
	wFlag = BIT12|BIT13;
	if (sys_SysParaRead(wFlag,dwAddr))
	{
		DF_sprintf(BMACAddress,"%04X%08X",dwAddr[1],dwAddr[0]);
	}
	else
	{
		DF_sprintf(BMACAddress,"000000000000");
	}
}

void OnDestroy(HPARA hPara)
{
	SetCanAutoClose(TRUE);
}

void OnBtnAddr(HPARA hObj)
{
WORD wFlag = 0;
DWORD dwAddr[2]= {0};

	wFlag = BIT12|BIT13;
	//行政区码
	dwAddr[0] = Ascii2Hex(&BMACAddress[4],8);
	dwAddr[1] = Ascii2Hex(&BMACAddress[0],4);

	if (sys_SysParaWrite( wFlag,dwAddr))
	{
		MsgBox("提示","修改成功!");
		MySleep(1500);
		WinClose();//关闭提示窗口
	}
	else
	{
		MsgBox("提示","修改失败!");
		MySleep(1500);
	}
	WinClose();//关闭提示窗口
}

#endif
