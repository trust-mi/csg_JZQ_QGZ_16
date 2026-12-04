#include "Flats.h"
#if(LCD_SHOW_MODE==LSM_STD)

extern BOOL bWeiHuRouter;
extern WORD g_LCDMPNo;
extern BYTE JCAddr[6];
extern void OnRuleSel(HPARA hObj);
extern void OnMeterTypeSel(HPARA hObj);
extern void OnSmallTypeSel(HPARA hObj);
extern void OnTouchaoTypeSel(HPARA hObj);
extern void ChoosePort(HPARA hObj);
extern BYTE GetShowByDrive(WORD byDrive, BYTE byType);
extern BYTE GetDriveByShow(BYTE byShow, BYTE byType);
extern void ViewMeterPara(void);
extern BOOL DB_DeleteMeter(DWORD dwAddr,WORD wAddr);
extern BOOL LCD_ModifyMeter(WORD wMPNo, char *szMeterAddr,
char *szCLLAddr, int nRule, int nPort, int nType,int nSmall,int ntc,BOOL addFlag);
extern void OnBaudSel(HPARA hObj);
extern void CheckPass( FV_H fvh );
extern BYTE gbyPassOK;
extern BYTE byPubNum;
static void OnCreate(HPARA hPara);
static void OnKey(HPARA hPara);
static void OnBtnOk(HPARA hPara);
static void OnBtnAsk(HPARA hPara);
static char  BMeteraddress[13];
static char  BCLLAddress[13];
static char  szMpNo[15];
#if(MTP_JC==NULLP)
static TListCtrl lsPorts ={0,3};
static TListCtrl lsRule={0,2};
#else
static TListCtrl lsPorts ={0,4};
static TListCtrl lsRule={0,3};
#endif
static TListCtrl lsMeterType={0,5};
extern TListCtrl lsBaud;
static TListCtrl lsSmallType={0,4};
static TListCtrl lsTouChao = {0,2};
const WIN_STRUCT g_wsMMP[] = 
{
	{CT_STATIC, 0|PS_ROW_CENT,0,0, "表地址", NULL, NULL, NULL, 0},
	{CT_EDIT|CT_E_DIT,	0,6,13, NULL,	NULL, NULL, BMeteraddress, 12},

	{CT_STATIC, 2|PS_ROW_CENT,0,0, "通讯速率", NULL, NULL, NULL, 0},
	{CT_LISTCTRL,	2,9,10, NULL, &lsBaud, OnBaudSel, NULL, 0},

	{CT_STATIC, 4|PS_ROW_CENT,0,0, "通讯端口", NULL, NULL, NULL, 0},
	{CT_LISTCTRL,	4,9,10, NULL,	&lsPorts, ChoosePort, NULL, 0},

	{CT_STATIC, 6|PS_ROW_CENT,0,0, "通讯规约", NULL, NULL, NULL, 0},
	{CT_LISTCTRL,	6,9,10, NULL,	&lsRule, OnRuleSel, NULL, 0},

	{CT_STATIC, 8|PS_ROW_CENT,0,0, "采集器", NULL, NULL, NULL, 0},
	{CT_EDIT|CT_E_DIT,8,6,13, NULL,	NULL,NULL,  BCLLAddress, 12},
//	{CT_LISTCTRL,8,5,14, NULL,	&lsMeterType,OnMeterTypeSel,  NULL, 0},
	{CT_PAGE,0,0,0,NULL,NULL,NULL,NULL,0},

	{CT_STATIC, 0|PS_ROW_CENT,0,0, "用户大类", NULL, NULL, NULL, 0},
	{CT_LISTCTRL,0,8,11, NULL,	&lsMeterType,OnMeterTypeSel, NULL, 0},

	{CT_STATIC, 2|PS_ROW_CENT,0,0, "用户小类", NULL, NULL, NULL, 0},
	{CT_LISTCTRL,2,8,11, NULL,	&lsSmallType,OnSmallTypeSel, NULL, 0},

	{CT_STATIC, 4|PS_ROW_CENT,0,0, "是否投抄", NULL, NULL, NULL, 0},
	{CT_LISTCTRL,4,8,11, NULL,	&lsTouChao,OnTouchaoTypeSel, NULL, 0},

	{CT_BTN_OK,	8,3,6,	"修改",	NULL,	OnBtnOk,	NULL,	0},
	{CT_BTN_CANCEL,	8,11,6,	"取消",	NULL,	NULLP,		NULL,	0},
};

