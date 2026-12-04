///////////////////////////////////////////////////////////////
//	文 件 名 :gyswitch.c
//	文件功能 :规约基类中有关设备切换的操作
//	作    者 : 吴成谱
//	创建时间 : 2004年2月4日
//	项目名称 ：DF6200
//	操作系统 : 
//	备    注 :
//	历史记录： : 
//2014.7.2 加入电能表事件采集间隔控制(事件号125~127对应1~3级事件的采集周期)
//2015.01.21 zsm 增加浙江 电能表时间采集间隔控制里周期为月则判断月份改变了就采集一次三类事件
///////////////////////////////////////////////////////////////
#include "Flats.h"
#include "cgy.h"

///////////////////////////////////////////////////////////////
//	函 数 名 : SwitchToNext
//	函数功能 : 切换到下一设备
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
//	返 回 值 : BOOL 目前全部返回TRUE
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL SwitchToNext(void)
{
TGy *pGy=(TGy *)GethGy();
WORD wMPNum=pGy->wMPNum;

	if(wMPNum < 2)
		return TRUE;
	pGy->wNo++;
	if(pGy->wNo >= wMPNum)
		pGy->wNo = 0;
	pGy->pDI = (TMPInfo *)&pGy->apDI[pGy->wNo];
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : SwitchToAddr
//	函数功能 : 切换到指定地址的模块
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
//	返 回 值 : BOOL 切换成功则返回TRUE
//	参数说明 : DWORD dwAddress 指定的地址
///////////////////////////////////////////////////////////////
BOOL SwitchToAddr(DWORD dwAddress)
{
TGy *pGy=(TGy *)GethGy();
WORD wMPNum=pGy->wMPNum;
TMPInfo *pDI=(TMPInfo *)pGy->apDI;
WORD wNo;
TMP *pMP;
	
	for(wNo=0;wNo<wMPNum;wNo++,pDI++)
	{
		pMP	= pGetMP(pDI->wMPNo);
		if((pMP->byValid == 0)||(pMP->byType != MP_METER))
			continue;
		if(pMP->Cfg.Met.dwAddr == dwAddress)
		{
			pGy->wNo	= wNo;
			pGy->pDI	= pDI;
			return TRUE;
		}
	}
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : SwitchToExAddr
//	函数功能 : 切换到指定地址的模块(扩展)
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
//	返 回 值 : BOOL 切换成功则返回TRUE
//	参数说明 : DWORD dwAddress,
//				WORD wExAddr
///////////////////////////////////////////////////////////////
BOOL SwitchToExAddr(DWORD dwAddress,WORD wExAddr)
{
TGy *pGy=(TGy *)GethGy();
WORD wNo,wMPNum=pGy->wMPNum;
TMPInfo *pDI=(TMPInfo *)pGy->apDI;
WORD wExAddr1;
TMP *pMP;
DWORD dwAddr;
BYTE byAddr[6],byI;
	
	for(wNo=0;wNo<wMPNum;wNo++,pDI++)
	{
		pMP	= pGetMP(pDI->wMPNo);
		if(NULLP == pMP)
			continue;
		byAddr[0] = LLBYTE(pMP->Cfg.Met.dwAddr);
		byAddr[1] = LHBYTE(pMP->Cfg.Met.dwAddr);
		byAddr[2] = HLBYTE(pMP->Cfg.Met.dwAddr);
		byAddr[3] = HHBYTE(pMP->Cfg.Met.dwAddr);
		byAddr[4] = LOBYTE(pMP->Cfg.Met.wAddrEx);
		byAddr[5] = HIBYTE(pMP->Cfg.Met.wAddrEx);
		for(byI=0;byI<6;byI++)
		{
			if(byAddr[byI]>0xA0)
				byAddr[byI] = 0;
		}
		dwAddr = MDW(byAddr[3],byAddr[2],byAddr[1],byAddr[0]);
		wExAddr1 = MW(byAddr[5],byAddr[4]);
		if((dwAddr == dwAddress)&&(wExAddr1 == wExAddr))
		{
			pGy->wNo	= wNo;
			pGy->pDI	= pDI;
			return TRUE;
		}
		if(wMPNum==1)
		{
			if((dwAddr == 0x99999999)&&(wExAddr1 == 0x9999))
			{
				pGy->wNo	= wNo;
				pGy->pDI	= pDI;
				return TRUE;
			}
			if((dwAddr == 0xAAAAAAAA)&&(wExAddr1 == 0xAAAA))
			{
				pGy->wNo	= wNo;
				pGy->pDI	= pDI;
				return TRUE;
			}
		}
	}
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : SwitchToSFlag
//	函数功能 : 切换到标志位置位的模块
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
//	返 回 值 : BOOL 切换成功则返回TRUE
//	参数说明 : DWORD dwFlagNo 标志位序号
///////////////////////////////////////////////////////////////
BOOL  SwitchToSFlag(DWORD dwFlagNo,DWORD dwFlagType)
{
TGy *pGy=(TGy *)GethGy();
WORD wMPNum=pGy->wMPNum;
TMPInfo *pDI=(TMPInfo *)pGy->apDI;
WORD wNo;
WORD wGetTime=0; //召唤间隔
WORD wNowTime;
DWORD dwChkTime;
TSysCfg *pSysCfg=&gSysCfg;
TPort *pPort=(TPort *)GethPort();
#if(MUSER==MAR_ZHE_JIANG)
#if FUNC_METEREVENT
DWORD dwNowTime1;
WORD  wNowTime1;
WORD wTimeTmp;
DWORD dwTimeLast;
TTime gLastTime;
#endif//..#if FUNC_METEREVENT
#endif//..#if(MUSER==MAR_ZHE_JIANG)
//速度优化1
	if(!GetSFlagMap(dwFlagNo))
		return FALSE;
#if FUNC_METEREVENT
	if((dwFlagNo >= 125)&&(dwFlagNo < 128))
	{//采集1、2、3类事件的采集
		DWORD dwCJTime=HIBYTE(pSysCfg->awEventCjUnit[dwFlagNo-125]);
		if(dwCJTime == 0)
			dwCJTime	= pSysCfg->CJCfg[pPort->byPhyNo-1].byCjInterval;
		if(LOBYTE(pSysCfg->awEventCjUnit[dwFlagNo-125]) == 2)	
			dwCJTime	*= 60;
		else if(LOBYTE(pSysCfg->awEventCjUnit[dwFlagNo-125]) == 3)
			dwCJTime	*= 1440;
		else if(LOBYTE(pSysCfg->awEventCjUnit[dwFlagNo-125]) == 4)
#if(MUSER==MAR_ZHE_JIANG)				
			dwCJTime	= 1;		//..为的是pDI->TimeStamp[dwFlagNo]= (WORD)dwChkTime; 就是用的当前时间
#else
		dwCJTime	*= 1440*30;
#endif
#if(MUSER==MAR_ZHE_JIANG)
		if(dwCJTime > 43200)
			dwCJTime = 43200;
#else
		if(dwCJTime > 1440)
			dwCJTime = 1440;
#endif
		wGetTime		= (WORD)dwCJTime;				
	}else
#endif
	{
		if((pPort->byPhyNo < 3)&&pPort->byPhyNo)
			wGetTime	= pSysCfg->CJCfg[pPort->byPhyNo-1].byCjInterval;
#if MUSER==MAR_SHAN_DONG
		if(wGetTime > 60)
			wGetTime	= 60;
#else
		if(wGetTime > 15)
			wGetTime	= 1;
#endif
	}
	if(wGetTime)
	{
		wNowTime	= gSysTime.Hour*60+gSysTime.Min;
		if((wNowTime >= pSysCfg->wMins_AutoDay)
			||((wNowTime+2) < pSysCfg->wMins_AutoDay))
		{
#if(MUSER==MAR_ZHE_JIANG)
#if FUNC_METEREVENT
			if((dwFlagNo == 127)  //..是电表事件采集的三级--月采集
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
					return FALSE; 
			}
			else
#endif//..#if FUNC_METEREVENT
#endif//..#if(MUSER==MAR_ZHE_JIANG)
			{				
				wNowTime=(WORD)Var.dwRunTime;
				if((WORD)(wNowTime - pDI->TimeStamp[dwFlagNo]) < wGetTime )
					return FALSE;
			}
		}
		else
			wGetTime	= 0;
	}
	//查询
	for(wNo=0;wNo<wMPNum;wNo++,pDI++)
	{
		pGy->pDI	= pDI;
		pGy->wNo	= wNo;
		if(GetSFlag(dwFlagNo,0))
		{//不必再判类型
			ClearSFlag(dwFlagNo,0);//
			return TRUE;
		}
	}
	//优化3
	if(wGetTime)
	{
		pDI = (TMPInfo *)pGy->apDI;
		dwChkTime=Var.dwRunTime/wGetTime;
		dwChkTime*=wGetTime;
		pDI->TimeStamp[dwFlagNo]= (WORD)dwChkTime;
	}
	//优化4
	ClearSFlagMap(dwFlagNo);
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : GetAddr
//	函数功能 : 获取当前设备地址
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
//	返 回 值 : DWORD 地址
//	参数说明 : void
///////////////////////////////////////////////////////////////
DWORD GetAddr(void)
{
TMP *pMP=pGetMP(GetMP());
	
	if(NULLP == pMP)
		return 0xFFFFFFFF;
	return pMP->Cfg.Met.dwAddr;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : GetAddrEx
//	函数功能 : 获取扩展地址
//	处理过程 : 
//	备    注 : 用于6字节地址的规约
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
//	返 回 值 : WORD 扩展的地址
//	参数说明 : void
///////////////////////////////////////////////////////////////
WORD GetAddrEx(void)
{
TMP *pMP=pGetMP(GetMP());
	
	if(NULLP == pMP)
		return 0xFFFF;
	return pMP->Cfg.Met.wAddrEx;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : GetTx
//	函数功能 : 获取当前规约的发送缓冲区控制指针
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
//	返 回 值 : TTx* 当前规约的发送缓冲区控制指针
//	参数说明 : void
///////////////////////////////////////////////////////////////
TTx* GetTx(void)
{
TGy *p=(TGy *)GethGy();
	return &p->Tx;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : GetRx
//	函数功能 : 获取当前规约的接收缓冲区控制指针
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月4日
//	返 回 值 : TRx* 当前规约的接收缓冲区控制指针
//	参数说明 : void
///////////////////////////////////////////////////////////////
TRx *GetRx(void)
{
TGy *p=(TGy *)GethGy();
	return &p->Rx;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : GetRxFm
//	函数功能 : 获取接收报文缓冲区首址
//	处理过程 : 
//	备    注 : 
//	作    者 : 吴成谱
//	时    间 : 2004年2月7日
//	返 回 值 : HPARA
//	参数说明 : void
///////////////////////////////////////////////////////////////
HPARA GetRxFm(void)
{
TGy *p=(TGy *)GethGy();
TRx *pRx=&p->Rx;

	return &pRx->pBuf[pRx->dwRptr];
}

///////////////////////////////////////////////////////////////
//	函 数 名 : SwitchToFirst
//	函数功能 : 切换到第一个设备
//	处理过程 : 
//	备    注 : 
//	作    者 : 赵红军
//	时    间 : 2012年8月17日
//	返 回 值 : BOOL 目前全部返回TRUE
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL SwitchToFirst(void)
{
TGy *pGy=(TGy *)GethGy();

	pGy->wNo = 0;
	pGy->pDI = pGy->apDI;
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : ResetHisDayCJ
//	函数功能 : 复位历史冻结数据采集
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年4月13日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL ResetHisDayCJ(void)
{//0点复归数据采集标识(是同一天返回，其余均补抄一天)
TPort *pPort=(TPort *)GethPort();

	return mpResetHisDayCJ(pPort->byPhyNo);
}

///////////////////////////////////////////////////////////////
//	函 数 名 : SwitchCheck
//	函数功能 : 切换到下一轮检查
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjy
//	时    间 : 2015年4月22日
//	返 回 值 : void
//	参数说明 : WORD wMPNo
///////////////////////////////////////////////////////////////
void SwitchCheck(WORD wMPNo)
{//切换到下一轮时检查补抄历史数据是否到了该存贮时间
TPort *pPort=(TPort *)GethPort();

	mpSwitchCheck(pPort->byPhyNo,wMPNo);
}

//增加直接对电表进行控制的操作
#if(MD_CSG2015)
BOOL CSGCtrlIsValid(WORD *pwMPNo,BYTE *pbyCtrlType)
{
TGy *p=(TGy *)GethGy();
TMPInfo *pDI = p->pDI;
WORD wI;

	for(wI=0;wI<p->wMPNum;wI++)
	{
		if(mp_CSGCtrlIsValid(p->apDI[wI].wMPNo,pbyCtrlType))
		{
			*pwMPNo	= p->apDI[wI].wMPNo;				
			return TRUE;
		}		
	}
	return FALSE;
}
#endif
