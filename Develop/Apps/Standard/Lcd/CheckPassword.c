///////////////////////////////////////////////////////////////
//	文 件 名 : CheckPassword.c 
//	文件功能 : 密码校验界面
//	作    者 : 赵红军
//	创建时间 : 2014年8月29日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 :
//	历史记录 : 
///////////////////////////////////////////////////////////////
#include "Flats.h"
#if(MD_CSG2015)
extern BYTE gbyPassOK;
static void OnBtnOk(HPARA hObj);
static char BHostAddress[7];
static char szDesc[20];
static FV_H s_fvh = NULL;
static BYTE byErrTime = 0;
const WIN_STRUCT g_wsCP[] = 
{
	{CT_STATIC,			1,	1,			0,	"请输入密码:",	NULL,	NULL,	NULL,			0},
	{CT_EDIT|CT_E_DIT,	4,	5,			10,	NULL,			NULL,	NULL,	BHostAddress,	6},
	{CT_STATIC,			7,	PS_WIN_CENT,10,	szDesc,			NULL,	NULL,	BHostAddress,	6},
	{CT_BTN,			10,	3,			6,	"确定",			NULL,	OnBtnOk,NULL,			0},
	{CT_BTN_CANCEL,		10,	11,			6,	"取消",			NULL,	NULL,	NULL,			0},
};

void CheckPass( FV_H fvh )
{
TSysCfg *pSysCfg=&gSysCfg;
TWin *pWin;
TDCCfg *p;
	szDesc[0] = '\0';
	memset( BHostAddress,'\0', sizeof(BHostAddress) );
	DF_sprintf(BHostAddress, "000000");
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
char szInfo[30];
	

	if ((byErrTime>4) && pSysCfg->byPwdFlag)
	{
		DF_sprintf(szInfo,"请%d小时后重试!",1+(60*60*24-(indw(MREG_Y2KSECS)-pSysCfg->dwPwdErrTime))/3600);
		MsgBox("提示",szInfo);
		MySleep(1500);
		WinClose();
		return;
	}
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
			MsgBox("提示","长度不够!");
			memset( BHostAddress,'\0', sizeof(BHostAddress) );
			DF_sprintf(BHostAddress, "000000");
			MySleep(1500);
			WinClose();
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
		pSysCfg->byPwdFlag = 0;
		pSysCfg->dwPwdErrTime = 0;
		szDesc[0] = '\0';
		WinClose();
		if ( s_fvh != NULL )
		{
			s_fvh(0);
		}
		return;
	}
	MsgBox("提示","密码错误!");
	byErrTime++;
	if (byErrTime>4)
	{
		pSysCfg->dwPwdErrTime = indw(MREG_Y2KSECS);
		pSysCfg->byPwdFlag = 1;
	}
	memset( BHostAddress,'\0', sizeof(BHostAddress) );
	DF_sprintf(BHostAddress, "000000");
	MySleep(1500);
	WinClose();
}
#endif