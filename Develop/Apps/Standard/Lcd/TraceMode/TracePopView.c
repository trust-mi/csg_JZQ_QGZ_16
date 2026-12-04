#include "Flats.h"
//#if(MAX_YK_NUM)
//..zsm 14.05.29 月电控与购电控告警时灯不闪，告警不输出
//  zd  15.03.11 吉林主站下发参数时，液晶提示主站同步时，做按键判断，且一键清楚pop告警信息
//#define MEKALM_HUABEI	1	//华北月电控告警
//#define MEKALM_HUBEI	2	//湖北月电控告警
//#define MEKALM_HENAN	3	//河南购电控告警
//#if(MD_GB2008)
/*	#if(MT_MODULE == MT_DF6203_FK)
		#if(MUSER == MAR_HUA_BEI)
		#define	MELALM_CONFIG	MEKALM_HUABEI
		#endif
		#if(MUSER == MAR_HU_BEI)
		#define	MELALM_CONFIG	MEKALM_HUBEI
		#endif
        #if(GB_USER == GB_HE_NAN_2012)
        #define MELALM_CONFIG	MEKALM_HENAN
		#endif
	#endif*/
//#endif

/*#ifndef MELALM_CONFIG
#define MELALM_CONFIG	MEKALM_HUBEI
#endif*/

typedef struct
{
	DWORD	dwTime;					//显示时间计数
	BYTE	byVType;				//语音类型

	char	Info[300];				//信息内容
}TStatusInfo;

typedef struct
{
	DWORD	dwTime;					//上次更新时间
	BYTE	byVType;
	char	Info[200];				//信息内容
}TLcdAlmInfo;

typedef struct
{
	TStatusInfo Info[8];			//显示信息缓冲
	WORD	wPopStatus;	
	BYTE	byInfoRPtr;
	BYTE	byInfoWPtr;				//信息
//告警信息显示
	
	TLcdAlmInfo AlmInfo[8];			
	WORD	wAlmStatus;
	BYTE	byAlmPtr;				

	DWORD	dwOldKeyTime;			//上次按键时间
}TLcdInfo;

static BOOL PopMsgWin(void);
static void OnPaint(HPARA hPara,BOOL bActive);
static void OnKey(HPARA hPara,DWORD dwKey);
static BOOL popInfoShow(void);
static BOOL almInfoShow(void);
static TLcdInfo *gpLcdInfo;
BOOL PopWinIsActive=FALSE;
static char *pCtrActMsg=NULLP;
static BYTE byAlmCount;
extern WORD   BackLightOpenCnt;
extern void OpenBackLight(void);
extern DWORD dwLastKeyTime;

DWORD dwOldMEKOldTime;
BOOL IsAlmStatus(void)//(BYTE *pbyAlmExStatus)
{
TLcdInfo *p=gpLcdInfo;
TLcdAlmInfo *pInfo=p->AlmInfo;
BYTE byI;
TSysCfg *pSysCfg=&gSysCfg;

	byAlmCount++;
//	if(PopWinIsActive == FALSE)
	{
		if(NULLP == p)
			return FALSE;
		if(p->wPopStatus || p->wAlmStatus)
			PopMsgWin();
/*		if(p->wAlmStatus)
		{
			for(byI=0;byI<8;byI++,pInfo++)
			{
				if(p->wAlmStatus & (1<<byI))
				{
					pInfo->dwTime++;
					if(pInfo->dwTime >= 6)
						p->wAlmStatus &= ~(1<<byI);
				}
			}
		}*/
	}
/*	else if((p->wPopStatus == 0) && (p->wAlmStatus == 0))
	{
		byAlmCount		= 0;
		WinClose();
		PopWinIsActive	= FALSE;
	}*/
	if(p->wPopStatus||p->wAlmStatus)
	{
//		Trace("pop=%X,alm=%X",p->wPopStatus,p->wAlmStatus);
		return TRUE;
	}
	return FALSE;
}

