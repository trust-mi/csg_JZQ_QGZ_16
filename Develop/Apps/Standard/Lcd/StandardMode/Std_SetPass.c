#include "Flats.h"
#if(LCD_SHOW_MODE==LSM_STD)

extern BYTE gbyPassOK;
extern void CheckPass( FV_H fvh );
static void OnDestroy(HPARA hPara);
void OnBtnOk(HPARA hPara);
extern void OnBtnAsk(HPARA hPara);
static char BHostAddress[7];

const WIN_STRUCT g_wsSLP[] = 
{
	{CT_STATIC,			1,1, 0,	"请输入新密码:",NULL,	NULL,	NULL,  0},
	{CT_EDIT|CT_E_DIT,	4,5, 10,NULL,	NULL,	NULL,	BHostAddress, 6},
	{CT_BTN,	10,3,6,	"确定",	NULL,	OnBtnAsk,	NULL,	1},
	{CT_BTN_CANCEL,	10,11,6,	"取消",	NULL,	NULL,		NULL,	0},
};


void SetPass(HPARA hUser)
{
TWin *pWin;
TDCCfg *p;
TSysCfg *pSysCfg=&gSysCfg;

	memset( BHostAddress,'\0', sizeof(BHostAddress) );
	if((gbyPassOK == 0)&&(pSysCfg->dwLcdPass!=0xFFFFFFFF))
	{
		CheckPass( SetPass );
		return;
	}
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
/*void OnBtnAsk(HPARA hPara)
{
#if(LCD_EN)
	AckMsgBox("Confirm?","Confirm modify pass", OnBtnOk,  NULL,NULL, NULL);
#else
	AckMsgBox("确认", "确认修改密码?",OnBtnOk,  NULL, NULL, NULL);
#endif
}*/
void OnBtnPass(HPARA hPara)
{
TSysCfg *pSysCfg=&gSysCfg;
DWORD HostAddress = 0;
int i,j,k;

	k = strlen( BHostAddress );
	for( i=0;i<k;i++)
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
	pSysCfg->dwLcdPass	= (HostAddress|(0xFFFFFFFF<<k*4));

	FreshPara(FLAG_SYS);
	WinClose();
}
#endif//#if(LCD_SHOW_MODE==LSM_1)

