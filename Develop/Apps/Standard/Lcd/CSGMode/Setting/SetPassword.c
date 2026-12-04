///////////////////////////////////////////////////////////////
//	文 件 名 : SetPassword.c 
//	文件功能 : 修改密码界面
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
static void OnBtnPass(HPARA hPara);
static void OnDestroy(HPARA hPara);
extern BYTE gbyPassOK;
extern void CheckPass( FV_H fvh );
static char BHostAddress[7],BConfirm[7];

const WIN_STRUCT g_wsSLP[] = 
{
	{CT_STATIC,		   0,  1,  0,  "请输入新密码:", NULL, NULL,		NULL,		  0},
	{CT_EDIT|CT_E_DIT, 3,  5,  10, NULL,			NULL, NULL,		BHostAddress, 6},
	{CT_STATIC,		   6,  1,  0,  "请再输入新密码:", NULL, NULL,		NULL,		  0},
	{CT_EDIT|CT_E_DIT, 9,  5,  10, NULL,			NULL, NULL,		BConfirm, 6},
	{CT_BTN,		   12, 3,  6,  "确定",			NULL, OnBtnPass,	NULL,		  BTN_MOD_PWD},
	{CT_BTN_CANCEL,	   12, 11, 6,  "取消",			NULL, NULL,		NULL,		  0},
};

void SetPass(HPARA hUser)
{
TWin *pWin;
TDCCfg *p;

	memset( BHostAddress,'\0', sizeof(BHostAddress) );
	memset( BConfirm,'\0', sizeof(BConfirm) );
	pWin=WinOpenOnDesk();
	if(NULL==pWin)
		return ;
	SetCanAutoClose(FALSE);	
	p=&pWin->iCfg;
	p->fOnDestroy = OnDestroy;
	pWin->ibKeepBackGround = TRUE;
	SetWinStruct( p, g_wsSLP, ArraySize(g_wsSLP), 1 );
	WinOnActive(pWin);
}
void OnDestroy(HPARA hPara)
{
	SetCanAutoClose(TRUE);
}

void OnBtnPass(HPARA hPara)
{
DWORD dwLcdPass;
DWORD HostAddress = 0;
int i,j,k1,k2;

	k1 = strlen( BHostAddress );
	k2 = strlen( BConfirm );
	if (k1!=k2)
	{
		MsgBox("提示","两次输入长度不一致!");
		MySleep(1500);
		WinClose();
		return;
	}
	for( i=0;i<k1;i++)
	{
		if (BHostAddress[i] != BConfirm[i])
		{
			MsgBox("提示","两次输入不一致!");
			MySleep(1500);
			WinClose();
			return;
		}
	}
	for( i=0;i<k1;i++)
	{
		HostAddress <<= 4;
		j = (int)(BHostAddress[i]);
		if( j > 0x39 )
		{
			j -= 0x57;
		}
		else
		{
			j -= 0x30;
		}
		HostAddress |= j;
	}
	dwLcdPass		= (HostAddress|(0xFFFFFFFF<<k1*4));
	sys_SysParaWriteEx(BIT1,&dwLcdPass);
	MsgBox("提示","修改成功!!!");
	MySleep(1500);
	WinClose();
	WinClose();
}
#endif