void ModifyMeterPara(HPARA hPara)
{
	TWin *pWin;
	TDCCfg *p;
	TSysCfg *pSysCfg=&gSysCfg;

	if((gbyPassOK == 0)&&(pSysCfg->dwLcdPass!=0xFFFFFFFF))
	{
		CheckPass( ModifyMeterPara );
		return;
	}
	pWin=WinOpenOnDesk();
	CHECKPTR0(pWin);

	p=&pWin->iCfg;
	p->fOnCreate = OnCreate;
	SetWinStruct(p,g_wsMMP, ArraySize(g_wsMMP), 2|MASK_PAGE_SHOW);
	SetLineInfoEx(FONT16, 8, p );
	WinOnActive(pWin);
}
void OnCreate(HPARA hPara)
{
	TMP *pMP = pGetMP(g_LCDMPNo);

	CHECKPTR0(pMP);
    //表计地址
	DF_sprintf(BMeteraddress,"%04x%08x",pMP->Cfg.Met.wAddrEx,pMP->Cfg.Met.dwAddr);

	//表规约
	lsRule.nSelectID = GetShowByDrive(pMP->Cfg.Met.wDrvID, 0);
	lsPorts.nSelectID = GetShowByDrive(pMP->Cfg.Met.byPortNo, 1);
	lsMeterType.nSelectID = GetShowByDrive ((WORD)(pMP->Cfg.Met.byUserType&0xF0),2) ;
	lsSmallType.nSelectID = GetShowByDrive ((WORD)(pMP->Cfg.Met.byUserType&0x0F),3) ;
	lsTouChao.nSelectID = GetShowByDrive (pMP->Cfg.Met.byRunOrStop,4) ;
	switch(pMP->Cfg.Met.dwBaud)
	{
	case 300:	lsBaud.nSelectID	= 0;	break;
	case 600:	lsBaud.nSelectID	= 1;	break;
	case 1200:	lsBaud.nSelectID	= 2;	break;
	default:
	case 2400:	lsBaud.nSelectID	= 3;	break;
	case 4800:	lsBaud.nSelectID	= 4;	break;
	case 9600:	lsBaud.nSelectID	= 5;	break;
	case 19200:	lsBaud.nSelectID	= 6;	break;
	}
	//采集器
    DF_sprintf(BCLLAddress,"%04x%08x",MW(pMP->Cfg.Met.byCHLAddr[5],pMP->Cfg.Met.byCHLAddr[4]),
		MDW(pMP->Cfg.Met.byCHLAddr[3],pMP->Cfg.Met.byCHLAddr[2],pMP->Cfg.Met.byCHLAddr[1],pMP->Cfg.Met.byCHLAddr[0]) );
}
void OnBtnAsk(HPARA hPara)
{
	AckMsgBox("提示", "请确认保存修改",OnBtnOk,  NULL, NULL, NULL);
}
void OnBtnOk(HPARA hObj)
{
    if( (lsRule.nSelectID== 2) || (lsPorts.nSelectID==4) )
	{
		if( (g_LCDMPNo!=GetJCMPNo()) && (GetJCMPNo()<=MAX_MP_NUM) )
		{
#if(LCD_EN)
			MsgBox( "Info","Modify Failure!" );	
#else
			MsgBox( "提示","交采已存在!" );	
#endif
			MySleep(2000);
			WinClose();
			return;
		}
			
	}
	else if( g_LCDMPNo==GetJCMPNo() )
	{
		if( (byPubNum > (MAX_MULTIMETER_NUM-2)) && ( (lsMeterType.nSelectID==1) || ((lsMeterType.nSelectID==2)&&(lsPorts.nSelectID>0 && lsPorts.nSelectID<4)) ) )
		{
#if(LCD_EN)
			MsgBox( "Info","Modify Failure!" );	
#else
			MsgBox( "提示","公变数量不对!" );	
#endif
			MySleep(2000);
			WinClose();
			return;		
		}
	}
	if( (byPubNum > (MAX_MULTIMETER_NUM-2)) && ((lsRule.nSelectID != 2)||(lsPorts.nSelectID!=4)) && ( (lsMeterType.nSelectID==1) || ((lsMeterType.nSelectID==2)&&(lsPorts.nSelectID>0 && lsPorts.nSelectID<4)) ) )
	{
#if(LCD_EN)
		MsgBox( "Info","Modify Failure!" );	
#else
		MsgBox( "提示","公变数量不对!" );	
#endif
		MySleep(2000);
		WinClose();
		return;		
	}
	if( !LCD_ModifyMeter(g_LCDMPNo, BMeteraddress, BCLLAddress, 
		lsRule.nSelectID, lsPorts.nSelectID,lsMeterType.nSelectID,lsSmallType.nSelectID,lsTouChao.nSelectID,FALSE ) )
	{
	#if(LCD_EN)
		MsgBox( "Info","Modify Failure!" );	
	#else
		MsgBox( "提示","修改失败!" );	
	#endif
		MySleep(2000);
		WinClose();
	}
	else
		WinClose();
}

#endif
