///////////////////////////////////////////////////////////////
//	文 件 名 : Std_CheckPass.c
//	文件功能 : 
//	作    者 : 赵红军
//	创建时间 : 2014年8月29日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 :
//	历史记录 : 
//	2014.8.29 zhj 根据工程反馈的用户意见，输入密码窗口预置6个0以简化操作
///////////////////////////////////////////////////////////////
#include "Flats.h"
#if(LCD_SHOW_MODE==LSM_STD)
extern BYTE gbyPassOK;
static void OnBtnOk(HPARA hObj);
static char BHostAddress[7];
static char szDesc[20];
static FV_H s_fvh = NULL;

const WIN_STRUCT g_wsCP[] = 
{
#if(LCD_EN)
	{CT_STATIC,			1,1, 0,		"Input password:",NULL,	NULL,	NULL,  0},
	{CT_EDIT|CT_E_DIT,	4,5,10,		NULL,		NULL,	NULL,	BHostAddress, 6},
	{CT_STATIC,	7,PS_WIN_CENT,10,	szDesc,		NULL,	NULL,	BHostAddress, 6},
	{CT_BTN,	10,3,6,	" OK ",	NULL,	OnBtnOk,	NULL,	0},
	{CT_BTN_CANCEL,10,11,7,	"Cancel",	NULL,	NULL,		NULL,	0},
#else
	{CT_STATIC,			1,1, 0,		"请输入密码:",NULL,	NULL,	NULL,  0},
	{CT_EDIT|CT_E_DIT,	4,5,10,		NULL,		NULL,	NULL,	BHostAddress, 6},
	{CT_STATIC,	7,PS_WIN_CENT,10,	szDesc,		NULL,	NULL,	BHostAddress, 6},
	{CT_BTN,	10,3,6,	"确定",	NULL,	OnBtnOk,	NULL,	0},
	{CT_BTN_CANCEL,10,11,6,	"取消",	NULL,	NULL,		NULL,	0},
#endif
};

void CheckPass( FV_H fvh )
{
TSysCfg *pSysCfg=&gSysCfg;
TWin *pWin;
TDCCfg *p;
	szDesc[0] = '\0';
	memset( BHostAddress,'\0', sizeof(BHostAddress) );
#if(MUSER == MAR_HU_BEI) // zhj 2014.8.29
	DF_sprintf(BHostAddress, "111111");
#else
	DF_sprintf(BHostAddress, "000000");
#endif
	if(gbyPassOK || (pSysCfg->dwLcdPass == 0xFFFFFFFF))
	{
		if ( fvh != NULL )
		{
			fvh(0);
		}
		return;
	}
	pWin=WinOpenOnDesk();
	if(NULL==pWin)
		return;
	p=&pWin->iCfg;
	s_fvh = fvh;

	SetWinStruct( p, g_wsCP, ArraySize(g_wsCP), 1 );
	WinOnActive(pWin);
}

void OnBtnOk(HPARA hPara)
{
TSysCfg *pSysCfg=&gSysCfg;
DWORD HostAddress = 0;
int nLen = strlen(BHostAddress);
DWORD passMask = 0xFFFFFFFF>>((8-nLen)*4);//密码掩码

	if( strcmp("620326",BHostAddress)==0 )
	{//超级密码
		gbyPassOK = 3;
	}
	else if( strcmp("626203",BHostAddress)==0 )
	{//查看密码
		DF_sprintf(szDesc,"%6X", (pSysCfg->dwLcdPass&0x00FFFFFF));
		return;
	}
	else
	{
		if( pSysCfg->dwLcdPass ==0x00000000 )
			pSysCfg->dwLcdPass = 0xFF000000;
		if( (pSysCfg->dwLcdPass&(~passMask)) != ~passMask )
		{//密码位数不对
			#if(LCD_EN)
				strcpy(szDesc,"PassWord Error!");
			#else
				strcpy(szDesc,"密码错误!");
			#endif
			return;
		}
		HostAddress = a2i(BHostAddress,nLen);
		HostAddress = DWBin2Bcd(HostAddress);
		if ( (pSysCfg->dwLcdPass&passMask) == HostAddress )
		{//如果用户密码和超级密码相同，取普通用户权限
			gbyPassOK = 1;
		}
	}
	if (gbyPassOK)
	{
		szDesc[0] = '\0';
		WinClose();
		if ( s_fvh != NULL )
		{
			s_fvh(0);
		}
		return;
	}
	#if(LCD_EN)
		strcpy(szDesc,"PassWord Error!");
	#else
		strcpy(szDesc,"密码错误!");
	#endif
}
#endif//#if(LCD_SHOW_MODE==LSM_1)
