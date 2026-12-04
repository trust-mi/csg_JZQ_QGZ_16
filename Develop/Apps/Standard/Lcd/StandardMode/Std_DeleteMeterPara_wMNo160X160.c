#include "Flats.h"
#if(LCD_SHOW_MODE==LSM_STD)
extern WORD	g_LCDMPNo;
extern void CheckPass( FV_H fvh );
extern BYTE gbyPassOK;

static void OnBtnOk(HPARA hPara);
void DeleteMeterPara(HPARA hPara)
{
char szDesc[30];
TSysCfg *pSysCfg=&gSysCfg;

	if((gbyPassOK == 0)&&(pSysCfg->dwLcdPass!=0xFFFFFFFF))
	{
		CheckPass( DeleteMeterPara );
		return;
	}
#if(LCD_EN)
	DF_sprintf( szDesc, "SURE TO DEL%03d", g_LCDMPNo );
#else
	DF_sprintf( szDesc, "确认删除测量点%03d", g_LCDMPNo );
#endif
#if(LCD_EN)
	AckMsgBox("Confirm",szDesc,OnBtnOk,  NULLP,  NULLP,  NULLP);
#else
	AckMsgBox("确认",szDesc,OnBtnOk,  NULLP,  NULLP,  NULLP);
#endif
}
void OnBtnOk(HPARA hPara)
{
	sys_DelMP(g_LCDMPNo);
}

#endif
