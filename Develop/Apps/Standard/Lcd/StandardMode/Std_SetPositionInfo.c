#include "Flats.h"
#if(LCD_SHOW_MODE==LSM_STD)

extern BYTE gbyPassOK;
extern void CheckPass( FV_H fvh );
static void OnCreate(HPARA hPara);
void OnBtnPosition(HPARA hPara);
extern void OnBtnAsk(HPARA hPara);
static void OnDestroy(HPARA hPara);
static char szLong[13];
static char szLat[13];
const WIN_STRUCT g_wsPS[] = 
{
	{CT_STATIC,			1,	PS_WIN_CENT,	0,	"地理位置信息设置",	NULL,	NULL,		NULL,	0},
	{CT_STATIC,			5,	PS_WIN_LEFT,	0,	"东经:",	NULL,	NULL,		NULL,	0},
	{CT_EDIT|CT_E_TIME,	5,	6,	13,	NULL,			NULL,	NULL,		szLong,	12},
	{CT_STATIC,			8,	PS_WIN_LEFT,	0,	"北纬:",	NULL,	NULL,		NULL,	0},
	{CT_EDIT|CT_E_TIME,	8,	6,	13,	NULL,			NULL,	NULL,		szLat,	12},
	{CT_BTN,			12,	3,	6,	"确定",			NULL,	OnBtnAsk,	NULL,	3},
	{CT_BTN_CANCEL,		12,	11,	6,	"取消",			NULL,	NULL,		NULL,	0},
};

void SetPositionInfo(HPARA hUser)
{
TWin *pWin;
TDCCfg *p;
TSysCfg *pSysCfg=&gSysCfg;


	if((gbyPassOK == 0)&&(pSysCfg->dwLcdPass!=0xFFFFFFFF))
	{
		CheckPass( SetPositionInfo );
		return;
	}
	
	pWin=WinOpenOnDesk();
	if(NULL==pWin)
		return ;
   	SetCanAutoClose(FALSE);
	p=&pWin->iCfg;
	p->fOnCreate = OnCreate;
	p->fOnDestroy = OnDestroy;
	pWin->ibKeepBackGround = TRUE;
	SetWinStruct( p, g_wsPS, ArraySize(g_wsPS), 1 );
	WinOnActive(pWin);
}

void OnCreate(HPARA hPara)
{
BYTE byLong[5],byLat[5];

	sys_CfgReadF91(byLong,byLat);

	DF_sprintf( szLong, "%03d:%02d:%02d.%02d", 
		(byLong[4]&0x0F)*100 + (byLong[3]>>4)*10 + (byLong[3]&0x0F),
		(byLong[2]>>4)*10 + (byLong[2]&0x0F),
		(byLong[1]>>4)*10 + (byLong[1]&0x0F),
		(byLong[0]>>4)*10 + (byLong[0]&0x0F));

	DF_sprintf( szLat, "%03d:%02d:%02d.%02d", 
		(byLat[4]&0x0F)*100 + (byLat[3]>>4)*10 + (byLat[3]&0x0F),
		(byLat[2]>>4)*10 + (byLat[2]&0x0F),
		(byLat[1]>>4)*10 + (byLat[1]&0x0F),
		(byLat[0]>>4)*10 + (byLat[0]&0x0F));
}

void OnDestroy(HPARA hPara)
{
	SetCanAutoClose(TRUE);
}

void OnBtnPosition(HPARA hPara)
{
BYTE byLong[5],byLat[5];
WORD wDu;

	//经度
	wDu = WBin2Bcd((WORD)a2i(&szLong[0], 3));
	byLong[4] = HIBYTE(wDu);
	byLong[3] = LOBYTE(wDu);
	byLong[2] = Bin2Bcd((BYTE)a2i(&szLong[4], 2));
	byLong[1] = Bin2Bcd((BYTE)a2i(&szLong[7], 2));
	byLong[0] = Bin2Bcd((BYTE)a2i(&szLong[10], 2));
	//纬度
	wDu = WBin2Bcd((WORD)a2i(&szLat[0], 3));
	byLat[4] = HIBYTE(wDu);
	byLat[3] = LOBYTE(wDu);
	byLat[2] = Bin2Bcd((BYTE)a2i(&szLat[4], 2));
	byLat[1] = Bin2Bcd((BYTE)a2i(&szLat[7], 2));
	byLat[0] = Bin2Bcd((BYTE)a2i(&szLat[10], 2));
	sys_CfgWriteF91(byLong,byLat);

	WinClose();
}
#endif

