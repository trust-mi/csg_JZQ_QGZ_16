///////////////////////////////////////////////////////////////
//	文 件 名 : Std_TerminalNo.c
//	文件功能 : 
//	作    者 : 
//	创建时间 : 
//	项目名称 ：版本管理
//	操作系统 : 
//	备    注 : 
//	历史记录 : 
//	2014.5.28 zhj 湖北用户终端地址读设和显示用16进制
//	2014.6.18 zhj 对湖北用户终端地址以两种进制设置（孝感要求10进制、恩施和宜昌要求16进制）
///////////////////////////////////////////////////////////////
#include "Flats.h"
#if(LCD_SHOW_MODE==LSM_STD/* && GB_USER == GB_HU_BEI*/)
static WORD wOldFKAddr; //当前终端地址
static char BDistrictCode[5];
static char BLocalAddress[6];
extern BYTE gbyPassOK;
static void OnCreate(HPARA hPara);
static void OnDestroy(HPARA hPara);
void OnBtnAddr(HPARA hObj);
extern void OnBtnAsk(HPARA hPara);
extern void CheckPass( FV_H fvh );
extern void ResetCollect(void);
#if(MUSER == MAR_HU_BEI) //zhj 2014.6.18
static BYTE g_byHex;
#endif

const WIN_STRUCT g_wsBH[] = 
{
	{CT_STATIC, 0|PS_ROW_CENT,PS_WIN_CENT,0, "终端编号设置", NULLP, NULLP, NULLP, 0},

	{CT_STATIC, 4|PS_ROW_CENT,1,0, "行政区码", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_DIT,	4,9,10, NULLP,	NULLP, NULLP, BDistrictCode, 4},

	{CT_STATIC, 8|PS_ROW_CENT,1,0, "终端地址", NULLP, NULLP, NULLP, 0},
#if(MUSER == MAR_HU_BEI) //zhj 2014.6.18
	{CT_EDIT|CT_E_HEX,	8,9,10, NULLP,	NULLP, NULLP, BLocalAddress, 5},
#else
	{CT_EDIT|CT_E_DIT,	8,9,10, NULLP,	NULLP, NULLP, BLocalAddress, 5},
#endif

	{CT_BTN,	12,PS_WIN_CENT|PS_FORWAD|4,6, "确定", NULLP, OnBtnAsk, NULLP, 0},
	{CT_BTN_CANCEL,	12,PS_WIN_CENT|4,6, "取消",NULLP, NULL, NULLP, 0},
};

void TerminalNo(HPARA hUser)
{
	TWin *pWin = WinOpenOnDesk();
	TDCCfg *p;
    TSysCfg *pSysCfg=&gSysCfg;

#if(MUSER == MAR_HU_BEI) //zhj 2014.6.18
	g_byHex = (BYTE)hUser;
#else
	if((gbyPassOK == 0)&&(pSysCfg->dwLcdPass!=0xFFFFFFFF))
	{
		CheckPass( TerminalNo );
		return;
	}
#endif
#if(MUSER == MAR_HE_NAN)
	if(gbyPassOK != 3)	//超级密码除外
	{
		MsgBox("提示", " 操作受限!"); //zhj 2014.6.12 河南不允许现场更改逻辑地址
		return;
	}
#endif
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
TSysCfg *pSys=&gSysCfg;

	wOldFKAddr = pSys->dwFKAddr;
	DF_sprintf(BDistrictCode,"%04X",pSys->dwCityCode);
#if((MUSER == MAR_JIANG_SU) || (MUSER == MAR_SHAN_DONG) || (MUSER == MAR_ZHE_JIANG)) //zhj 2015.1.5
	DF_sprintf(BLocalAddress,"%04x",pSys->wFKAddr);
#elif(MUSER == MAR_HU_BEI) //zhj 2014.6.18
	if(g_byHex)
		DF_sprintf(BLocalAddress,"%04X",pSys->dwFKAddr);
	else
		DF_sprintf(BLocalAddress,"%05d",pSys->dwFKAddr);
#else
	DF_sprintf(BLocalAddress,"%05d",pSys->dwFKAddr);
#endif
}
void OnDestroy(HPARA hPara)
{
	SetCanAutoClose(TRUE);
}
// void OnBtnAsk(HPARA hPara)
// {
// 	AckMsgBox("确定", "确认修改地址?",OnBtnOk,  NULL, NULL, NULL);
//}
#if(MUSER == MAR_HU_BEI) //zhj 2014.6.18
WORD Ascii2Hex(char *str, BYTE byLen)
{
char Hex[16]={'0','1','2','3','4','5','6','7','8','9','A','B','C','D','E','F'};
BYTE byI,byJ;
WORD wVal=0;
char Ch;

	for(byI=0; byI<byLen; byI++)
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
void OnBtnAddr(HPARA hObj)
{
	int i,k;
	WORD DistrictCode=0;
	TSysCfg *pSys=&gSysCfg;
	DWORD IPAddress = 0;
	//行政区码
	k = strlen( BDistrictCode );
	for( i=0;i<k;i++)
	{
		DistrictCode <<= 4;
		DistrictCode |= (WORD)((int)(BDistrictCode[i] - 0x30));
	}
	pSys->dwCityCode	= DistrictCode;

#if((MUSER == MAR_JIANG_SU) || (MUSER == MAR_SHAN_DONG) || (MUSER == MAR_ZHE_JIANG)) //zhj 2014.1.5
	pSys->dwFKAddr	= WBin2Bcd(a2i( BLocalAddress, strlen(BLocalAddress) ));
#elif(MUSER == MAR_HU_BEI) //zhj 2014.6.18
	if(g_byHex)
		pSys->dwFKAddr	= Ascii2Hex( BLocalAddress, strlen(BLocalAddress) );
	else
		pSys->dwFKAddr	= a2i( BLocalAddress, strlen(BLocalAddress) );
#else
	pSys->dwFKAddr	= a2i( BLocalAddress, strlen(BLocalAddress) );
#endif
	if(pSys->dwFKAddr != wOldFKAddr)
		ResetCollect(); //主节点地址变化重新抄表
	WinClose();//关闭提示窗口
}
#endif