BOOL PopMsgWin(void)
{
TLcdInfo *pEx=gpLcdInfo;
TWin *pWin;
TDCCfg *p;

//	if(PopWinIsActive == FALSE)
	{
//		PopWinIsActive	= TRUE;
		//判断在巡显状态则关闭巡显
		pWin=WinOpen();
		if(NULLP==pWin)
		{
			pEx->wPopStatus	= 0;
//			PopWinIsActive	= FALSE;
			return FALSE;
		}
		pWin->ipszTitle = "     状态信息";
		pWin->ibTitle	= FALSE;
		pWin->ibStatus	= FALSE;
		p=&pWin->iCfg;
		p->fOnTimeOut	= StdTimeOut;
		p->fOnKey		= OnKey;
		p->fOnPaint		= OnPaint;
		p->bBarEnable	= TRUE;
		WinOnActive(pWin);
//		PopWinIsActive	= TRUE;
	}
	return TRUE;
}

void OnPaint(HPARA hPara,BOOL bActive)
{
	byAlmCount			= 0;
	//状态信息显示
	if(!popInfoShow())
	{
		//告警信息显示
		if(!almInfoShow())
		{
			WinClose();
//			PopWinIsActive = FALSE;
			return;
			//状态信息显示
		}
	}
	ClearWin();
	GotoCursor(16,0);
	Display(pCtrActMsg);
}

void OnKey(HPARA hPara,DWORD dwKey)
{
TLcdInfo *p=gpLcdInfo;
BYTE byNo,byLast=p->byInfoWPtr-8;

	switch( dwKey )
	{
	case KEY_DOWN:		WinPageDown();		break;
	case KEY_UP:		WinPageUp();		break;
	case KEY_RIGHT:		WinPageRight();		break;
	case KEY_LEFT:		WinPageLeft();		break;
	case KEY_ENT:
	case KEY_ESC:
//#if(MUSER == MAR_JI_LIN)
		p->wPopStatus = 0;
/*#else
		for(byNo=0;byNo<8;byNo++,byLast++)
		{
			if(p->wPopStatus & (1<<(byLast%8)))
			{
				p->wPopStatus &= ~(1<<(byLast%8));
				break;
			}
 		}
#endif*/
		OpenBackLight();
		if(p->wPopStatus)
			break;
		WinClose();
//		PopWinIsActive = FALSE;
		return;
	}
	WinOnPaint();
}

void infoInit(void)
{
TLcdInfo *p;

//	PopWinIsActive	= FALSE;
	byAlmCount	= 0;
	gpLcdInfo	= NvAlloc(sizeof(TLcdInfo),0);
	p	= gpLcdInfo;	
	p->byInfoRPtr	= 0;
	p->byInfoWPtr	= 0;
}

