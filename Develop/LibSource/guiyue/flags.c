///////////////////////////////////////////////////////////////
//	文 件 名 :flags.c
//	文件功能 :有关规约基类标志位的一些操作
//	作    者 : 吴成谱
//	创建时间 : 2004年1月15日
//	项目名称 ：DF6200
//	操作系统 : 
//	备    注 :
//	历史记录： : 
//2014.7.2 加入电能表事件采集间隔控制(事件号125~127对应1~3级事件的采集周期)
//2015.01.21 zsm 增加浙江 电能表时间采集间隔控制里周期为月则判断月份改变了就采集一次三类事件
///////////////////////////////////////////////////////////////
#include "Flats.h"

#include "cgy.h"
TSetAdd tSetAdd;
DWORD gdwPlcCJTime;
///////////////////////////////////////////////////////////////
//	函 数 名 : GetFlag
//	函数功能 : 获取任务标志位
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
//	返 回 值 : DWORD 若标志位为空则返回0，否则非0
//	参数说明 : DWORD dwFlagNo 标志位的序号
///////////////////////////////////////////////////////////////
DWORD GetFlag(DWORD dwFlagNo)
{
TGy *p=(TGy *)GethGy();
	
	return GetDot(p->Flag,dwFlagNo,MAX_FLAGNO);
}

///////////////////////////////////////////////////////////////
//	函 数 名 : SetFlag
//	函数功能 : 设置任务标志位
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
//	返 回 值 : void
//	参数说明 : DWORD dwFlagNo，标志位的序号
///////////////////////////////////////////////////////////////
void  SetFlag(DWORD dwFlagNo)
{
TGy *p=(TGy *)GethGy();
	SetDot(p->Flag,dwFlagNo,MAX_FLAGNO);
}

///////////////////////////////////////////////////////////////
//	函 数 名 : ClearFlag
//	函数功能 : 清除任务标志位
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
//	返 回 值 : void
//	参数说明 : DWORD dwFlagNo 标志位的序号
///////////////////////////////////////////////////////////////
void  ClearFlag(DWORD dwFlagNo)
{
TGy *p=(TGy *)GethGy();
	ClearDot(p->Flag,dwFlagNo,MAX_FLAGNO);
}


///////////////////////////////////////////////////////////////
//	函 数 名 : CheckClearFlag
//	函数功能 : 检查并清除任务标志位
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
//	返 回 值 : BOOL 标志位置位则返回TRUE
//	参数说明 : DWORD dwFlagNo 标志位的序号
///////////////////////////////////////////////////////////////
BOOL  CheckClearFlag(DWORD dwFlagNo)
{
	if(!GetFlag(dwFlagNo))
		return FALSE;

	ClearFlag(dwFlagNo);
	return TRUE;
}


///////////////////////////////////////////////////////////////
//	函 数 名 : GetSFlagMap
//	函数功能 : 获取所有设备标志位的映象
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
//	返 回 值 : DWORD 若标志位为空则返回0，否则非0
//	参数说明 : DWORD dwFlagNo 标志位的序号
///////////////////////////////////////////////////////////////
DWORD GetSFlagMap(DWORD dwFlagNo)
{
TGy *p=(TGy *)GethGy();
	return GetDot(p->SFlagMap,dwFlagNo,MAX_FLAGNO);
}

///////////////////////////////////////////////////////////////
//	函 数 名 : SetSFlagMap
//	函数功能 : 设置设备映象标志位
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
//	返 回 值 : void
//	参数说明 : DWORD dwFlagNo 标志位序号
///////////////////////////////////////////////////////////////
void  SetSFlagMap(DWORD dwFlagNo)
{
TGy *p=(TGy *)GethGy();
	SetDot(p->SFlagMap,dwFlagNo,MAX_FLAGNO);
}

///////////////////////////////////////////////////////////////
//	函 数 名 : ClearSFlagMap
//	函数功能 : 清除设备映象标志位
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
//	返 回 值 : void
//	参数说明 : DWORD dwFlagNo 标志位的序号
///////////////////////////////////////////////////////////////
void  ClearSFlagMap(DWORD dwFlagNo)
{
TGy *p=(TGy *)GethGy();
	ClearDot(p->SFlagMap,dwFlagNo,MAX_FLAGNO);
}

