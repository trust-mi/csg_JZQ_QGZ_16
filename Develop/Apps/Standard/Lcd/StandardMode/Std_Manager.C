///////////////////////////////////////////////////////////////
//	文 件 名 : Std_Manager.C
//	文件功能 : 
//	作    者 : 赵红军
//	创建时间 : 2014年9月16日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 :
//	历史记录 : 
//  2014.9.15  zhj  增加无线组网维护界面
///////////////////////////////////////////////////////////////
#include "Flats.h"
#if(LCD_SHOW_MODE==LSM_STD)
static void OnBtnOk(HPARA hUser);
static void SynIDInfo(HPARA);
extern void FreshIDPara(BOOL bThisTime);
extern void USBFunc(HPARA hUser);
extern void ResetCollect(void);
extern BOOL ResumeRouter(void);
extern void MeterSelectMp(HPARA);
extern void CheckPass( FV_H fvh );
extern void ManageWireLess(HPARA hPara);
extern BYTE gWPortStat;
extern BYTE gbyPassOK;
#if(MD_SK645)
extern BYTE g_skFlag;
#endif
extern BOOL StartPlcAutoSearch(BYTE byCause); //启动载波自动搜表
const WIN_STRUCT g_wsMan[]=
{
	{CT_FIXED_MENU, 0,PS_WIN_CENT,0, "1.立即抄表",	NULL,	MeterSelectMp,	NULL, 4},
	{CT_FIXED_MENU, 0,PS_WIN_CENT,0, "2.重启抄表",	NULL,	OnBtnOk,		NULL, 0},
//	{CT_FIXED_MENU, 2,PS_WIN_CENT,0, "2.停止抄表",	NULL,	OnBtnOk,		NULL, 1},
//	{CT_FIXED_MENU, 4,PS_WIN_CENT,0, "3.恢复抄表",	NULL,	OnBtnOk,		NULL, 2},
	{CT_FIXED_MENU, 6,PS_WIN_CENT,0, "3.激活连接",	NULL,	OnBtnOk,		NULL, 3},
	{CT_FIXED_MENU, 8,PS_WIN_CENT,0, "4.断开连接",	NULL,	OnBtnOk,		NULL, 4},
	{CT_FIXED_MENU, 10,PS_WIN_CENT,0, "5.节点维护",	NULL,	OnBtnOk,		NULL, 5},
	{CT_FIXED_MENU, 12,PS_WIN_CENT,0, "6.USB 功能",	NULL,	OnBtnOk,		NULL, 6},
	{CT_FIXED_MENU, 14,PS_WIN_CENT,0, "7.启动搜表",	NULL,	OnBtnOk,		NULL, 7},
};

void Manager(HPARA hUser)
{	
	TWin *pWin;
	TDCCfg *p;

	if((gbyPassOK == 0)&&(gSysCfg.dwLcdPass!=0xFFFFFFFF))
	{
		CheckPass( Manager );
		return;
	}
	pWin = WinOpenOnDesk();
	CHECKPTR0( pWin );

	p=&pWin->iCfg;

	SetLineInfoEx(FONT16, 1, p );
	SetWinStruct( p, g_wsMan, ArraySize(g_wsMan), 1 );
	WinOnActive(pWin);
}
static void SynIDInfo2(HPARA hPara)
{
	FreshIDPara(0);
	MsgBox(NULL, "10s后启动节点同步");
	MySleep(1000);
	WinClose();
}
void SynIDInfo(HPARA hPara)
{
	AckMsgBox("确认","重新同步路由节点?",SynIDInfo2,  NULL, NULL, NULL);
}
void OnBtnOk(HPARA hUser)
{
BYTE byType = (BYTE)(DWORD)hUser;
TMsg msg;
//DIR *dir;
BYTE byInd=0;
BOOL boolUsb = FALSE;
TRouterInfo *pRInfo=GetRouterInfo();

    switch(byType)
    {
	case 0: 
	    ResetCollect();
		MsgBox(NULL, "重启抄表成功!");
		MySleep(1000);
		WinClose();
		break;
	case 3: 	
		msg.dwSTKID = ((TTask*)GethTask())->dwTKID;
		msg.dwMsgID = MSG_TO_DRV;
		msg.adwArgs[0] = MSGR_SMS_ACT;

		PostMsg( ((TTask*)GetTaskByName("MODULE"))->dwTKID, &msg );//重连主站
		MsgBox(NULL, "激活连接");		
		MySleep(1000);
		WinClose();
		break;
	case 4: 
		msg.dwSTKID = ((TTask*)GethTask())->dwTKID;
		msg.dwMsgID = MSG_TO_DRV;
		msg.adwArgs[0] = MSGR_LINK_CLOSE;
		PostMsg( ((TTask*)GetTaskByName("MODULE"))->dwTKID, &msg );//重连主站
		MsgBox(NULL, "断开连接");
		MySleep(1000);
		WinClose();
		break;
	case 5: 	
		//微功率无线
		if((pRInfo->byCommMode == 1) || (pRInfo->byCommMode == 2))
			SynIDInfo(hUser);
		else if(pRInfo->byCommMode == 3)
			ManageWireLess(hUser);
		else
			MsgBox(NULLP,"模块尚未识别");
		break;
	case 6: 
		while (TRUE)
		{
			 if(gWPortStat &= BIT7)  //存储设备是插上了
			 {
				 //closedir(dir);
				 MySleep(1000);
				 byInd=0;
				 USBFunc(hUser);
				 break;
			 }
			 if( byInd > 60 )
			 {
				 MsgBox(NULL, " U 盘未插入");
				 MySleep(3000);
				 WinClose();
				 byInd=0;
				 break;
			 }
			 MySleep(50);
			 byInd++;
			 //closedir(dir);
		}
		break;
	case 7: 	
		//启动搜表
		if((gSysCfg.bySearchOnOff))
		{
			StartPlcAutoSearch(1);
#if(MD_SK645)
			g_skFlag    = (BYTE)(BIT1|BIT2); //置1、2路485启动搜表标识
#endif
			MsgBox(NULLP,"搜表启动！");
		}
		else
		{
			MsgBox(NULLP,"搜表未开启！");
		}
		break;
    }
}
#endif