void popInfoWrite(DWORD dwNo,DWORD dwArg0,DWORD dwArg1)
{
TLcdInfo *p=gpLcdInfo;
TStatusInfo *pInfo=&p->Info[p->byInfoWPtr%8];
BYTE byGRPNo;
char *pStr;
TTime Time;

//	if( (DWORD)(gdwRunCount-dwLastKeyTime) < 60000 )
//		return;
	GetTime(&Time);
	byGRPNo	= (BYTE)dwArg0;
	switch(dwNo)
	{
	case 0: //中文信息
		pStr	= (char*)dwArg1;
		DF_sprintf(pInfo->Info," 中文信息: %s",pStr);
		break;
#if((MD_CSG2015)&&(MT_MODULE == MT_DF6203_FK))
	case 1: //保电投入
		DF_sprintf(pInfo->Info," 类型: 保电有效\r\n 时间: %d时%d分\r\n 日期: %d月%d日",Time.Hour,Time.Min,Time.Mon,Time.Day);
		break;
	case 2: //保电解除
		DF_sprintf(pInfo->Info," 类型: 保电无效\r\n 时间: %d时%d分\r\n 日期: %d月%d日",Time.Hour,Time.Min,Time.Mon,Time.Day);
		break;
	case 3: //功控投入
		DF_sprintf(pInfo->Info," 类型: 功率控制有效\r\n 时间: %d时%d分\r\n 日期: %d月%d日",Time.Hour,Time.Min,Time.Mon,Time.Day);
		break;
	case 4: //功控解除
		DF_sprintf(pInfo->Info," 类型: 功率控制无效\r\n 时间: %d时%d分\r\n 日期: %d月%d日",Time.Hour,Time.Min,Time.Mon,Time.Day);
		break;
	case 5: //月电控投入
		DF_sprintf(pInfo->Info," 类型: 月电控有效\r\n 时间: %d时%d分\r\n 日期: %d月%d日",Time.Hour,Time.Min,Time.Mon,Time.Day);
		break;
	case 6: //月电控解除
		DF_sprintf(pInfo->Info," 类型: 月电控无效\r\n 时间: %d时%d分\r\n 日期: %d月%d日",Time.Hour,Time.Min,Time.Mon,Time.Day);
		break;
	case 7: //购电量控制有效
		DF_sprintf(pInfo->Info," 类型: 购电量控有效\r\n 时间: %d时%d分\r\n 日期: %d月%d日",Time.Hour,Time.Min,Time.Mon,Time.Day);
		break;
	case 8: //购电量控制无效
		DF_sprintf(pInfo->Info," 类型: 购电量控无效\r\n 时间: %d时%d分\r\n 日期: %d月%d日",Time.Hour,Time.Min,Time.Mon,Time.Day);
		break;
	case 9: //功控轮次改变
		DF_sprintf(pInfo->Info," 类型: 功控轮次\r\n 轮次: 1 2 3 4 \r\n 状态: %d %d %d %d\r\n 时间: %d时%d分\r\n 日期: %d月%d日",byGRPNo&BIT0,(byGRPNo>>1)&BIT0,(byGRPNo>>2)&BIT0,(byGRPNo>>3)&BIT0,Time.Hour,Time.Min,Time.Mon,Time.Day);
		break;
	case 10://月电控轮次改变
		DF_sprintf(pInfo->Info," 类型: 月电控轮次\r\n 轮次: 1 2 3 4 \r\n 状态: %d %d %d %d\r\n 时间: %d时%d分\r\n 日期: %d月%d日",byGRPNo&BIT0,(byGRPNo>>1)&BIT0,(byGRPNo>>2)&BIT0,(byGRPNo>>3)&BIT0,Time.Hour,Time.Min,Time.Mon,Time.Day);
		break;
	case 11: //购电控轮次改变
		DF_sprintf(pInfo->Info," 类型: 购电控轮次\r\n 轮次: 1 2 3 4 \r\n 状态: %d %d %d %d\r\n 时间: %d时%d分\r\n 日期: %d月%d日",byGRPNo&BIT0,(byGRPNo>>1)&BIT0,(byGRPNo>>2)&BIT0,(byGRPNo>>3)&BIT0,Time.Hour,Time.Min,Time.Mon,Time.Day);
		break;
#else if(MD_GB2008)
	case 1: //保电投入
		DF_sprintf(pInfo->Info," 类型: 保电投入\r\n 时间: %d时%d分\r\n 日期: %d月%d日",Time.Hour,Time.Min,Time.Mon,Time.Day);
		break;
	case 2: //保电解除
		DF_sprintf(pInfo->Info," 类型: 保电解除\r\n 时间: %d时%d分\r\n 日期: %d月%d日",Time.Hour,Time.Min,Time.Mon,Time.Day);
		break;
	case 3: //催费投入
		DF_sprintf(pInfo->Info," 类型: 催费告警投入\r\n 时间: %d时%d分\r\n 日期: %d月%d日",Time.Hour,Time.Min,Time.Mon,Time.Day);
		break;
	case 4: //催费告警解除
		DF_sprintf(pInfo->Info," 类型: 催费告警解除\r\n 时间: %d时%d分\r\n 日期: %d月%d日",Time.Hour,Time.Min,Time.Mon,Time.Day);
		break;
	case 5: //下浮控投入
		DF_sprintf(pInfo->Info," 组号: %d#\r\n 类型: 下浮控投入\r\n 时间: %d时%d分\r\n 日期: %d月%d日",byGRPNo,Time.Hour,Time.Min,Time.Mon,Time.Day);
		break;
	case 6: //下浮控解除
		DF_sprintf(pInfo->Info," 组号: %d#\r\n 类型: 下浮控解除\r\n 时间: %d时%d分\r\n 日期: %d月%d日",byGRPNo,Time.Hour,Time.Min,Time.Mon,Time.Day);
		break;
	case 7: //报停控投入
		DF_sprintf(pInfo->Info," 组号: %d#\r\n 类型: 报停控投入\r\n 时间: %d时%d分\r\n 日期: %d月%d日",byGRPNo,Time.Hour,Time.Min,Time.Mon,Time.Day);
		break;
	case 8: //报停控解除
		DF_sprintf(pInfo->Info," 组号: %d#\r\n 类型: 报停控解除\r\n 时间: %d时%d分\r\n 日期: %d月%d日",byGRPNo,Time.Hour,Time.Min,Time.Mon,Time.Day);
		break;
	case 9: //报停控参数改变
		DF_sprintf(pInfo->Info," 组号: %d#\r\n 类型: 报停参数改变\r\n 时间: %d时%d分\r\n 日期: %d月%d日",byGRPNo,Time.Hour,Time.Min,Time.Mon,Time.Day);
		break;
	case 10: //厂休控投入
		DF_sprintf(pInfo->Info," 组号: %d#\r\n 类型: 厂休控投入\r\n 时间: %d时%d分\r\n 日期: %d月%d日",byGRPNo,Time.Hour,Time.Min,Time.Mon,Time.Day);
		break;
	case 11: //厂休控解除
		DF_sprintf(pInfo->Info," 组号: %d#\r\n 类型: 厂休控解除\r\n 时间: %d时%d分\r\n 日期: %d月%d日",byGRPNo,Time.Hour,Time.Min,Time.Mon,Time.Day);
		break;		
#endif
	case 12: //厂休控参数改变
		DF_sprintf(pInfo->Info," 组号: %d#\r\n 类型: 厂休参数改变\r\n 时间: %d时%d分\r\n 日期: %d月%d日",byGRPNo,Time.Hour,Time.Min,Time.Mon,Time.Day);
		break;			
	case 13: //时段控投入
		DF_sprintf(pInfo->Info," 组号: %d#\r\n 类型: 时段控投入\r\n 时间: %d时%d分\r\n 日期: %d月%d日",byGRPNo,Time.Hour,Time.Min,Time.Mon,Time.Day);
		break;
	case 14: //时段控解除
		DF_sprintf(pInfo->Info," 组号: %d#\r\n 类型: 时段控解除\r\n 时间: %d时%d分\r\n 日期: %d月%d日",byGRPNo,Time.Hour,Time.Min,Time.Mon,Time.Day);
		break;
	case 15: //时段结束
		DF_sprintf(pInfo->Info," 组号: %d#\r\n 轮次: 第%d轮\r\n 状态: 允许合闸\r\n 原因: 过时段",byGRPNo,dwArg1);
		break;
	case 16: //时段参数改变
		DF_sprintf(pInfo->Info," 组号: %d#\r\n 类型: 时段参数改变\r\n 时间: %d时%d分\r\n 日期: %d月%d日",byGRPNo,Time.Hour,Time.Min,Time.Mon,Time.Day);
		break;
	case 17: //月电控投入
		DF_sprintf(pInfo->Info," 组号: %d#\r\n 类型: 月电控投入\r\n 时间: %d时%d分\r\n 日期: %d月%d日",byGRPNo,Time.Hour,Time.Min,Time.Mon,Time.Day);
		break;
	case 18: //月电控解除
		DF_sprintf(pInfo->Info," 组号: %d#\r\n 类型: 月电控解除\r\n 时间: %d时%d分\r\n 日期: %d月%d日",byGRPNo,Time.Hour,Time.Min,Time.Mon,Time.Day);
		break;
	case 19: //月电控参数改变
		DF_sprintf(pInfo->Info," 组号: %d#\r\n 类型: 月电控参数变\r\n 时间: %d时%d分\r\n 日期: %d月%d日",byGRPNo,Time.Hour,Time.Min,Time.Mon,Time.Day);
		break;
	case 20: //购电控投入
		DF_sprintf(pInfo->Info," 组号: %d#\r\n 类型: 购电控投入\r\n 时间: %d时%d分\r\n 日期: %d月%d日",byGRPNo,Time.Hour,Time.Min,Time.Mon,Time.Day);
		break;
	case 21: //购电控解除
		DF_sprintf(pInfo->Info," 组号: %d#\r\n 类型: 购电控解除\r\n 时间: %d时%d分\r\n 日期: %d月%d日",byGRPNo,Time.Hour,Time.Min,Time.Mon,Time.Day);
		break;
	case 22: //购电控参数改变
		DF_sprintf(pInfo->Info," 组号: %d#\r\n 类型: 购电控参数变\r\n 时间: %d时%d分\r\n 日期: %d月%d日",byGRPNo,Time.Hour,Time.Min,Time.Mon,Time.Day);
		break;
	case 23: //遥控结果
		if(dwArg1)
			DF_sprintf(pInfo->Info," 类型: 遥控\r\n 轮次: 第%d轮\r\n 结果: 拉闸成功\r\n 时间: %d时%d分\r\n 日期: %d月%d日",dwArg0,Time.Hour,Time.Min,Time.Mon,Time.Day);
		else
			DF_sprintf(pInfo->Info," 类型: 遥控\r\n 轮次: 第%d轮\r\n 结果: 拉闸失败\r\n 时间: %d时%d分\r\n 日期: %d月%d日",dwArg0,Time.Hour,Time.Min,Time.Mon,Time.Day);
		break;
	case 24: //遥控解除
		DF_sprintf(pInfo->Info," 类型: 遥控\r\n 状态: 限电解除\r\n 轮次: 第%d轮\r\n 时间: %d时%d分\r\n 日期: %d月%d日",dwArg0,Time.Hour,Time.Min,Time.Mon,Time.Day);
		break;
	case 25: //电控结果
		if(HHBYTE(dwArg1) == MT_BEK)
			DF_sprintf(pInfo->Info," 轮次: 第%d轮\r\n 原因: 购电不足\r\n 结果: 拉闸成功",HLBYTE(dwArg1));
		else
			DF_sprintf(pInfo->Info," 轮次: 第%d轮\r\n 原因: 月电量超限\r\n 结果: 拉闸成功",HLBYTE(dwArg1));
		break;
	case 26: //功控结果
#if(MD_CSG2015)
		if(HHBYTE(dwArg1) == MT_PDPK)
			DF_sprintf(pInfo->Info," 轮次: 第%d轮\r\n 类型: 临时限电控\r\n 原因: 功率超限\r\n 结果: 拉闸成功",HLBYTE(dwArg1));
		else if(HHBYTE(dwArg1) == MT_FRPK)
			DF_sprintf(pInfo->Info," 轮次: 第%d轮\r\n 类型: 厂休控\r\n 原因: 功率超限\r\n 结果: 拉闸成功",HLBYTE(dwArg1));
		else
			DF_sprintf(pInfo->Info," 轮次: 第%d轮\r\n 类型: 时段控\r\n 原因: 功率超限\r\n 结果: 拉闸成功",HLBYTE(dwArg1));
#elif(MD_GB2008)
		if(HHBYTE(dwArg1) == MT_PDPK)
			DF_sprintf(pInfo->Info," 轮次: 第%d轮\r\n 类型: 下浮控\r\n 原因: 功率超限\r\n 结果: 拉闸成功",HLBYTE(dwArg1));
		else if(HHBYTE(dwArg1) == MT_BTPK)
			DF_sprintf(pInfo->Info," 轮次: 第%d轮\r\n 类型: 报停控\r\n 原因: 功率超限\r\n 结果: 拉闸成功",HLBYTE(dwArg1));
		else if(HHBYTE(dwArg1) == MT_FRPK)
			DF_sprintf(pInfo->Info," 轮次: 第%d轮\r\n 类型: 厂休控\r\n 原因: 功率超限\r\n 结果: 拉闸成功",HLBYTE(dwArg1));
		else
			DF_sprintf(pInfo->Info," 轮次: 第%d轮\r\n 类型: 时段控\r\n 原因: 功率超限\r\n 结果: 拉闸成功",HLBYTE(dwArg1));
#endif
		break;
	default: return;		
	}
	//关闭上一条告警
	pInfo->dwTime	= 0;
	if(p->wPopStatus)
	{
		p->wPopStatus	|= (1<<(p->byInfoWPtr%8));
		p->byInfoWPtr++;
	}
	else
	{
		p->wPopStatus	|= (1<<(p->byInfoWPtr%8));
		p->byInfoWPtr++;
		//.PopMsgWin();
	}
}

