///////////////////////////////////////////////////////////////
//	文 件 名 : Std_SetJLPara_CSG.c  
//	文件功能 : 设置级联参数
//	作    者 : 孙宏伟
//	创建时间 : 2015年3月4日
//	项目名称 ：版本管理
//	操作系统 : 
//	备    注 : 
//	历史记录 : 
///////////////////////////////////////////////////////////////
#include "Flats.h"
#if(LCD_SHOW_MODE==LSM_CSG_CON)
extern BYTE gbyPassOK;
extern void CheckPass( FV_H fvh );
extern BOOL sys_CSGJLCfgRead(DWORD dwFlag,DWORD *pPara);
extern DWORD Ascii2Hex(char *str, int nLen);
static void OnBtnOk(HPARA hObj);
static void OnCreate(HPARA hPara);
static void OnDestroy(HPARA hPara);
static char JLWait[3],JLCtrl[3],JLCT[5],JLPT[5],JLMaster[13],JLSlave[13],JLAddr[4][13];

const WIN_STRUCT g_wsSJL[] = 
{
	{CT_STATIC, 0|PS_ROW_CENT,0,0, "从终端1", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_HEX|CT_E_FIX,0,7,13, NULLP,	NULLP, NULLP, JLAddr[0], 12},
	{CT_STATIC, 2|PS_ROW_CENT,0,0, "从终端2", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_HEX|CT_E_FIX,2,7,13, NULLP,	NULLP, NULLP, JLAddr[1], 12},
	{CT_STATIC, 4|PS_ROW_CENT,0,0, "从终端3", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_HEX|CT_E_FIX,4,7,13, NULLP,	NULLP, NULLP, JLAddr[2], 12},	
	{CT_STATIC, 6|PS_ROW_CENT,0,0, "从终端4", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_HEX|CT_E_FIX,6,7,13, NULLP,	NULLP, NULLP, JLAddr[3], 12},
	{CT_STATIC, 8|PS_ROW_CENT,0,0, "主终端:", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_HEX|CT_E_FIX,8,7,13, NULLP,	NULLP, NULLP, JLMaster, 12},
	{CT_STATIC, 10|PS_ROW_CENT,0,0, "被  抄:", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_HEX|CT_E_FIX,10,7,13, NULLP,	NULLP, NULLP, JLSlave, 12},
	
	{CT_PAGE,	0,0,0,  NULLP,	NULLP, NULLP, NULLP, 0},
	
	{CT_STATIC, 0|PS_ROW_CENT,1,0, "等待超时", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_DIT,0,10,5, NULLP,	NULLP, NULLP, JLWait, 2},
	{CT_STATIC, 0|PS_ROW_CENT,17,3, "秒", NULLP, NULLP, NULLP, 0},
	
	{CT_STATIC, 2|PS_ROW_CENT,1,0, "控制超时", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_DIT,2,10,5, NULLP,	NULLP, NULLP, JLCtrl, 2},
	{CT_STATIC, 2|PS_ROW_CENT,17,3, "秒", NULLP, NULLP, NULLP, 0},
	
	{CT_STATIC, 4|PS_ROW_CENT,1,0, "C T 倍率", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_DIT,4,10,5, NULLP,	NULLP, NULLP, JLCT, 4},

	{CT_STATIC, 6|PS_ROW_CENT,1,0, "P T 倍率", NULLP, NULLP, NULLP, 0},
	{CT_EDIT|CT_E_DIT,6,10,5, NULLP,	NULLP, NULLP, JLPT, 4},
	
	{CT_BTN_OK,	9,PS_WIN_CENT|PS_FORWAD|4,6, "设置", NULLP, OnBtnOk, NULLP, 0},
	{CT_BTN_CANCEL,	9,PS_WIN_CENT|4,6, "取消",NULLP, NULLP, NULLP, 0},
};

void SetJLPara(HPARA hUser)
{
TWin *pWin;
TDCCfg *p;
TSysCfg *pSysCfg=&gSysCfg;

	pWin=WinOpenOnDesk();
	if(NULLP==pWin)
		return ;
	SetCanAutoClose(FALSE);	
	p=&pWin->iCfg;
	p->fOnCreate = OnCreate;
	p->fOnDestroy = OnDestroy;
	SetLineInfoEx(FONT16, 4, p );
	SetWinStruct( p, g_wsSJL, ArraySize(g_wsSJL), 3 );
	WinOnActive(pWin);
}

void OnCreate(HPARA hPara)
{
TSysCfg *pSys=&gSysCfg;
int nNum = 0;
DWORD dwFlag=0xFFFF,dwPara[16]={0};
	
	memset(JLWait,0,sizeof(JLWait));
	memset(JLCtrl,0,sizeof(JLCtrl));
	memset(JLMaster,0,sizeof(JLMaster));
	memset(JLSlave,0,sizeof(JLSlave));
	memset(JLCT,0,sizeof(JLCT));
	memset(JLPT,0,sizeof(JLPT));
	memset(JLAddr,0,sizeof(JLAddr));
	
	sys_CSGJLCfgRead(dwFlag,dwPara);
	for (nNum=0;nNum<4;nNum++)
	{
			DF_sprintf(JLAddr[nNum],"%06X%06X",dwPara[nNum+6],dwPara[nNum]);
	}

	DF_sprintf(JLMaster,"%06X%06X",dwPara[10],dwPara[4]);
	DF_sprintf(JLSlave ,"%06X%06X",dwPara[11],dwPara[5]);

	DF_sprintf(JLWait,"%02d",dwPara[12]);
	DF_sprintf(JLCtrl,"%02d",dwPara[13]);

	dwPara[14] = (dwPara[14]<1)? 1:dwPara[14];
	dwPara[15] = (dwPara[15]<1)? 1:dwPara[15];
	DF_sprintf(JLCT,"%04d",dwPara[14]);
	DF_sprintf(JLPT,"%04d",dwPara[15]);	
}

void OnBtnOk(HPARA hObj)
{
TSysCfg *pSys=&gSysCfg;
int i=0,j=0;
DWORD dwFlag=0xFFFF,dwPara[16]={0};

	for(i=0;i<4;i++)
	{
		dwPara[i+6]	= Ascii2Hex(&JLAddr[i][0],6);
		dwPara[i]	= Ascii2Hex(&JLAddr[i][6],6);
	}

	dwPara[10]	=	Ascii2Hex(&JLMaster[0],6);
	dwPara[4]	=	Ascii2Hex(&JLMaster[6],6);
		
	dwPara[11]	=	Ascii2Hex(&JLSlave[0],6);
	dwPara[5]	=	Ascii2Hex(&JLSlave[6],6);
	
	dwPara[12]  = a2i(JLWait,strlen(JLWait));
	if ((dwPara[12]<0) || (dwPara[12]>99))
	{
		dwPara[12] = 20;
	}
	dwPara[13]  = a2i(JLCtrl,strlen(JLCtrl));
	if ((dwPara[13]<0) || (dwPara[13]>255))
	{
		dwPara[13] = 20;
	}
	dwPara[14]  = a2i(JLCT,strlen(JLCT));
	dwPara[15]  = a2i(JLPT,strlen(JLPT));
	sys_CSGJLCfgWrite(dwFlag,dwPara);
}

void OnDestroy(HPARA hPara)
{
	SetCanAutoClose(TRUE);
}
#endif//#if(LCD_SHOW_MODE==LSM_CSG)