///////////////////////////////////////////////////////////////
//	函 数 名 : GetSFlag
//	函数功能 : 获取设备标志位
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
//	返 回 值 : DWORD 若标志位为空则返回0，否则非0
//	参数说明 : DWORD dwFlagNo 标志位的序号
///////////////////////////////////////////////////////////////
DWORD GetSFlag(DWORD dwFlagNo,DWORD dwFlagType)
{
TGy *p=(TGy *)GethGy();
TMPInfo *pDI = p->pDI;
WORD wGetTime=0; //召唤间隔
WORD wNowTime; //现在的分钟数
TMPInfo *pUpDI; //上一个设备
DWORD dwRc;
TSysCfg *pSysCfg=&gSysCfg;
TPort *pPort=(TPort *)GethPort();
#if FUNC_METEREVENT
DWORD dwNowTime1;
WORD  wNowTime1;
WORD wTimeTmp;
DWORD dwTimeLast;
TTime gLastTime;
#endif//..#if FUNC_METEREVENT

	if(dwFlagNo>=MAX_FLAGNO)
		return 0;
	dwRc=GetDot(pDI->Flag,dwFlagNo,MAX_FLAGNO);
	if(dwRc == 0)
		return 0;
	//获取采集时间
	if(dwFlagType)
	{
#if FUNC_METEREVENT
		if((dwFlagNo >= 125)&&(dwFlagNo < 128))
		{//采集1、2、3类事件的采集
			DWORD dwCJTime=HIBYTE(pSysCfg->awEventCjUnit[dwFlagNo-125]);
			if(LOBYTE(pSysCfg->awEventCjUnit[dwFlagNo-125]) == 2)	
			{
				dwCJTime	= 60;
			}	
			else if(LOBYTE(pSysCfg->awEventCjUnit[dwFlagNo-125]) == 3)
				dwCJTime	= 1440;
			else if(LOBYTE(pSysCfg->awEventCjUnit[dwFlagNo-125]) == 4)
				dwCJTime	= 1;
			wGetTime		= (WORD)dwCJTime;				
		}else
#endif
		{
			if((pPort->byPhyNo < MAX_DWONPORT_NUM)&&pPort->byPhyNo)
				wGetTime	= pSysCfg->CJCfg[pPort->byPhyNo].byCjInterval;
			if(wGetTime > 15)
				wGetTime	= 1;
			if((wGetTime > 1)&&((pPort->byPhyNo < MAX_DWONPORT_NUM)&&pPort->byPhyNo))
			{//自动抄表日前2分钟
				wNowTime	= gSysTime.Hour*60+gSysTime.Min;
			#if(MD_GB2008)
				if((wNowTime < pSysCfg->CJCfg[pPort->byPhyNo-1].wCBStartTime)
					&&((wNowTime+2) >= pSysCfg->CJCfg[pPort->byPhyNo-1].wCBStartTime))
				{
					wGetTime	= 0;
				}
			#endif
			}
	#if(MD_CSG2015)
			if(pSysCfg->CJCfg[pPort->byPhyNo-1].byCjUnit == 1)
				wGetTime	= 60;
			else if(pSysCfg->CJCfg[pPort->byPhyNo-1].byCjUnit == 2)	
				wGetTime	= 1440;
			else if(pSysCfg->CJCfg[pPort->byPhyNo-1].byCjUnit == 3)	
				wGetTime	= 1440;
	#endif
		}
	}
	if(wGetTime)
	{
#if FUNC_METEREVENT
		if((dwFlagNo == 127)				//..是电表事件采集的三级--月采集
			&&(LOBYTE(pSysCfg->awEventCjUnit[dwFlagNo-125]) == 4)
			&&(pDI->TimeStamp[dwFlagNo]>0))
		{
			dwNowTime1 = Time2Min(&gSysTime);
			wNowTime1 = (WORD)dwNowTime1;
			if(wNowTime1>=(pDI->TimeStamp[dwFlagNo]))
			{
				wTimeTmp = wNowTime1-pDI->TimeStamp[dwFlagNo];
			}
			else
			{
				wTimeTmp = (WORD)((DWORD)wNowTime1+0xFFFF-(DWORD)pDI->TimeStamp[dwFlagNo]+1);
			}
			dwTimeLast = dwNowTime1-wTimeTmp;
			Min2Time(dwTimeLast,&gLastTime);
			if(gLastTime.Mon==gSysTime.Mon)
				return 0;
		}
		else
#endif//..#if FUNC_METEREVENT
		{
			wNowTime=(WORD)Var.dwRunTime;
			if((WORD)(wNowTime - pDI->TimeStamp[dwFlagNo]) < wGetTime )
				return 0;
		}
		if(p->wNo == 0)
		{//第一个设备
			return dwRc;
		}
		//获取上一设备的状态
		pUpDI = &p->apDI[p->wNo-1];
		if(GetDot(pUpDI->Flag,dwFlagNo,MAX_FLAGNO))
		{//上一设备没清
			if((WORD)(wNowTime - pUpDI->TimeStamp[dwFlagNo]) < wGetTime )
				return dwRc;
			return 0;
		}
	}
	return dwRc;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : SetSFlag
//	函数功能 : 设置设备标志位
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
//	返 回 值 : void
//	参数说明 : DWORD dwFlagNo 标志位的序号
///////////////////////////////////////////////////////////////
void  SetSFlag(DWORD dwFlagNo,DWORD dwFlagType)
{
TGy *p=(TGy *)GethGy();
TMPInfo *pDI =p->pDI;

	SetDot(pDI->Flag,dwFlagNo,MAX_FLAGNO);
	SetSFlagMap(dwFlagNo);
}

///////////////////////////////////////////////////////////////
//	函 数 名 : ClearSFlag
//	函数功能 : 清除设备标志位
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
//	返 回 值 : void
//	参数说明 : DWORD dwFlagNo 标志位的序号
///////////////////////////////////////////////////////////////
void  ClearSFlag(DWORD dwFlagNo,DWORD dwFlagType)
{
TGy *p=(TGy *)GethGy();
TMPInfo *pDI = p->pDI;
WORD wGetTime=0; //召唤间隔
DWORD dwChkTime; //上次要的时间
TSysCfg *pSysCfg=&gSysCfg;
TPort *pPort=(TPort *)GethPort();

	if(dwFlagNo>=MAX_FLAGNO)
		return;
	gdwPlcCJTime	= gdwRunCount;
	if(dwFlagType)
	{//获取采集时间(2008.3.22)//保证在类型为0时不修改时间
		if((pPort->byPhyNo < MAX_DWONPORT_NUM)&&pPort->byPhyNo)
		{
			wGetTime		= pSysCfg->CJCfg[pPort->byPhyNo-1].byCjInterval;
	#if(MD_CSG2015)
			if(pSysCfg->CJCfg[pPort->byPhyNo-1].byCjUnit == 1)
				wGetTime	= 60;
			else if(pSysCfg->CJCfg[pPort->byPhyNo-1].byCjUnit == 2)	
				wGetTime	= 1440;
			else if(pSysCfg->CJCfg[pPort->byPhyNo-1].byCjUnit == 3)	
				wGetTime	= 1440;
	#endif
		}
 		if(wGetTime > 60)
			wGetTime	= 1;
	}
	if(wGetTime)
	{
		dwChkTime	= Var.dwRunTime/wGetTime;
		dwChkTime	*= wGetTime;
		pDI->TimeStamp[dwFlagNo]= (WORD)dwChkTime;
	}
	ClearDot(pDI->Flag,dwFlagNo,MAX_FLAGNO);
}

///////////////////////////////////////////////////////////////
//	函 数 名 : SetAllSFlag
//	函数功能 : 设置所有设备标志位
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
//	返 回 值 : void
//	参数说明 : DWORD dwFlagNo 标志位的序号
///////////////////////////////////////////////////////////////
void  SetAllSFlag(DWORD dwFlagNo,DWORD dwFlagType)
{
TGy *p=(TGy *)GethGy();
TMPInfo *pDI = p->apDI;
WORD wNo,wMPNum=p->wMPNum;
	
	for(wNo=0;wNo<wMPNum;wNo++,pDI++)
	{
		SetDot(pDI->Flag,dwFlagNo,MAX_FLAGNO);
	}
	SetSFlagMap(dwFlagNo);
}

///////////////////////////////////////////////////////////////
//	函 数 名 : CheckClearSFlag
//	函数功能 : 检查并清除设备标志位
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
//	返 回 值 : BOOL 标志位置位则返回TRUE
//	参数说明 : DWORD dwFlagNo 标志位的序号
///////////////////////////////////////////////////////////////
BOOL  CheckClearSFlag(DWORD dwFlagNo,DWORD dwFlagType)
{
	if(!GetSFlag(dwFlagNo,dwFlagType))
		return FALSE;

	ClearSFlag(dwFlagNo,dwFlagType);
	return TRUE;
}

/**************************************************************
 *	函 数 名 : GetAddrSetInfo
 *	函数功能 : 
 *	处理过程 : 
 *	备    注 : 
 *	作    者 : Administrator
 *	时    间 : 2007年9月29日
 *	返 回 值 : BOOL
 *	参数说明 : DWORD *pdwAddr,
//				WORD *pwExAddr
**************************************************************/
BOOL GetAddrSetInfo(DWORD *pdwAddr,WORD *pwExAddr)
{
WORD wMPNo=GetMP();	
TMP *pMP;

	if((WORD)(wMPNo-MP_STARTNO) >= MAX_MP_NUM)
		return FALSE;
	pMP	= pGetMP(wMPNo);
	if((pMP->dwPortID == tSetAdd.dwID) && tSetAdd.byCount) 
	{
		tSetAdd.byCount--;
		*pdwAddr	= tSetAdd.dwAddr;
		*pwExAddr	= tSetAdd.wAddrEx;
		return TRUE;
	}
	if((!tSetAdd.byResult) && (!tSetAdd.byCount))
		tSetAdd.byResult = 1;//设置失败
	return FALSE;
}