void AlmInfoWrite(BYTE byType,BYTE byGRPNo,DWORD *pPara)
{
TLcdInfo *p=gpLcdInfo;
TLcdAlmInfo *pInfo=&p->AlmInfo[byType];
int nTmp;

	if(byType >= 8)
		return;
	if( (DWORD)(gdwRunCount-dwLastKeyTime) < 60000 )
		return;
	switch(byType)
	{
#if(MD_CSG2015)
	case MT_YK: //遥控命令检查
		DF_sprintf(pInfo->Info," 类型: 遥控\r\n 状态: 告警\r\n 计时: 剩余%d秒\r\n 轮次: 第%d轮",pPara[0],pPara[1]);
		break;
	case MT_MEK: //月电控运行信息	
		DF_sprintf(pInfo->Info," 状态: 告警\r\n 类型: 月电控\r\n 电量: %dkWh\r\n 轮次告警值: %dkWh\r\n 轮次: 第%d轮",
			pPara[0],pPara[1],pPara[2]);
		break;
	case MT_BEK: //购电控运行信息	
		nTmp	= (int)(pPara[0]);
		if(nTmp < 0)
		{
			nTmp	= -nTmp;
			if(pPara[2])
			{
				DF_sprintf(pInfo->Info," 状态: 告警\r\n 类型: 购电控\r\n 欠费: %dkWh\r\n 定值: %dkWh\r\n 轮次: 第%d轮",
					nTmp,pPara[1],pPara[2]);
			}
			else
			{
				DF_sprintf(pInfo->Info," 状态: 告警\r\n 类型: 购电控\r\n 欠费: %dkWh\r\n 定值: %dkWh\r\n ",
					nTmp,pPara[1]);
			}
		}
		else
		{
			if(pPara[2])
			{
				DF_sprintf(pInfo->Info," 状态: 告警\r\n 类型: 购电控\r\n 剩余: %dkWh\r\n 定值: %dkWh\r\n 轮次: 第%d轮",
					pPara[0],pPara[1],pPara[2]);
			}
			else if(pPara[1])
			{
				DF_sprintf(pInfo->Info," 状态: 告警\r\n 类型: 购电控\r\n 剩余: %dkWh\r\n 告警: %dkWh\r\n",
					pPara[0],pPara[1]);
			}
			else
			{
				DF_sprintf(pInfo->Info," 状态: 告警\r\n 类型: 购电控\r\n 剩余: %dkWh\r\n 定值: %dkWh\r\n",
					pPara[0],pPara[1]);
			}
		}
		break;
	case MT_PDPK: //当前功率下浮控
		DF_sprintf(pInfo->Info," 状态: 告警\r\n 类型: 临时限电控\r\n 功率: %dkW\r\n 定值: %dkW\r\n 轮次: 第%d轮\r\n 计时: 剩余%d秒",
				pPara[0],pPara[1],pPara[2],pPara[3]);
		break;
	case MT_FRPK: //厂休控
		DF_sprintf(pInfo->Info," 状态: 告警\r\n 类型: 厂休控\r\n 功率: %dkW\r\n 定值: %dkW\r\n 轮次: 第%d轮\r\n 计时: 剩余%d秒",
				pPara[0],pPara[1],pPara[2],pPara[3]);
		break;
	case MT_TMPK: //时段控
		DF_sprintf(pInfo->Info," 状态: 告警\r\n 类型: 时段控\r\n 功率: %dkW\r\n 定值: %dkW\r\n 轮次: 第%d轮\r\n 计时: 剩余%d秒",
				pPara[0],pPara[1],pPara[2],pPara[3]);
		break;
#elif(MD_GB2008)
	case MT_YK: //遥控命令检查
		DF_sprintf(pInfo->Info," 类型: 遥控\r\n 状态: 告警\r\n 计时: 剩余%d秒\r\n 轮次: 第%d轮",pPara[0],pPara[1]);
		break;
	case MT_MEK: //月电控运行信息	
		DF_sprintf(pInfo->Info," 组号: %d#\r\n 状态: 告警\r\n 类型: 月电控\r\n 电量: %dkWh\r\n 定值: %dkWh\r\n 轮次: 第%d轮",
			byGRPNo,pPara[0],pPara[1],pPara[2]);
		break;
	case MT_BEK: //购电控运行信息	
		nTmp	= (int)(pPara[0]);
		if(nTmp < 0)
		{
			nTmp	= -nTmp;
			if(pPara[2])
			{
				DF_sprintf(pInfo->Info," 组号: %d#\r\n 状态: 告警\r\n 类型: 购电控\r\n 欠费: %dkWh\r\n 定值: %dkWh\r\n 轮次: 第%d轮",
					byGRPNo,nTmp,pPara[1],pPara[2]);
			}
			else
			{
				DF_sprintf(pInfo->Info," 组号: %d#\r\n 状态: 告警\r\n 类型: 购电控\r\n 欠费: %dkWh\r\n 定值: %dkWh\r\n ",
					byGRPNo,nTmp,pPara[1]);
			}
		}
		else
		{
			if(pPara[2])
			{
				DF_sprintf(pInfo->Info," 组号: %d#\r\n 状态: 告警\r\n 类型: 购电控\r\n 剩余: %dkWh\r\n 定值: %dkWh\r\n 轮次: 第%d轮",
					byGRPNo,pPara[0],pPara[1],pPara[2]);
			}
			else
			{
				DF_sprintf(pInfo->Info," 组号: %d#\r\n 状态: 告警\r\n 类型: 购电控\r\n 剩余: %dkWh\r\n 定值: %dkWh\r\n",
					byGRPNo,pPara[0],pPara[1]);
			}
		}
		break;
	case MT_PDPK: //当前功率下浮控
		DF_sprintf(pInfo->Info," 组号: %d#\r\n 状态: 告警\r\n 类型: 下浮控\r\n 功率: %dkW\r\n 定值: %dkW\r\n 轮次: 第%d轮\r\n 计时: 剩余%d秒",
				byGRPNo,pPara[0],pPara[1],pPara[2],pPara[3]);
		break;
	case MT_BTPK: //营业报停控	
		DF_sprintf(pInfo->Info," 组号: %d#\r\n 状态: 告警\r\n 类型: 报停控\r\n 功率: %dkW\r\n 定值: %dkW\r\n 轮次: 第%d轮\r\n 计时: 剩余%d秒",
				byGRPNo,pPara[0],pPara[1],pPara[2],pPara[3]);
		break;
	case MT_FRPK: //厂休控
		DF_sprintf(pInfo->Info," 组号: %d#\r\n 状态: 告警\r\n 类型: 厂休控\r\n 功率: %dkW\r\n 定值: %dkW\r\n 轮次: 第%d轮\r\n 计时: 剩余%d秒",
				byGRPNo,pPara[0],pPara[1],pPara[2],pPara[3]);
		break;
	case MT_TMPK: //时段控
		DF_sprintf(pInfo->Info," 组号: %d#\r\n 状态: 告警\r\n 类型: 时段控\r\n 功率: %dkW\r\n 定值: %dkW\r\n 轮次: 第%d轮\r\n 计时: 剩余%d秒",
				byGRPNo,pPara[0],pPara[1],pPara[2],pPara[3]);
		break;
#endif
	default	: //关闭对应的告警
		if(byType & 0x80)
		{
			byType &= 0x7f;
			p->wAlmStatus	&= ~(1<<byType);
		}
		return;
	}
	pInfo->dwTime	= 0;
	p->wAlmStatus	|= (1<<byType);
	if((BackLightOpenCnt < 5)||p->wPopStatus)
		return;
	//.PopMsgWin();
}

