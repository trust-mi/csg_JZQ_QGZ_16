///////////////////////////////////////////////////////////////
//	文 件 名 : SearchMeter.c 
//	文件功能 : 搜表相关
//	作    者 : 张顺
//	创建时间 : 2016年2月10日
//	项目名称 ：VerManage
//	操作系统 : 
//	备    注 :
//	历史记录 :
///////////////////////////////////////////////////////////////
#include "Flats.h"
#include <stdlib.h>
#define MAXITEMS_PAGE	6
#if(MD_CSG2015)
#include "../../LCDcfg.h"
#include "../../../Router_CSG/RouterDriver_CSG.h"
extern WIN_STRUCT g_wsTxt[WS_TXT_SIZE+8];
void SearchMetMenu(HPARA hPara);
void StartSearchMet(HPARA hPara);
void ViewSearchInfo(HPARA hPara);
void PaintSearchInfo(HPARA hPara);
static void OnPaint(HPARA hPara,int nPage);
static BYTE byCurPage = 0;
TDCCfg *p;
#define BUFSIZE	(1*1024)
static char Buf[BUFSIZE];
static DWORD dwIndex;
char szFileNeme[]=DATA_PATH"/INFO/SearchInfo.csv";
extern WORD gWPortStat;
const WIN_STRUCT g_wsSeaMet[]=
{
	{CT_FIXED_MENU, 2,0,0, "启动搜索表计",	 NULL, StartSearchMet, NULL, NULLP},
	{CT_FIXED_MENU, 4,0,0, "查看搜表结果",   NULL, ViewSearchInfo, NULL, NULLP},
	{CT_FIXED_MENU, 6,0,0, "导出搜表结果",   NULL, PaintSearchInfo, NULL, NULLP}
};
//////////////////////////////////////////////////////////////////////////
//	函 数 名 : SearchMetMenu
//	函数功能 : 搜表菜单
//	处理过程 :
//	备    注 : 
//	作    者 : 张顺
//	时    间 : 2017年2月14日
//	返 回 值 : void
//	参数说明 : HPARA hPara
//////////////////////////////////////////////////////////////////////////
void SearchMetMenu(HPARA hPara)
{
TWin *pWin;

	pWin = WinOpenOnDesk();
	CHECKPTR0(pWin);
	p=&pWin->iCfg;
	SetWinStruct(p, g_wsSeaMet, ArraySize(g_wsSeaMet), 2);
	SetLineInfoEx(FONT16, 4, p );
	WinOnActive(pWin);
}
//////////////////////////////////////////////////////////////////////////
//	函 数 名 : StartSearchMet
//	函数功能 : 启动搜表
//	处理过程 :
//	备    注 : 
//	作    者 : 张顺
//	时    间 : 2017年2月14日
//	返 回 值 : void
//	参数说明 : HPARA hPara
//////////////////////////////////////////////////////////////////////////
void StartSearchMet(HPARA hPara)
{
TRouter_CSG *pRouter = NULL;
	
	pRouter = (TRouter_CSG*)GetRouterApp_CSG();

	if (pRouter->byWorkStatus == WORK_SEARCH)
	{
		MsgBox(NULL,"正在注册，请等待");
		MySleep(1000);
		WinClose();
	}
	else
	{
		pRouter->bStartSearch = TRUE;
		pRouter->byWorkStatus = WORK_SEARCH;
		pRouter->bySearchType = SEARCH_LCD;
		MsgBox(NULL,"注册已启动");
		MySleep(1000);
		WinClose();
	}	
}
//////////////////////////////////////////////////////////////////////////
//	函 数 名 : ViewSearchInfo
//	函数功能 : 查看搜表结果
//	处理过程 :
//	备    注 : 
//	作    者 : 张顺
//	时    间 : 2017年2月14日
//	返 回 值 : void
//	参数说明 : HPARA hPara
//////////////////////////////////////////////////////////////////////////
void ViewSearchInfo(HPARA hPara)
{
TSysData *pSysData = NULL;
TWin *pWin = NULL;
WORD wTotalNum;
BYTE byMaxPage;

	pWin = WinOpenOnDesk();
	CHECKPTR0(pWin);
	p=&pWin->iCfg;
	p->fOnTimeOut	= StdTimeOut;
	p->fOnPaint = OnPaint;
	SetWinStruct(p, g_wsTxt, ArraySize(g_wsTxt), 1);
	SetLineInfoEx(FONT16, 1, p );
	WinOnActive(pWin);
	
	pSysData = gpSysData;
	wTotalNum = pSysData->addNewMeterNum;
	byMaxPage = (BYTE)((wTotalNum+(MAXITEMS_PAGE-1))/MAXITEMS_PAGE);
	SetPageMax(byMaxPage);
}
//////////////////////////////////////////////////////////////////////////
//	函 数 名 : OnPaint
//	函数功能 : 打印搜表结果
//	处理过程 :
//	备    注 : 
//	作    者 : 张顺
//	时    间 : 2017年2月14日
//	返 回 值 : void
//	参数说明 : HPARA hPara
//////////////////////////////////////////////////////////////////////////
void OnPaint(HPARA hPara,int nPage)
{
DWORD dwAddr;
WORD wTotalNum;
WORD wAddr; 
BYTE byIndex;
TSysData *pSysData = NULL;
TRouter_CSG *pRouter = NULL;
BYTE byRule;
BYTE byPhase;
char *Phase[] = {"不支持","不确定","A相","B相","C相","其他"};

	pSysData = gpSysData;
	CHECKPTR0(pSysData);
	wTotalNum = pSysData->addNewMeterNum;
	
	pRouter = (TRouter_CSG*)GetRouterApp_CSG();
	CHECKPTR0(pRouter);
	if (pRouter->byWorkStatus == WORK_SEARCH)
		DF_sprintf(g_wsTxt[0].szBuf,"从节点信息(%u...)",wTotalNum);
	else
		DF_sprintf(g_wsTxt[0].szBuf,"从节点信息(%u)",wTotalNum);

	for (byIndex=0;byIndex<MAXITEMS_PAGE;byIndex++)
	{
		if (!IsNullBuf(pSysData->NewMeter[nPage*MAXITEMS_PAGE+byIndex].byAddress,6))
		{
			MDByte2DWW(pSysData->NewMeter[nPage*MAXITEMS_PAGE+byIndex].byAddress,&dwAddr,&wAddr);
			DF_sprintf(g_wsTxt[byIndex+1].szBuf,"%04X%08X",wAddr,dwAddr);
			
			byRule = pSysData->NewMeter[nPage*MAXITEMS_PAGE+byIndex].byRule>3?3:pSysData->NewMeter[nPage*MAXITEMS_PAGE+byIndex].byRule;
			
			if ((pSysData->NewMeter[nPage*MAXITEMS_PAGE+byIndex].byPhase&0x18) == 0x00)
			{
				if ((pSysData->NewMeter[nPage*MAXITEMS_PAGE+byIndex].byPhase&(BIT0|BIT1|BIT2)) == BIT0)
					byPhase = 2;
				else if ((pSysData->NewMeter[nPage*MAXITEMS_PAGE+byIndex].byPhase&(BIT0|BIT1|BIT2)) == BIT1)
					byPhase = 3;
				else if ((pSysData->NewMeter[nPage*MAXITEMS_PAGE+byIndex].byPhase&(BIT0|BIT1|BIT2)) == BIT2)
					byPhase = 4;
				else
					byPhase = 5;						
			}
			else if ((pSysData->NewMeter[nPage*MAXITEMS_PAGE+byIndex].byPhase&0x18) == 0x08)
				byPhase = 0;
			else if ((pSysData->NewMeter[nPage*MAXITEMS_PAGE+byIndex].byPhase&0x18) == 0x10)
				byPhase = 1;
			else
				byPhase = 5;

			strcat(g_wsTxt[byIndex+1].szBuf,"(");
			strcat(g_wsTxt[byIndex+1].szBuf,Phase[byPhase]);
			strcat(g_wsTxt[byIndex+1].szBuf,")");
		}
	}	
}
//////////////////////////////////////////////////////////////////////////
//	函 数 名 : PaintSearchInfo
//	函数功能 : 打印搜表结果
//	处理过程 :
//	备    注 : 
//	作    者 : 张顺
//	时    间 : 2018年03月05日
//	返 回 值 : void
//	参数说明 : HPARA hPara
//////////////////////////////////////////////////////////////////////////
void PaintSearchInfo(HPARA hPara)
{
TFileAppend FA;
TSysData *pSysData = NULL;
TSysCfg *pCfg = &gSysCfg;
TTime Time;
int iResult;	
DWORD dwAddr;
WORD wTotalNum;
WORD wAddr;
WORD wIndex; 
char Title[] = "序列号,电能表地址,规约类型,相位,未知表计\n";
char *Rule[] = {"未知","645-1997","645-2007","CJT/188","其他"};
char *Phase[] = {"不支持","不确定","A相","B相","C相","其他"};
char pBuf[50];
char Cmd[128];
BYTE byLen;
BYTE byDelFlag;
BYTE byRule;
BYTE byPhase;	

	if((gWPortStat&BIT7) == BIT7)
	{
		iResult = system("mount -t vfat /dev/udisk /mnt/usb");
		if (iResult == 0)
		{
			FileDelete(szFileNeme);
			
			if(CreateFixed(szFileNeme,1,FALSE)!=0)
				return;
			FA.iszName = szFileNeme;
			FA.ipvBuf = Title;
			FA.idwBufLen = strlen(Title);
			FileUpDate(&FA);
			
			pSysData = gpSysData;
			CHECKPTR0(pSysData);
			wTotalNum = pSysData->addNewMeterNum;
			for (wIndex=0;wIndex<wTotalNum;wIndex++)
			{
				if ((DWORD)(BUFSIZE-dwIndex) <= 32)
				{
					FA.iszName = szFileNeme;
					FA.ipvBuf = Buf;
					FA.idwBufLen = dwIndex;
					FileUpDate(&FA);
					dwIndex = 0;
				}
				if (FALSE == IsNullBuf(pSysData->NewMeter[wIndex].byAddress,6))
				{
					MDByte2DWW(pSysData->NewMeter[wIndex].byAddress,&dwAddr,&wAddr);

					byRule = pSysData->NewMeter[wIndex].byRule>3?3:pSysData->NewMeter[wIndex].byRule;

					if ((pSysData->NewMeter[wIndex].byPhase&0x18) == 0x00)
					{
						if ((pSysData->NewMeter[wIndex].byPhase&(BIT0|BIT1|BIT2)) == BIT0)
							byPhase = 2;
						else if ((pSysData->NewMeter[wIndex].byPhase&(BIT0|BIT1|BIT2)) == BIT1)
							byPhase = 3;
						else if ((pSysData->NewMeter[wIndex].byPhase&(BIT0|BIT1|BIT2)) == BIT2)
							byPhase = 4;
						else
							byPhase = 5;						
					}
					else if ((pSysData->NewMeter[wIndex].byPhase&0x18) == 0x08)
						byPhase = 0;
					else if ((pSysData->NewMeter[wIndex].byPhase&0x18) == 0x10)
						byPhase = 1;
					else
						byPhase = 5;

					byDelFlag = pSysData->NewMeter[wIndex].byDelFlag;
					memset(pBuf,0,sizeof(pBuf));
					DF_sprintf(pBuf,"%03u,%04X%08X,%s,%s,%s\n",(WORD)(wIndex+1),wAddr,dwAddr,Rule[byRule],Phase[byPhase],byDelFlag&BIT0?"是":"否");					
					byLen = strlen(pBuf);
					memcpy(&Buf[dwIndex],pBuf,byLen);
					dwIndex += byLen;
				}		
			}
			FA.iszName = szFileNeme;
			FA.ipvBuf = Buf;
			FA.idwBufLen = dwIndex;
			FileUpDate(&FA);
			dwIndex = 0;
			
			memset(Cmd,'0',128);
			GetTime(&Time);
			DF_sprintf(Cmd,"cp -f /DF6203FS/INFO/SearchInfo.csv  /mnt/usb/%06u%06X_%04u%02u%02u%02u%02u.csv",
				pCfg->dwCityCode,pCfg->dwFKAddr,Time.wYear,Time.Mon,Time.Day,Time.Hour,Time.Min);
			iResult = system(Cmd);
			if (iResult == 0)
				MsgBox(NULL,"打印完成");			
			else
				MsgBox(NULL,"打印失败");
			
			system("umount /mnt/usb");
			
			MySleep(2000);
			WinClose();			
		}
		else
		{
			MsgBox(NULL,"挂接失败");
			MySleep(2000);
			WinClose();				
		}
	}
	else
	{
		MsgBox(NULL,"请插入U盘");
		MySleep(2000);
		WinClose();		
	}
}
#endif