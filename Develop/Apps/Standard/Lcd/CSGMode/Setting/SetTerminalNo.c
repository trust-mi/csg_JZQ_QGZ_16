///////////////////////////////////////////////////////////////
//	文 件 名 : SetTerminalNo.c 
//	文件功能 : 设置终端地址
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
static DWORD dwOldFKAddr; //当前终端地址
static char BDistrictCode[7];
static char BLocalAddress[7];
static void OnCreate(HPARA hPara);
static void OnDestroy(HPARA hPara);
extern void OnBtnAsk(HPARA hPara);
extern void ResetCollect_CSG(void);
extern BOOL sys_SysParaWrite(WORD wFlag,DWORD *pPara);
extern BOOL sys_SysParaRead(WORD wFlag,DWORD *pPara);
void OnBtnAddr(HPARA hObj);
DWORD Ascii2Hex(char *str, int nLen);

const WIN_STRUCT g_wsBH[] = 
{
	{CT_STATIC, 0|PS_ROW_CENT,PS_WIN_CENT,0, "终端编号设置", NULLP, NULLP, NULLP, 0},

	{CT_STATIC, 4|PS_ROW_CENT,1,0, "行政区码", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_DIT,	4,9,7, NULLP,	NULLP, NULLP, BDistrictCode, 6},

	{CT_STATIC, 8|PS_ROW_CENT,1,0, "终端地址", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_HEX,	8,9,7, NULLP,	NULLP, NULLP, BLocalAddress, 6},

	{CT_BTN,	12,PS_WIN_CENT|PS_FORWAD|4,6, "确定", NULLP, OnBtnAsk, NULLP, BTN_MOD_ADDR},
	{CT_BTN_CANCEL,	12,PS_WIN_CENT|4,6, "取消",NULLP, NULL, NULLP, 0},
};

void TerminalNo(HPARA hUser)
{
TWin *pWin = WinOpenOnDesk();
TDCCfg *p;

	CHECKPTR0(pWin);
   	SetCanAutoClose(FALSE);	
	p=&pWin->iCfg;
	p->fOnDestroy = OnDestroy;
	p->fOnCreate = OnCreate;
	SetWinStruct(p, g_wsBH, ArraySize(g_wsBH),1);
	WinOnActive(pWin);
}

void OnCreate(HPARA hPara)
{
WORD wFlag = 0;
DWORD dwAddr[2]= {0};
	wFlag = BIT5|BIT6;
	if (sys_SysParaRead(wFlag,dwAddr))
	{
		DF_sprintf(BDistrictCode,"%06d",dwAddr[0]);
		DF_sprintf(BLocalAddress,"%06X",dwAddr[1]);
		dwOldFKAddr	=	dwAddr[1];
	}
	else
	{
		DF_sprintf(BDistrictCode,"000000");
		DF_sprintf(BLocalAddress,"000000");
		dwOldFKAddr	=	0;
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

	wFlag = BIT5|BIT6;
	//行政区码
	dwAddr[0] = a2i(BDistrictCode,strlen(BDistrictCode));
	dwAddr[1] = Ascii2Hex(BLocalAddress,strlen(BLocalAddress));

	if (sys_SysParaWrite( wFlag,dwAddr))
	{
	#if(MT_MODULE == MT_DF6203_JZQ)		
		if(dwAddr[1] != dwOldFKAddr)
			ResetCollect_CSG(); //主节点地址变化重新抄表
	#endif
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

///////////////////////////////////////////////////////////////
//	函 数 名 : Ascii2Hex
//	函数功能 : Ascii码转换成16进制，并保存为Dword     
//	处理过程 : 
//	备    注 : 
//	作    者 : 孙宏伟
//	时    间 : 2015年3月28日
//	返 回 值 : DWORD	转换后得到的DWORD类型的值
//	参数说明 : char *str:	ASCII码的字符串 
//			   BYTE byLen:	字符串长度
///////////////////////////////////////////////////////////////
DWORD Ascii2Hex(char *str, int nLen)
{
char Hex[16]={'0','1','2','3','4','5','6','7','8','9','A','B','C','D','E','F'};
BYTE byI,byJ;
DWORD wVal=0;
char Ch;
	
	for(byI=0; byI<(BYTE)nLen; byI++)
	{
		Ch = str[byI];
		for(byJ=0; byJ<16; byJ++)
		{
			if(Hex[byJ] == Ch)
			{
				wVal = (wVal<<4)+byJ;
				break;
			}
		}
		if(byJ >= 16)
			wVal = 0;
	}
	return wVal;
}
#endif