BOOL popInfoShow(void)
{
TLcdInfo *p=gpLcdInfo;
DWORD dwDelay=60*3;//默认3分钟
BYTE byLast=p->byInfoWPtr-8;
TStatusInfo *pInfo;
BYTE byI;

	if(p->wPopStatus == 0)
		return FALSE;
	p->wPopStatus	&= 0xFF;
	for(byI=0;byI<8;byI++,byLast++)
	{
		if(p->wPopStatus & (1<<(byLast%8)))
		{
			if((p->wPopStatus & (~(1<<(byLast%8))))|| p->wAlmStatus)
			{
				dwDelay	= 12;
			}
			pInfo=&p->Info[byLast%8];
			//弹出式信息显示(无其他告警时1分钟、有其他告警时6秒)
			pInfo->dwTime	+= 1;//OnTimeOut标准延时为1秒
			if((pInfo->dwTime > dwDelay)||((int)pInfo->dwTime < 0))
				p->wPopStatus &= ~(1<<(byLast%8));
			else
				break;
		}
	}
//	Trace("pop加入告警%d",byI);
	if(byI >= 8)	
		return FALSE;
	pCtrActMsg	= pInfo->Info;
	pCtrActMsg[299]	= 0;
//	*pbyVType	= pInfo->byVType;
	OpenBackLight();
	return TRUE;
}

BOOL almInfoShow(void)
{
TLcdInfo *p=gpLcdInfo;
TLcdAlmInfo *pInfo=p->AlmInfo;
BYTE byI;
	
	for(byI=0;byI<8;byI++,pInfo++)
	{
		if(p->wAlmStatus & (1<<byI))
		{
			pInfo->dwTime++;
			if((pInfo->dwTime >= 12)||((int)pInfo->dwTime < 0))
				p->wAlmStatus &= ~(1<<byI);
		}
	}
//	Trace("alm:%x",p->wAlmStatus);
	if(p->wAlmStatus == 0)
		return FALSE;
	pInfo=p->AlmInfo;
	for(byI=0;byI<8;byI++,p->byAlmPtr++)
	{
		if(p->wAlmStatus & (1<<(p->byAlmPtr%8)))
		{
			pInfo	+= (p->byAlmPtr%8);
			break;
		}
	}
	p->byAlmPtr++;
	pCtrActMsg	= pInfo->Info;
	pCtrActMsg[99]	= 0;
//	*pbyVType	= pInfo->byVType;
	OpenBackLight();
	return TRUE;
}
//#endif//#if(LCD_SHOW_MODE==LSM_1)