///////////////////////////////////////////////////////////////
//	文 件 名 : 376_2.c
//	文件功能 : 
//	作    者 : 赵红军
//	创建时间 : 2009年3月13日
//	项目名称 ：版本管理
//	操作系统 : 
//	备    注 : 
//	历史记录 : 
// 2014.05.10 zhj 修改TxAfn03_F10函数，收到模块最大监控超时时间时修改规约接收等待延时参数（用于主动抄表）
// 2014.05.21 zhj 删除上一条修改，改用其它方式控制主动抄表时的接收超时
// 2014.06.04 zhj 增加TxAfn15_F1文件传输函数用于载波模块升级
// 2014.08.25 zhj 为关键步骤添加FreshRTSta操作，用于液晶实时监视路由工作状态
// 2014.09.15 zhj 在查询运行状态10F4时增加对无线入网节点数据量的处理，并增加启动组网接口函数
// 2014.11.29 zhj 增加TxAfn11_F8函数（路由节点请求队列预告）定义用于浙江事件上报
///////////////////////////////////////////////////////////////
#include "Flats.h"
#if(MT_MODULE == MT_DF6203_JZQ)
#include "ZbDef.h"
#include "RouterDrv.h"

///////////////////////////////////////////////////////////////
//	函 数 名 : RecDeal
//	函数功能 : 接收处理698帧
//	处理过程 : 判断接收帧的Afn/Fn是否与预期相符
//	备    注 : 相符则将Fn之后数据域交AfnFun处理
//	作    者 : 
//	时    间 : 2009年11月7日
//	返 回 值 : BOOL
//	参数说明 : BYTE byAfn, WORD wFn, BYTE* pBuf,FB_HD AfnFun
///////////////////////////////////////////////////////////////
BOOL RecDeal(BYTE byAfn, WORD wFn, BYTE* pBuf,  FB_HD AfnFun)
{
T376_2TxFm1 *pRxFm=(T376_2TxFm1 *)pBuf;
BYTE* pAddr = (BYTE*)(pRxFm+1);
BYTE byLen,DT1,DT2;
WORD wFmLen;

	CHECKPTR(pRxFm,FALSE);
	wFmLen=pRxFm->wLen;
	wFmLen -= 12;		//减去固定长度和信息域
	if(pRxFm->byInfoModule & 0x04)	//通讯模块标示
	{
		byLen = 6*2;
		pAddr += byLen;	//地址域去掉
		wFmLen -= byLen;
	}
	if(byAfn != pAddr[0])
	{
		//Trace("byAfn(%x) != pAddr(%x)",byAfn,pAddr[0]);
		return FALSE;
	}
	wFmLen--;
	DT1 = 1<<((wFn-1)%8);
	DT2 = (wFn-1)/8;
	if(MW(DT1,DT2)!=MW(pAddr[1],pAddr[2]))
	{
		//Trace("wFn err");
		return FALSE;
	}
	wFmLen -= 2;
	if(AfnFun == NULL)
	{
		return TRUE;
	}

	return AfnFun(&pAddr[3], wFmLen);	
}

BYTE RecDealEx(BYTE byAfn, WORD wFn, BYTE* pBuf)
{
T376_2TxFm1 *pRxFm=(T376_2TxFm1 *)pBuf;
BYTE* pAddr = (BYTE*)(pRxFm+1);
BYTE DT1,DT2;

	if(byAfn != pAddr[0])
		return 0xFF;

	DT1 = 1<<((wFn-1)%8);
	DT2 = (wFn-1)/8;
	if(MW(DT1,DT2)!=MW(pAddr[1],pAddr[2]))
	{
		return 0xFF;
	}
	return pAddr[3];	
}

//////////////////////////////////////////////////////////////////
//	函 数 名 : TxAfn00_F1
//	函数功能 : 确认
//	处理过程 : 
//	备    注 : 
//	作    者 : 赵红军
//	时    间 : 2009年11月6日
//	返 回 值 : void
//	参数说明 : WORD wChlSta-信道状态 WORD wDelay-等待时间
//////////////////////////////////////////////////////////////////
void TxAfn00_F1(DWORD dwChlSta,WORD wDelay)
{
BYTE byBuf[6];

	byBuf[0] = LLBYTE(dwChlSta);
	byBuf[1] = LHBYTE(dwChlSta);
	byBuf[2] = HLBYTE(dwChlSta);
	byBuf[3] = HHBYTE(dwChlSta);
	byBuf[4] = LOBYTE(wDelay);
	byBuf[5] = HIBYTE(wDelay);
	Tx_698Fm0(AFN00,F1,byBuf,6);
	RT698_TxDirect();
}

//////////////////////////////////////////////////////////////////
//	函 数 名 : TxAfn00_F2
//	函数功能 : 否认
//	处理过程 : 
//	备    注 : 
//	作    者 : 赵红军
//	时    间 : 2009年11月6日
//	返 回 值 : void
//	参数说明 : BYTE byErrID-错误代码
//////////////////////////////////////////////////////////////////
void TxAfn00_F2(BYTE byErrID)
{
	Tx_698Fm0(AFN00,F2,&byErrID,1);
	RT698_TxDirect();
}

///////////////////////////////////////////////////////////////
//	函 数 名 : TxAfn01_F1
//	函数功能 : 硬件初始化
//	处理过程 : 
//	备    注 : 
//	作    者 : 王选友
//	时    间 : 2009年10月14日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL TxAfn01_F1(void)
{
BYTE* pResult;

	if(TxCmd0(AFN01,F1,NULL,0, 2000,1,&pResult))
	{
		
		if(RecDeal(AFN00, F1, pResult, NULL))
		{
			return TRUE;
		}
	}
	return FALSE;
}

BOOL RxAfn01_F2(BYTE* pBuf, BYTE byLen)
{
DWORD dwRecLen=0;
WORD wDelay;

	dwRecLen += 4;
	wDelay = MW(pBuf[dwRecLen+1],pBuf[dwRecLen]);
	MySleep(1000*((wDelay<30) ? wDelay:30));

	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : TxAfn01_F2
//	函数功能 : 参数区初始化
//	处理过程 : 
//	备    注 : 
//	作    者 : 王选友
//	时    间 : 2009年10月14日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL TxAfn01_F2(void)
{
BYTE* pResult;

	if(TxCmd0(AFN01,F2,NULL,0, 30000,1,&pResult))
	{
		if(RecDeal(AFN00, F1, pResult, (FB_HD)RxAfn01_F2))
		{
			return TRUE;
		}
	}

	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : TxAfn01_F3
//	函数功能 : 数据区初始化
//	处理过程 : 
//	备    注 : 
//	作    者 : 王选友
//	时    间 : 2009年10月14日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL TxAfn01_F3(void)
{
BYTE* pResult;

	if(TxCmd0(AFN01,F3,NULL,0, 2000,1,&pResult))
	{
		if(RecDeal(AFN00, F1, pResult, NULL))
		{
			return TRUE;
		}
	}

	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : TxAfn02_F1
//	函数功能 : 转发命令
//	处理过程 : 
//	备    注 : 直抄
//	作    者 : 赵红军
//	时    间 : 2009年11月14日
//	返 回 值 : BYTE - MAT_OK/MAT_ERR/MAT_NOASW
//	参数说明 : DWORD dwDAddr,WORD wDAddEx,
//			BYTE* pData,BYTE byLen,
//			BYTE** szPtr, DWORD *pdwRecLen		//返回的645报文
///////////////////////////////////////////////////////////////
BYTE TxAfn02_F1(DWORD dwDAddr,WORD wDAddEx,BYTE* pData, BYTE byLen, BYTE** szPtr, DWORD *pdwRecLen)
{
TRouter *p=GetRouterApp();
T376_2TxFm1 *pRxFm;
BYTE* pAddr;
BYTE* pResult;
DWORD dwRecLen;
BYTE byRc,byAddrLen;
WORD wTimeOut=400;
TRouterInfo *pRInfo=GetRouterInfo();

	if(pRInfo->byChipType==MCHIP_RL) //锐拔无线模块先返回确认帧
		p->byAckFirst = 1;
	byRc = TxCmd1(dwDAddr,wDAddEx,0,NULL,AFN02,F1,pData,byLen, pRInfo->wMaxTimeout*1000,1,&pResult,&dwRecLen);

	if(byRc==MAT_OK)
	{
		if(!RecDeal(AFN02, F1, pResult, NULL))
			return MAT_ERR;

		//68 40 81 04 02 02 EF 00 00 56 56 31 50 27 09 AA AA 00 00 00 00 13 01 00 02 24 68 56 56 31 50 27 09 68 91 18 33 32 34 33 49 58 3A 33 59 A3 34 33 53 44 35 33 47 48 35 33 89 5B 34 33 54 16 21 16
		pRxFm = (T376_2TxFm1 *)pResult;
		pAddr = (BYTE*)(pRxFm+1);
		if(pRxFm->byInfoModule & 0x04)	//通讯模块标示
		{
			byAddrLen = 6*2;
			pAddr += byAddrLen;	//地址域去掉
		}
		pAddr += 3;	//跳过AFN-Fn
		pAddr ++;	//跳过规约类型
		*pdwRecLen = pAddr[0];
		*szPtr = &pAddr[1];
	}
	return byRc;
}

BOOL RxAfn03_F1(BYTE* pBuf, DWORD dwLen)
{
TRouterInfo *pRInfo=GetRouterInfo();
DWORD dwRecLen=0;

	//厂商代码
	ReverseCpy(pRInfo->szFactory,&pBuf[dwRecLen],2);
	switch(MW(pRInfo->szFactory[0],pRInfo->szFactory[1]))
	{
	case 0x4553:	pRInfo->byChipType = MCHIP_ES;		break; 
	case 0x5443:	pRInfo->byChipType = MCHIP_TC;		break; 
	case 0x4358:	pRInfo->byChipType = MCHIP_XC;		break;  
	case 0x3031:	pRInfo->byChipType = MCHIP_RC;		break;  
	case 0x4D49:	pRInfo->byChipType = MCHIP_MI;		break;  
	case 0x5353:	pRInfo->byChipType = MCHIP_SS;		break;  
	case 0x4C48:    pRInfo->byChipType = MCHIP_LM;		break; 
	case 0x4C52:    pRInfo->byChipType = MCHIP_RL;		break; 
	case 0x4346:	pRInfo->byChipType = MCHIP_FC;		break;
	case 0x5253:	pRInfo->byChipType = MCHIP_SR;		break;
	case 0x5248:	pRInfo->byChipType = MCHIP_HR;		break;
	case 0x584D:	pRInfo->byChipType = MCHIP_MX;		break;
	case 0x5359:	pRInfo->byChipType = MCHIP_SY;		break;
	case 0x5A43:	pRInfo->byChipType = MCHIP_ZC;		break;
	default:		pRInfo->byChipType = 0xFF;		Trace("新模块-厂商代码[%c%c]",pRInfo->szFactory[0],pRInfo->szFactory[1]);
	}
	dwRecLen += 2;
	//芯片代码
	memcpy(pRInfo->szChip,&pBuf[dwRecLen],2);
	dwRecLen += 2;
	//版本时间
	DF_sprintf(pRInfo->szPrgTime,"%04d-%02d-%02d",Bcd2Bin(pBuf[dwRecLen+2])+2000,Bcd2Bin(pBuf[dwRecLen+1]),Bcd2Bin(pBuf[dwRecLen]));
	dwRecLen += 3;
	//版本号
	if(pRInfo->byChipType==MCHIP_RL || pRInfo->byChipType==MCHIP_SR || pRInfo->byChipType==MCHIP_FC)
	{
		DF_sprintf(pRInfo->szVer,"%02d%02d",Bcd2Bin(pBuf[dwRecLen]),Bcd2Bin(pBuf[dwRecLen+1]));
	}
	else
	{
		DF_sprintf(pRInfo->szVer,"%02d%02d",Bcd2Bin(pBuf[dwRecLen+1]),Bcd2Bin(pBuf[dwRecLen]));
	}
	dwRecLen += 2;
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : TxAfn03_F1
//	函数功能 : 厂商代码和版本信息
//	处理过程 : 
//	备    注 : 
//	作    者 : 王选友
//	时    间 : 2009年10月14日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL TxAfn03_F1(void)
{
BYTE* pResult;

	if(TxCmd0(AFN03,F1,NULL,0, 1000,1,&pResult))
	{
		if(RecDeal(AFN03, F1, pResult, (FB_HD)RxAfn03_F1))
		{
			return TRUE;
		}
	}

	return FALSE;
}

BOOL RxAfn03_F2(BYTE* pBuf, DWORD dwLen)
{
TRouterInfo *pRInfo=GetRouterInfo();

	pRInfo->byNoise = pBuf[0];

	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : TxAfn03_F2
//	函数功能 : 噪声值
//	处理过程 : 
//	备    注 : 
//	作    者 : 王选友
//	时    间 : 2009年10月14日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL TxAfn03_F2(void)
{
BYTE* pResult;

	if(TxCmd0(AFN03,F2,NULL,0, 2000,1,&pResult))
	{
		if(RecDeal(AFN03, F2, pResult, (FB_HD)RxAfn03_F2))
		{
			return TRUE;
		}
	}

	return FALSE;
}


BOOL RxAfn03_F3(BYTE* pBuf, DWORD dwLen)
{
BYTE byTotalNum, byNum, byNo;
DWORD dwAddr, dwRecLen=0;
WORD wAddEx;
TMP *pMP;

	byTotalNum = pBuf[dwRecLen++];
	byNum = pBuf[dwRecLen++];

	for(byNo=0; byNo<byNum; byNo++)
	{
		wAddEx = MW(pBuf[dwRecLen],pBuf[dwRecLen+1]);
		dwAddr = MDW(pBuf[dwRecLen+2],pBuf[dwRecLen+3],pBuf[dwRecLen+4],pBuf[dwRecLen+5]);
		dwRecLen += 6;
		pMP = pGetMPEx(dwAddr,wAddEx);
		if(pMP == NULLP)
			return FALSE;
		pMP->Cfg.Met.tMeterWork.byCSQ       = (pBuf[dwRecLen]>>4);
		pMP->Cfg.Met.tMeterWork.byRelayDeep = (pBuf[dwRecLen]&0xF);
		//侦听次数
		pMP->Cfg.Met.tMeterWork.byListen    = (pBuf[dwRecLen+1]&0x1F);
		dwRecLen += 2;
	}
	
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : TxAfn03_F3
//	函数功能 : 载波从节点侦听信息
//	处理过程 : 
//	备    注 : 
//	作    者 : 王选友
//	时    间 : 2009年10月14日
//	返 回 值 : BOOL
//	参数说明 : BYTE byNetStart,
//				 BYTE byNetNum
///////////////////////////////////////////////////////////////
BOOL TxAfn03_F3(BYTE byNetStart, BYTE byNetNum)
{
BYTE* pResult;
BYTE byBuf[10];
BYTE byLen=0;

	byBuf[byLen++] = byNetStart;
	byBuf[byLen++] = byNetNum;
	if(TxCmd0(AFN03,F3,byBuf,byLen, 2000,1,&pResult))
	{
		if(RecDeal(AFN03, F3, pResult, (FB_HD)RxAfn03_F3))
		{
			return TRUE;
		}
	}

	return FALSE;
}

BOOL RxAfn03_F4(BYTE* pBuf, DWORD dwLen)
{
TRouterInfo *pRInfo=GetRouterInfo();
BYTE DI[6];

	memcpy(&DI[0],pBuf,6);
	InvertBuf(6,&DI[0]);
	if(memcmp(pRInfo->szMainNet,DI,6) == 0)
	{
		return TRUE;
	}
	if(TxAfn05_F1((BYTE*)pRInfo->szMainNet))
	{
		return TRUE;
	}
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : TxAfn03_F4
//	函数功能 : 载波主节点地址
//	处理过程 : 
//	备    注 : 
//	作    者 : 王选友
//	时    间 : 2009年10月14日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL TxAfn03_F4(void)
{
BYTE* pResult;

	FreshRTSta(RTST_CHKMAINID, NULLP, NULLP, NULLP);
	if(TxCmd0(AFN03,F4,NULL,0, 2500,1,&pResult))
	{
		if(RecDeal(AFN03, F4, pResult, (FB_HD)RxAfn03_F4))
		{
			FreshRTSta(RTST_CHKMAINID, 0, NULLP, 1);
			return TRUE;
		}
	}
	FreshRTSta(RTST_CHKMAINID, 0, NULLP, 2);
	return FALSE;
}

BOOL RxAfn03_F5(BYTE* pBuf, DWORD dwLen)
{
TRouterInfo *pRInfo=GetRouterInfo();

	pRInfo->wMainStatuse = MW(pBuf[1],pBuf[0]);
	pRInfo->byCBMode = (pBuf[0]>>6);
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : TxAfn03_F5
//	函数功能 : 载波主节点状态字和载波速率
//	处理过程 : 
//	备    注 : 
//	作    者 : 王选友
//	时    间 : 2009年10月14日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL TxAfn03_F5(void)
{
BYTE* pResult;

	if(TxCmd0(AFN03,F5,NULL,0, 2000,1,&pResult))
	{
		if(RecDeal(AFN03, F5, pResult, (FB_HD)RxAfn03_F5))
		{
			return TRUE;
		}
	}

	return FALSE;
}

BOOL RxAfn03_F6(BYTE* pBuf, DWORD dwLen)
{
TRouterInfo *pRInfo=GetRouterInfo();

	pRInfo->byHasTurb = pBuf[0];

	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : TxAfn03_F6
//	函数功能 : 载波主节点干扰状态
//	处理过程 : 
//	备    注 : 
//	作    者 : 王选友
//	时    间 : 2009年10月14日
//	返 回 值 : BOOL
//	参数说明 : BYTE byTime
///////////////////////////////////////////////////////////////
BOOL TxAfn03_F6(BYTE byTime)
{
BYTE* pResult;
BYTE byBuf[10];
BYTE byLen=0;

	byBuf[byLen++] = byTime;

	if(TxCmd0(AFN03,F6,byBuf,byLen, 2000,1,&pResult))
	{
		if(RecDeal(AFN03, F5, pResult, NULL))
		{
			return TRUE;
		}
	}

	return FALSE;
}

BOOL RxAfn03_F7(BYTE* pBuf, DWORD dwLen)
{
TRouterInfo *pRInfo=GetRouterInfo();

	pRInfo->wMaxTimeout = pBuf[0];
	Trace("模块点抄最大超时时间：%d s",pRInfo->wMaxTimeout);
	COMPARECHK0(pRInfo->wMaxTimeout,60);
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : TxAfn03_F7
//	函数功能 : 监控从节点最大超时时间
//	处理过程 : 
//	备    注 : 
//	作    者 : 
//	时    间 : 2009年10月14日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL TxAfn03_F7(void)
{
BYTE* pResult;

	if(TxCmd0(AFN03,F7,NULL,0, 1000,1,&pResult))
	{
		if(RecDeal(AFN03, F7, pResult, (FB_HD)RxAfn03_F7))
		{
			return TRUE;
		}
	}
	return FALSE;
}

BOOL RxAfn03_F8(BYTE* pBuf, DWORD dwLen)
{
TRouterInfo *pRInfo=GetRouterInfo();

	pRInfo->byChanelNo = pBuf[0];
	pRInfo->byCACPower = pBuf[1];
	return TRUE;
}
///////////////////////////////////////////////////////////////
//	函 数 名 : TxAfn03_F8
//	函数功能 : 查询无线通信参数
//	处理过程 : 
//	备    注 : 
//	作    者 : 
//	时    间 : 2009年10月14日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL TxAfn03_F8(void)
{
BYTE* pResult;

	if(TxCmd0(AFN03,F8,NULL,0, 1000,1,&pResult))
	{
		if(RecDeal(AFN03, F8, pResult, (FB_HD)RxAfn03_F8))
		{
			return TRUE;
		}
	}
	return FALSE;
}

BOOL GetDlyValue(BYTE byType, BYTE byLen, BYTE *pBuf, WORD *pwDly)
{
T376_2TxFm1 *pRxFm=(T376_2TxFm1 *)pBuf;
BYTE* pOffset = (BYTE*)(pRxFm+1);
BYTE byRType,byRLen;
WORD wFmLen;

	CHECKPTR(pRxFm,FALSE);
	wFmLen=pRxFm->wLen;
	wFmLen -= 12;		//减去固定长度和信息域
	
	if(pRxFm->byInfoModule & 0x04)	//通讯模块标示
	{
		pOffset += 6*2;	//地址域去掉
		wFmLen -= 6*2;
	}
	pOffset += 3;
	wFmLen -= 3;
	*pwDly = MW(pOffset[1],pOffset[0]);
	byRType = pOffset[2];
	byRLen = pOffset[3];
//.	if(byRType != byType)
//.		return FALSE;
	if(byRLen != byLen)
		return FALSE;
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : TxAfn03_F9
//	函数功能 : 查询通信延时相关广播通信时长
//	处理过程 : 
//	备    注 : 
//	作    者 : Administrator
//	时    间 : 2013年8月20日
//	返 回 值 : BOOL
//	参数说明 : BYTE byType, 通信协议类型：0~2—透明、97、07
//				 BYTE byLen,需计算下行通信延时的报文长度
//				 BYTE *pBuf,需计算下行通信延时的报文
//				 WORD *pwDly返回的时长（秒）
///////////////////////////////////////////////////////////////
BOOL TxAfn03_F9(BYTE byType, BYTE byLen, BYTE *pBuf, WORD *pwDly)
{
BYTE* pResult;
BYTE Buf[130]={0};

	if(byLen > 128)
		return FALSE;
	Buf[0] = byType;
	Buf[1] = byLen;
	memcpy(&Buf[2], pBuf, byLen);
	if(TxCmd0(AFN03,F9,Buf,(BYTE)(byLen+2), 2000,3,&pResult))
	{
		if(RecDeal(AFN03, F9, pResult, NULL))
		{
			if(GetDlyValue(byType,byLen,pResult,pwDly))
				return TRUE;
		}
	}
	return FALSE;
}

BOOL RxAfn03_F10(BYTE* pBuf, DWORD dwLen)
{
TRouterInfo *pRInfo=GetRouterInfo();
BYTE DI[6];

	if(dwLen < 40)
		return FALSE;
	pRInfo->byCommMode = pBuf[0] & 0x0F;
	pRInfo->byRTManMode = (pBuf[0]>>4) & BIT0;
	pRInfo->bySubMode = (pBuf[0]>>5) & BIT0;
	pRInfo->byCBMode = (pBuf[0]>>6);
	pRInfo->byDelaySupport = pBuf[1] & 0x07;
	pRInfo->bySwitchMode = (pBuf[1]>>3) & 0x03;
	pRInfo->byBroadAckMode = (pBuf[1]>>5) & BIT0;
	pRInfo->byBroadChanel = (pBuf[1]>>6);
	pRInfo->byChanelNum = pBuf[2] & 0x1F;
	pRInfo->byPowerDwnInfo = pBuf[2]>>5;
	pRInfo->byBaudNum = pBuf[3] & 0x0F;
	pRInfo->wMaxTimeout = pBuf[6];
	pRInfo->wMaxBroadTimeout = MW(pBuf[8],pBuf[7]);
	pRInfo->wMaxPackSize = MW(pBuf[10],pBuf[9]);
	pRInfo->wMaxFileTransSize = MW(pBuf[12],pBuf[11]);
	pRInfo->byUpdateIdle = pBuf[13];
	memcpy(&DI[0],&pBuf[14],6);
	InvertBuf(6,&DI[0]);
	pRInfo->wMaxIDNum = MW(pBuf[21],pBuf[20]);
	pRInfo->wIDNum =  MW(pBuf[23],pBuf[22]);
	pRInfo->byRTProTm_YMD[0] = Bcd2Bin(pBuf[24]);
	pRInfo->byRTProTm_YMD[1] = Bcd2Bin(pBuf[25]);
	pRInfo->byRTProTm_YMD[2] = Bcd2Bin(pBuf[26]);
	pRInfo->byRTProBATm_YMD[0] = Bcd2Bin(pBuf[27]);
	pRInfo->byRTProBATm_YMD[1] = Bcd2Bin(pBuf[28]);
	pRInfo->byRTProBATm_YMD[2] = Bcd2Bin(pBuf[29]);

	//厂商代码
	ReverseCpy(pRInfo->szFactory,&pBuf[30],2);
	switch(MW(pRInfo->szFactory[0],pRInfo->szFactory[1]))
	{
	case 0x4553:	pRInfo->byChipType = MCHIP_ES;		break; 
	case 0x5443:	pRInfo->byChipType = MCHIP_TC;		break; 
	case 0x4358:	pRInfo->byChipType = MCHIP_XC;		break;  
	case 0x3031:	pRInfo->byChipType = MCHIP_RC;		break;  
	case 0x4D49:	pRInfo->byChipType = MCHIP_MI;		break;  
	case 0x5353:	pRInfo->byChipType = MCHIP_SS;		break;  
	case 0x4C48:    pRInfo->byChipType = MCHIP_LM;		break; 
	case 0x4C52:    pRInfo->byChipType = MCHIP_RL;		break; 
	case 0x4643:	pRInfo->byChipType = MCHIP_FC;		break;
	case 0x5253:	pRInfo->byChipType = MCHIP_SR;		break;
	case 0x5248:	pRInfo->byChipType = MCHIP_HR;		break;
	case 0x584D:	pRInfo->byChipType = MCHIP_MX;		break;
	case 0x5359:	pRInfo->byChipType = MCHIP_SY;		break;
	case 0x5A43:	pRInfo->byChipType = MCHIP_ZC;		break;
	default:		
		pRInfo->byChipType = 0xFF;		
		Trace("新模块-厂商代码[%c%c]",pRInfo->szFactory[0],pRInfo->szFactory[1]);
		break;
	}
	//芯片代码
	memcpy(pRInfo->szChip,&pBuf[32],2);
	//版本时间
	DF_sprintf(pRInfo->szPrgTime,"%04d-%02d-%02d",Bcd2Bin(pBuf[36])+2000,Bcd2Bin(pBuf[35]),Bcd2Bin(pBuf[34]));
	//版本号
	DF_sprintf(pRInfo->szVer,"%02d%02d",Bcd2Bin(pBuf[38]),Bcd2Bin(pBuf[37]));
	return TRUE;
}
///////////////////////////////////////////////////////////////
//	函 数 名 : TxAfn03_F10
//	函数功能 : 查询本地通信模块运行模式信息
//	处理过程 : 
//	备    注 : 
//	作    者 : 
//	时    间 : 2009年10月14日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL TxAfn03_F10(void)
{
TRouterInfo *pRInfo=GetRouterInfo();
BYTE* pResult;

	FreshRTSta(RTST_CHKROUTER, NULLP, NULLP, NULLP);
	if(TxCmd0(AFN03,F10,NULL,0, 1000,1,&pResult))
	{
		if(RecDeal(AFN03, F10, pResult, (FB_HD)RxAfn03_F10))
		{
			FreshRTSta(RTST_CHKROUTER, 0, NULLP, 1);
			return TRUE;
		}
	}
	FreshRTSta(RTST_CHKROUTER, 0, NULLP, 2);
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : TxAfn03_F11
//	函数功能 : 查询AFN索引数据单元
//	处理过程 : 
//	备    注 : 
//	作    者 : Administrator
//	时    间 : 2013年8月20日
//	返 回 值 : BOOL
//	参数说明 : BYTE byAfn,
//				 BYTE *pFnList
///////////////////////////////////////////////////////////////
BOOL TxAfn03_F11(BYTE byAfn, BYTE *pFnList)
{
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : TxAfn04_F1
//	函数功能 : 发送测试
//	处理过程 : 
//	备    注 : 
//	作    者 : 王选友
//	时    间 : 2009年10月14日
//	返 回 值 : BOOL
//	参数说明 : BYTE byTime
///////////////////////////////////////////////////////////////
BOOL TxAfn04_F1(BYTE byTime)
{
BYTE* pResult;
BYTE byBuf[10];
BYTE byLen=0;

	byBuf[byLen++] = byTime;

	if(TxCmd0(AFN04,F1,byBuf,byLen, 2000,1,&pResult))
	{
		if(RecDeal(AFN00, F1, pResult, NULL))
		{
			return TRUE;
		}
	}

	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : TxAfn04_F2
//	函数功能 : 载波从节点点名
//	处理过程 : 
//	备    注 : 
//	作    者 : 王选友
//	时    间 : 2009年10月14日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL TxAfn04_F2(void)
{
BYTE* pResult;

	if(TxCmd0(AFN04,F2,NULL,0, 2000,1,&pResult))
	{
		if(RecDeal(AFN00, F1, pResult, NULL))
		{
			return TRUE;
		}
	}

	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : TxAfn04_F3
//	函数功能 : 本地通信模块报文通信测试
//	处理过程 : 
//	备    注 : 
//	作    者 : Administrator
//	时    间 : 2013年8月20日
//	返 回 值 : BOOL
//	参数说明 : BYTE byBaud,DWORD dwAddr,WORD wAddrEx,
//				 BYTE byPro,BYTE byLen,BYTE *pBuf
///////////////////////////////////////////////////////////////
BOOL TxAfn04_F3(BYTE byBaud, DWORD dwAddr, WORD wAddrEx, BYTE byPro, BYTE byLen, BYTE *pBuf)
{
BYTE* pResult;
BYTE Buf[140]={0};

	if(byLen > 128)
		return FALSE;
	Buf[0] = byBaud;
	Buf[1] = LLBYTE(dwAddr);
	Buf[2] = LHBYTE(dwAddr);
	Buf[3] = HLBYTE(dwAddr);
	Buf[4] = HHBYTE(dwAddr);
	Buf[5] = LOBYTE(wAddrEx);
	Buf[6] = HIBYTE(wAddrEx);
	Buf[7] = byPro;
	Buf[8] = byLen;
	memcpy(&Buf[9], pBuf, byLen);
	if(TxCmd0(AFN04,F3,Buf,(BYTE)(byLen+9), 2000,3,&pResult))
	{
		if(RecDeal(AFN00, F1, pResult, NULL))
			return TRUE;
	}
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : TxAfn05_F1
//	函数功能 : 设置载波主节点地址
//	处理过程 : 
//	备    注 : 
//	作    者 : 王选友
//	时    间 : 2009年10月14日
//	返 回 值 : BOOL
//	参数说明 : BYTE byAddr[6]
///////////////////////////////////////////////////////////////
BOOL TxAfn05_F1(BYTE byAddr[6])
{
TRouterInfo *pRInfo=GetRouterInfo();
BYTE* pResult;
BYTE Buf[6];

	ReverseCpy(Buf,byAddr,6);
	if(TxCmd0(AFN05,F1,Buf,6, 2000,1,&pResult))
	{
		if(RecDeal(AFN00, F1, pResult, NULL))
		{
			return TRUE;
		}
	}

	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : TxAfn05_F2
//	函数功能 : 允许载波从节点上报
//	处理过程 : 
//	备    注 : 
//	作    者 : 王选友
//	时    间 : 2009年10月14日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL TxAfn05_F2(void)
{
BYTE* pResult;

	if(TxCmd0(AFN05,F2,NULL,0, 2000,1,&pResult))
	{
		if(RecDeal(AFN00, F1, pResult, NULL))
		{
			return TRUE;
		}
	}

	return FALSE;
}

BOOL RxAfn05_F3(BYTE* pBuf, BYTE byLen)
{
TRouter *p=GetRouterApp();
DWORD dwRecLen=0;

	dwRecLen += 4;
	p->dwClockTime = MW(pBuf[dwRecLen+1],pBuf[dwRecLen]);
	dwRecLen += 2;

	return TRUE;
}
///////////////////////////////////////////////////////////////
//	函 数 名 : TxAfn05_F3
//	函数功能 : 启动广播
//	处理过程 : 
//	备    注 : 
//	作    者 : 王选友
//	时    间 : 2009年10月14日
//	返 回 值 : BOOL
//	参数说明 : BYTE byLen,
//				 BYTE* pBuf
///////////////////////////////////////////////////////////////
BOOL TxAfn05_F3(BYTE byLen, BYTE* pBuf)
{
BYTE* pResult;
//DWORD dwRecLen;

	FreshRTSta(RTST_BROAD, NULLP, NULLP, NULLP);
	//if(TxCmd1(0x99999999,0x9999,0,NULL,AFN05,F3,pBuf,byLen, 5000,1,&pResult,&dwRecLen))
	if(TxCmd0(AFN05,F3,pBuf,byLen, 5000,1,&pResult))
	{
		if(RecDeal(AFN00, F1, pResult, (FB_HD)RxAfn05_F3))
		{
			FreshRTSta(RTST_BROAD, 0, NULLP, 1);
			return TRUE;
		}
	}
	FreshRTSta(RTST_BROAD, 0, NULLP, 2);
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : TxAfn05_F4
//	函数功能 : 设置从节点监控最大超时时间
//	处理过程 : 
//	备    注 : 
//	作    者 : Administrator
//	时    间 : 2013年8月20日
//	返 回 值 : BOOL
//	参数说明 : BYTE byTimeOut
///////////////////////////////////////////////////////////////
BOOL TxAfn05_F4(BYTE byTimeOut)
{
BYTE* pResult;

	if(TxCmd0(AFN05,F5,&byTimeOut,1, 2000,3,&pResult))
	{
		if(RecDeal(AFN00, F1, pResult, NULL))
			return TRUE;
	}
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : TxAfn05_F5
//	函数功能 : 设置无线信道参数
//	处理过程 : 
//	备    注 : 
//	作    者 : 赵红军
//	时    间 : 2012年7月21日
//	返 回 值 : BOOL
//	参数说明 : BYTE byChanelNo
///////////////////////////////////////////////////////////////
BOOL TxAfn05_F5(BYTE byChanelNo, BYTE byPower)
{
TRouterInfo *p=GetRouterInfo();
BYTE* pResult;
BYTE Buf[2]={0};

	Buf[0] = byChanelNo;
	Buf[1] = byPower;
	if(TxCmd0(AFN05,F5,Buf,2, 2000,3,&pResult))
	{
		if(RecDeal(AFN00, F1, pResult, NULL))
			return TRUE;
	}
	return FALSE;
}


BOOL RxAfn10_F1(BYTE* pBuf, BYTE byLen)
{
TRouterInfo *pRInfo=GetRouterInfo();
DWORD dwRecLen=0;

	pRInfo->wIDNum    = MW(pBuf[dwRecLen+1],pBuf[dwRecLen]);
	dwRecLen += 2;

	pRInfo->wMaxIDNum = MW(pBuf[dwRecLen+1],pBuf[dwRecLen]);
	dwRecLen += 2;

	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : TxAfn10_F1
//	函数功能 : 载波从节点数量
//	处理过程 : 
//	备    注 : 
//	作    者 : 王选友
//	时    间 : 2009年10月15日
//	返 回 值 : BOOL
//	参数说明 : BYTE byLen,
//				 BYTE* pBuf
///////////////////////////////////////////////////////////////
BOOL TxAfn10_F1(void)
{
BYTE* pResult;

	if(TxCmd0(AFN10,F1,NULL,0, 2000,1,&pResult))
	{
		if(RecDeal(AFN10, F1, pResult, (FB_HD)RxAfn10_F1))
		{
			return TRUE;
		}
	}
	return FALSE;
}

BOOL RxAfn10_F2(BYTE* pBuf, DWORD dwLen)
{
BYTE byNum, byNo;
DWORD dwAddr, dwRecLen=0;
WORD wAddEx,wTotalNum;
TMP *pMP;

	wTotalNum = MW(pBuf[dwRecLen+1],pBuf[dwRecLen]);
	dwRecLen += 2;
	byNum = pBuf[dwRecLen++];

	for(byNo=0; byNo<byNum; byNo++)
	{
		wAddEx = MW(pBuf[dwRecLen+5],pBuf[dwRecLen+4]);
		dwAddr = MDW(pBuf[dwRecLen+3],pBuf[dwRecLen+2],pBuf[dwRecLen+1],pBuf[dwRecLen]);
		dwRecLen += 6;

		pMP = pGetMPEx(dwAddr,wAddEx);
		if(pMP == NULL)
			return FALSE;

		pMP->Cfg.Met.tMeterWork.byCSQ       = (pBuf[dwRecLen]>>4);
		pMP->Cfg.Met.tMeterWork.byRelayDeep = (pBuf[dwRecLen]&0xF);
		//侦听次数
		pMP->Cfg.Met.tMeterWork.byPhase     = (pBuf[dwRecLen+1]&0x7);
		dwRecLen += 2;
	}
	
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : TxAfn10_F2
//	函数功能 : 载波从节点信息
//	处理过程 : 
//	备    注 : 
//	作    者 : 王选友
//	时    间 : 2009年10月15日
//	返 回 值 : BOOL
//	参数说明 : BYTE byLen,
//				 BYTE* pBuf
///////////////////////////////////////////////////////////////
BOOL TxAfn10_F2(WORD wStart, BYTE byNum)
{
BYTE* pResult;
BYTE  pBuf[10], byLen=0;

	pBuf[byLen++] = LOBYTE(wStart);
	pBuf[byLen++] = HIBYTE(wStart);
	pBuf[byLen++] = byNum;

	if(TxCmd0(AFN10,F2,pBuf,byLen, 2000,1,&pResult))
	{
		if(RecDeal(AFN10, F2, pResult, (FB_HD)RxAfn10_F2))
		{
			return TRUE;
		}
	}

	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : ExTxAfn10_F2
//	函数功能 : 载波从节点信息
//	处理过程 : 
//	备    注 : 
//	作    者 : 赵红军
//	时    间 : 2012年8月13日
//	返 回 值 : BOOL
//	参数说明 : WORD wStart, BYTE byNum, --查询的起始序号和个数(最多10个)
//				BYTE* pAddr, BYTE* pbyNum --返回的地址列表和个数
///////////////////////////////////////////////////////////////
BOOL ExTxAfn10_F2(WORD wStart, BYTE byNum, BYTE* pAddr, BYTE* pbyNum)
{
WORD wTotalNum;
BYTE* pResult;
BYTE  pBuf[10];
BYTE byMPNum,byNo,byLen=0;
/* 68 62 00 8A 00 00 00 00 00 00 10 02 00 00 00 0A 
01 00 86 00 00 00 FF FF 
02 00 86 00 00 00 FF FF 
03 00 86 00 00 00 FF FF 
04 00 86 00 00 00 FF FF 
05 00 86 00 00 00 FF FF 
06 00 86 00 00 00 FF FF 
07 00 86 00 00 00 FF FF 
08 00 86 00 00 00 FF FF 
09 00 86 00 00 00 FF FF 
10 00 86 00 00 00 FF FF 0B 16*/
	pBuf[0] = LOBYTE(wStart);
	pBuf[1] = HIBYTE(wStart);
	pBuf[2] = (byNum>10) ? 10:byNum;

	FreshRTSta(RTST_CHKIDINFO, NULLP, NULLP, NULLP);
	if(TxCmd0(AFN10,F2,pBuf,3, 2000,3,&pResult))
	{
		if(RecDeal(AFN10, F2, pResult, NULL))
		{
			byLen += 13; //指向数据域
			wTotalNum = MW(pResult[byLen+1],pResult[byLen]);
			byLen += 2;
			byMPNum = pResult[byLen++];
			for(byNo=0; byNo<byMPNum && byNo<10 && byNo<byNum; byNo++)
			{
				memcpy(pAddr,&pResult[byLen],6);
				pAddr += 6;
				byLen += 6;
				byLen += 2;
			}
			*pbyNum = byNo;
			FreshRTSta(RTST_CHKIDINFO, 0, NULLP, 1);
			return TRUE;
		}
	}
	FreshRTSta(RTST_CHKIDINFO, 0, NULLP, 2);
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : RecLastRly
//	函数功能 : 记录节点的上1级中继
//	处理过程 : 
//	备    注 : 
//	作    者 : Administrator
//	时    间 : 2011年12月21日
//	返 回 值 : void
//	参数说明 : BYTE *pBuf
///////////////////////////////////////////////////////////////
void RecLastRly(DWORD dwAddr,WORD wAddrEx,BYTE *pBuf)
{
T376_2TxFm1 *pRxFm=(T376_2TxFm1 *)pBuf;
BYTE* pOffset = (BYTE*)(pRxFm+1);
BYTE byLen,byNum,byNo;
TMP *pMP;
	
	pMP = pGetMPEx(dwAddr,wAddrEx);
	CHECKPTR0(pMP);
	if(pRxFm->byInfoModule & 0x04)	//通讯模块标示
	{
		byLen = 6*2;
		pOffset += byLen;	//地址域去掉
	}
	pOffset += 3;
	byNum = pOffset[0];
	pOffset ++;
	for(byNo=0; (byNo<byNum && byNo<3); byNo++)
	{
		memcpy(&pMP->Cfg.Met.tMeterWork.byRelayAddr[byNo][0],pOffset,8);
		pOffset += 8;
	}
}

BOOL RxAfn10_F3(BYTE* pBuf, DWORD dwLen)//需要整改
{
BYTE byNum, byNo;
DWORD dwAddr, dwRecLen=0;
WORD wAddEx;
TMP *pMP;

	byNum = pBuf[dwRecLen++];

	for(byNo=0; byNo<byNum; byNo++)
	{
		dwAddr = MDW(pBuf[dwRecLen+3],pBuf[dwRecLen+2],pBuf[dwRecLen+1],pBuf[dwRecLen]);
		wAddEx = MW(pBuf[dwRecLen+5],pBuf[dwRecLen+4]);
		dwRecLen += 6;

		pMP = pGetMPEx(dwAddr,wAddEx);
		if(pMP == NULL)
			continue;

		pMP->Cfg.Met.tMeterWork.byCSQ       = (pBuf[dwRecLen]>>4);
		pMP->Cfg.Met.tMeterWork.byRelayDeep = (pBuf[dwRecLen]&0xF);
		//侦听次数
		pMP->Cfg.Met.tMeterWork.byPhase    = (pBuf[dwRecLen+1]&0x7);
		dwRecLen += 2;
	}
	
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : TxAfn10_F3
//	函数功能 : 指定载波从节点的上一级中继路由信息
//	处理过程 : 
//	备    注 : 
//	作    者 : 王选友
//	时    间 : 2009年10月15日
//	返 回 值 : BOOL
//	参数说明 : BYTE byLen,
//				 BYTE* pBuf
///////////////////////////////////////////////////////////////
BOOL TxAfn10_F3(DWORD dwAddr,WORD wAddrEx)
{
BYTE* pResult;
BYTE byAddr[6];
/*
BYTE tmp[]={0x68,0x20,0x00,0x81,0x00,0x00,0x40,0x00,0x00,0x00,0x10,0x04,0x00,0x02,
			0x01,0x01,0x01,0x00,0x00,0x00,0x00,0x00,
			0x02,0x02,0x02,0x00,0x00,0x00,0x00,0x00,
			0xE0,0x16};
*/

	MDDWW2Byte(dwAddr,wAddrEx,byAddr);
	if(TxCmd0(AFN10,F3,byAddr,6, 2000,1,&pResult))
	{
		if(RecDeal(AFN10, F3, pResult, (FB_HD)RxAfn10_F3))
		{
			RecLastRly(dwAddr,wAddrEx,pResult); //Add for ChongQing
			return TRUE;
		}
	}

	return FALSE;
}

BOOL RxAfn10_F4(BYTE* pBuf, DWORD dwLen)
{
TRouter *p=(TRouter *)GethApp();
TRouterInfo *pRInfo=GetRouterInfo();
DWORD dwRecLen=0;

	pRInfo->byRunStatuse = pBuf[dwRecLen++];
#if(MUSER != MAR_STANDARD)
	if(pRInfo->byChipType != MCHIP_TC)
#endif
	{
		if(pRInfo->byWork == 2)
		{
			if(((pRInfo->byRunStatuse & BIT1) == 0)&&(pRInfo->byRunStatuse & BIT0))
			{//停止工作、路由学习完成
				pRInfo->byWork = 0;
				//ResumeRouter();
			}
		}
	}
	pRInfo->wIDNum       = MW(pBuf[dwRecLen+1],pBuf[dwRecLen]);
	dwRecLen += 2;

	pRInfo->wOKIDNum    = MW(pBuf[dwRecLen+1],pBuf[dwRecLen]);
	pRInfo->wNetnum = pRInfo->wOKIDNum; //zhj 2014.9.15
	if(pRInfo->wIDNum >= pRInfo->wOKIDNum)
		pRInfo->wDeNetnum = pRInfo->wIDNum - pRInfo->wNetnum;
	dwRecLen += 2;
	
	pRInfo->wRelayIDNUm  = MW(pBuf[dwRecLen+1],pBuf[dwRecLen]);
	dwRecLen += 2;

	pRInfo->byRunSwitch    = pBuf[dwRecLen++];

	pRInfo->wBoaud        = MW(pBuf[dwRecLen+1],pBuf[dwRecLen]);
	dwRecLen += 2;

	pRInfo->byRelay[0]    = pBuf[dwRecLen++];
	pRInfo->byRelay[1]    = pBuf[dwRecLen++];
	pRInfo->byRelay[2]    = pBuf[dwRecLen++];

	pRInfo->byRunStep[0]  = pBuf[dwRecLen++];
	pRInfo->byRunStep[1]  = pBuf[dwRecLen++];
	pRInfo->byRunStep[2]  = pBuf[dwRecLen++];
#if(MUSER != MAR_STANDARD)
	if(pRInfo->byChipType == MCHIP_TC)
	{
		if(pRInfo->byWork == 2)
		{
			if((pRInfo->byRunStep[0]==8)&&(pRInfo->byRunStep[1]==8)&&(pRInfo->byRunStep[2]==8))
			{
				pRInfo->byWork = 0;
			}
		}
	}
#endif
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : TxAfn10_F4
//	函数功能 : 路由运行状态
//	处理过程 : 
//	备    注 : 
//	作    者 : 王选友
//	时    间 : 2009年10月15日
//	返 回 值 : BOOL
//	参数说明 : BYTE byLen,
//				 BYTE* pBuf
///////////////////////////////////////////////////////////////
BOOL TxAfn10_F4(void)
{
BYTE* pResult;

	if(TxCmd0(AFN10,F4,NULL,0, 5000,1,&pResult))
	{
		if(RecDeal(AFN10, F4, pResult, (FB_HD)RxAfn10_F4))
		{
			return TRUE;
		}
	}
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : TxAfn10_F5
//	函数功能 : 未抄读成功的载波从节点信息
//	处理过程 : 
//	备    注 : 
//	作    者 : 王选友
//	时    间 : 2009年10月15日
//	返 回 值 : BOOL
//	参数说明 : BYTE byLen,BYTE* pBuf --查询的起始序号和个数(最多10个)
//				 BYTE* pAddr, BYTE* pbyNum --返回的地址列表和个数
///////////////////////////////////////////////////////////////
BOOL TxAfn10_F5(WORD wStart, BYTE byNum, BYTE* pAddr, BYTE* pbyNum)
{
BYTE* pResult;
BYTE  pBuf[10], byLen=0;
BYTE byMPNum,byNo;
DWORD dwLen;
WORD wTotalNum;

	pBuf[0] = LOBYTE(wStart);
	pBuf[1] = HIBYTE(wStart);
	pBuf[2] = (byNum>10) ? 10:byNum;

	if(ExTxCmd0(AFN10,F5,pBuf,3, 2000,1,&pResult,&dwLen))
	{
		if(RecDeal(AFN10, F5, pResult, NULL))
		{
			byLen += 13; //指向数据域
			wTotalNum = MW(pResult[byLen+1],pResult[byLen]);
			byLen += 2;
			byLen ++;
			byMPNum = (BYTE)((dwLen-13-2-3)/8);
			for(byNo=0; byNo<byMPNum && byNo<10 && byNo<byNum; byNo++)
			{
				ReverseCpy(pAddr,&pResult[byLen],6);
				pAddr += 6;
				byLen += 8;
			}
			*pbyNum = byNo;
			return TRUE;
		}
	}

	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : TxAfn10_F6
//	函数功能 : 主动注册的载波从节点信息
//	处理过程 : 
//	备    注 : 
//	作    者 : 王选友
//	时    间 : 2009年10月15日
//	返 回 值 : BOOL
//	参数说明 : BYTE byLen,
//				 BYTE* pBuf
///////////////////////////////////////////////////////////////
BOOL TxAfn10_F6(WORD wStart, BYTE byNum)
{
BYTE* pResult;
BYTE  pBuf[10], byLen=0;

	pBuf[byLen++] = LOBYTE(wStart);
	pBuf[byLen++] = HIBYTE(wStart);
	pBuf[byLen++] = byNum;

	if(TxCmd0(AFN10,F6,pBuf,byLen, 2000,1,&pResult))
	{
		if(RecDeal(AFN10, F6, pResult, (FB_HD)RxAfn10_F3))
		{
			return TRUE;
		}
	}

	return FALSE;
}

BOOL RxAfn11_F1(BYTE* pBuf, DWORD dwLen)
{
	return (pBuf[0]==MERR_METREPEAT); //表号已存在
}

///////////////////////////////////////////////////////////////
//	函 数 名 : TxAfn11_F1
//	函数功能 : 添加载波从节点
//	处理过程 : 
//	备    注 : 
//	作    者 : 王选友
//	时    间 : 2009年10月15日
//	返 回 值 : BOOL
//	参数说明 : BYTE byLen,
//				 BYTE* pBuf
///////////////////////////////////////////////////////////////
BOOL TxAfn11_F1(DWORD dwAddr, WORD wAddEx, WORD wNo, BYTE byRule)
{
BYTE* pResult;
BYTE pBuf[10],byLen=0;

	pBuf[byLen++] = 1;
	pBuf[byLen++] = LLBYTE(dwAddr);
	pBuf[byLen++] = LHBYTE(dwAddr);
	pBuf[byLen++] = HLBYTE(dwAddr);
	pBuf[byLen++] = HHBYTE(dwAddr);
	pBuf[byLen++] = LOBYTE(wAddEx);
	pBuf[byLen++] = HIBYTE(wAddEx);
//	pBuf[byLen++] = LOBYTE(wNo);
//	pBuf[byLen++] = HIBYTE(wNo);
	pBuf[byLen++] = byRule;
	if(TxCmd0(AFN11,F1,pBuf,byLen, 2000,3,&pResult))
	{
		if(RecDeal(AFN00, F1, pResult, NULL)) //确认
		{
			return TRUE;
		}
		if(RecDeal(AFN00, F2, pResult, (FB_HD)RxAfn11_F1)) //表号已存在
		{
			//Trace("表号[%04x%08x]已存在！",wAddEx,dwAddr);
			return TRUE;
		}
	}

	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : ExTxAfn11_F1
//	函数功能 : 一次添加多个节点
//	处理过程 : 
//	备    注 : 一次不多于10个
//	作    者 : 赵红军
//	时    间 : 2010年10月9日
//	返 回 值 : BOOL
//	参数说明 : HPARA *pPara
///////////////////////////////////////////////////////////////
BOOL ExTxAfn11_F1(HPARA *pPara)
{
TID_Array *pRTID=(TID_Array *)pPara;
BYTE* pResult;

	if(TxCmd0(AFN11,F1,(BYTE*)pRTID,(BYTE)(1+pRTID->byNum*sizeof(TRT_ID)), 5000,3,&pResult))
	{
		if(RecDeal(AFN00, F1, pResult, NULL)) //确认
		{
			return TRUE;
		}
		if(RecDeal(AFN00, F2, pResult, (FB_HD)RxAfn11_F1)) //表号已存在
		{
			return TRUE;
		}
	}

	return FALSE;
}

BOOL RxAfn11_F2(BYTE* pBuf, DWORD dwLen)
{
	return (pBuf[0]==MERR_NOTEXIST); //表号不存在
}

///////////////////////////////////////////////////////////////
//	函 数 名 : TxAfn11_F2
//	函数功能 : 删除单个从节点
//	处理过程 : 
//	备    注 : 
//	作    者 : 王选友
//	时    间 : 2009年10月15日
//	返 回 值 : BOOL
//	参数说明 : DWORD dwAddr,WORD wAddrEx
///////////////////////////////////////////////////////////////
BOOL TxAfn11_F2(DWORD dwAddr,WORD wAddrEx)
{
BYTE* pResult;
BYTE pBuf[10],byLen=0;

	pBuf[byLen++] = 1;
	pBuf[byLen++] = LLBYTE(dwAddr);
	pBuf[byLen++] = LHBYTE(dwAddr);
	pBuf[byLen++] = HLBYTE(dwAddr);
	pBuf[byLen++] = HHBYTE(dwAddr);
	pBuf[byLen++] = LOBYTE(wAddrEx);
	pBuf[byLen++] = HIBYTE(wAddrEx);

	if(TxCmd0(AFN11,F2,pBuf,byLen, 2000,1,&pResult))
	{
		if(RecDeal(AFN00, F1, pResult, NULL))
		{
			return TRUE;
		}
		if(RecDeal(AFN00, F2, pResult, (FB_HD)RxAfn11_F2)) //表号不存在
		{
			return TRUE;
		}
	}

	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : ExTxAfn11_F2
//	函数功能 : 删除从节点
//	处理过程 : 
//	备    注 : 一次删除最多10个
//	作    者 : Administrator
//	时    间 : 2013年1月7日
//	返 回 值 : BOOL
//	参数说明 : TAddr *pAddr, -从节点地址列表
//				WORD wNum   -从节点数量
///////////////////////////////////////////////////////////////
BOOL ExTxAfn11_F2(TAddr *pAddr,WORD wNum)
{
BYTE* pResult;
BYTE byI,byJ,pBuf[60+1],byLen,byNum;

	if(wNum == 0)
		return TRUE;
	//每帧删除10个
	for(byI=0; byI<(BYTE)(wNum/10); byI++)
	{
		byLen = 0;
		pBuf[byLen++] = 10;
		for(byJ=0; byJ<10; byJ++)
		{
			pBuf[byLen++] = LLBYTE(pAddr[byI*10+byJ].dwAddr);
			pBuf[byLen++] = LHBYTE(pAddr[byI*10+byJ].dwAddr);
			pBuf[byLen++] = HLBYTE(pAddr[byI*10+byJ].dwAddr);
			pBuf[byLen++] = HHBYTE(pAddr[byI*10+byJ].dwAddr);
			pBuf[byLen++] = LOBYTE(pAddr[byI*10+byJ].wAddrEx);
			pBuf[byLen++] = HIBYTE(pAddr[byI*10+byJ].wAddrEx);
		}
		if(TxCmd0(AFN11,F2,pBuf,byLen, 2000,1,&pResult))
		{
			if(RecDeal(AFN00, F1, pResult, NULL))
				continue;
			if(RecDeal(AFN00, F2, pResult, (FB_HD)RxAfn11_F2)) //表号不存在
				continue;
		}
		else
		{
			Trace("删除节点出错！");
			return FALSE;
		}
	}
	//不足10个
	byNum = (BYTE)(wNum%10);
	if(byNum)
	{
		byLen = 0;
		pBuf[byLen++] = byNum;
		for(byJ=0; byJ<byNum; byJ++)
		{
			pBuf[byLen++] = LLBYTE(pAddr[byJ].dwAddr);
			pBuf[byLen++] = LHBYTE(pAddr[byJ].dwAddr);
			pBuf[byLen++] = HLBYTE(pAddr[byJ].dwAddr);
			pBuf[byLen++] = HHBYTE(pAddr[byJ].dwAddr);
			pBuf[byLen++] = LOBYTE(pAddr[byJ].wAddrEx);
			pBuf[byLen++] = HIBYTE(pAddr[byJ].wAddrEx);
		}
		if(TxCmd0(AFN11,F2,pBuf,byLen, 2000,1,&pResult))
		{
			if(RecDeal(AFN00, F1, pResult, NULL))
			{
				return TRUE;
			}
			if(RecDeal(AFN00, F2, pResult, (FB_HD)RxAfn11_F2)) //表号不存在
			{
				return TRUE;
			}
		}
		else
		{
			Trace("删除节点出错！");
			return FALSE;
		}
	}

	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : TxAfn11_F3
//	函数功能 : 设置载波从节点固定中继路径
//	处理过程 : 
//	备    注 : 
//	作    者 : 王选友
//	时    间 : 2009年10月15日
//	返 回 值 : BOOL
//	参数说明 : BYTE byLen,
//				 BYTE* pBuf
///////////////////////////////////////////////////////////////
BOOL TxAfn11_F3(BYTE byLen, BYTE* pBuf)
{
BYTE* pResult;

	if(TxCmd0(AFN11,F3,pBuf,byLen, 2000,1,&pResult))
	{
		if(RecDeal(AFN00, F1, pResult, NULL))
		{
			return TRUE;
		}
	}

	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : TxAfn11_F4
//	函数功能 : 设置路由工作模式
//	处理过程 : 
//	备    注 : 
//	作    者 : 王选友
//	时    间 : 2009年10月15日
//	返 回 值 : BOOL
//	参数说明 : BYTE byRigster,
//				 BYTE byStudy
///////////////////////////////////////////////////////////////
BOOL TxAfn11_F4(BYTE byRigster, BYTE byStudy)
{
BYTE* pResult;
BYTE  pBuf[10], byLen=0;

	pBuf[byLen++] = ((byRigster?0x20:0) | (byStudy?0x01:0));
	pBuf[byLen++] = 0x32;
	pBuf[byLen++] = 0;

	if(TxCmd0(AFN11,F4,pBuf,byLen, 2000,1,&pResult))
	{
		if(RecDeal(AFN00, F1, pResult, NULL))
		{
			return TRUE;
		}
	}

	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : TxAfn11_F5
//	函数功能 : 激活载波从节点主动注册
//	处理过程 : 
//	备    注 : 
//	作    者 : 王选友
//	时    间 : 2009年10月15日
//	返 回 值 : BOOL
//	参数说明 : TTime* pTime,
//				 WORD wMin
///////////////////////////////////////////////////////////////
BOOL TxAfn11_F5(TTime* pTime, WORD wMin)
{
BYTE* pResult;
BYTE  pBuf[10], byLen=0;

	pBuf[byLen++] = Bin2Bcd(pTime->Sec);
	pBuf[byLen++] = Bin2Bcd(pTime->Min);
	pBuf[byLen++] = Bin2Bcd(pTime->Hour);
	pBuf[byLen++] = Bin2Bcd(pTime->Day);
	pBuf[byLen++] = Bin2Bcd(pTime->Mon);
	pBuf[byLen++] = Bin2Bcd((BYTE)(pTime->wYear%100));

	pBuf[byLen++] = LOBYTE(wMin);
	pBuf[byLen++] = HIBYTE(wMin);
	pBuf[byLen++] = 2;
	pBuf[byLen++] = 10;

	FreshRTSta(RTST_SEARCH, NULLP, NULLP, NULLP);
	if(TxCmd0(AFN11,F5,pBuf,byLen, 2000,1,&pResult))
	{
		if(RecDeal(AFN00, F1, pResult, NULL))
		{
			FreshRTSta(RTST_SEARCH, 0, NULLP, 1);
			return TRUE;
		}
	}
	FreshRTSta(RTST_SEARCH, 0, NULLP, 2);
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : TxAfn11_F6
//	函数功能 : 终止从节点主动注册
//	处理过程 : 
//	备    注 : 
//	作    者 : Administrator
//	时    间 : 2013年8月20日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL TxAfn11_F6(void)
{
BYTE* pResult;

	if(TxCmd0(AFN11,F6,NULL,0, 2000,1,&pResult))
	{
		if(RecDeal(AFN00, F1, pResult, NULL))
		{
			return TRUE;
		}
	}

	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : TxAfn11_F8
//	函数功能 : 节点请求队列预告
//	处理过程 : 
//	备    注 : 鼎信扩展
//	作    者 : 赵红军
//	时    间 : 2014年11月29日
//	返 回 值 : BOOL
//	参数说明 : WORD awMPNo[MAX_MP_ARRAY]
///////////////////////////////////////////////////////////////
BOOL TxAfn11_F8(WORD awMPNo[MAX_MP_ARRAY])
{
BYTE* pResult;
BYTE  pBuf[50],i,byLen=0,byCnt=0;
TMP *pMP;

	pBuf[byLen++] = 0; //数量
	for(i=0; i<MAX_MP_ARRAY; i++)
	{
		if(awMPNo[i] == 0)
			break;
		pMP = pGetMP(awMPNo[i]);
		if(NULLP==pMP)
			break;
		MDDWW2Byte(pMP->Cfg.Met.dwAddr,pMP->Cfg.Met.wAddrEx,&pBuf[byLen]);
		byLen += 6;
		byCnt ++;
	}
	if(byCnt)
	{
		pBuf[0] = byCnt; //数量
		if(TxCmd0(AFN11,F8,pBuf,byLen, 2000,2,&pResult))
		{
			if(RecDeal(AFN00, F1, pResult, NULL))
				return TRUE;
		}
	}
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : TxAfn11_F102
//	函数功能 : 启动组网
//	处理过程 : 
//	备    注 : 
//	作    者 : zhj
//	时    间 : 2014年9月14日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL TxAfn11_F102(void)
{
BYTE* pResult;

	if(TxCmd0(AFN11,F102,NULL,0, 2000,1,&pResult))
	{
		if(RecDeal(AFN00, F1, pResult, NULL))
		{
			return TRUE;
		}
	}
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : TxAfn12_F1
//	函数功能 : 重启
//	处理过程 : 
//	备    注 : 
//	作    者 : 王选友
//	时    间 : 2009年10月15日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL TxAfn12_F1(void)
{
BYTE* pResult;

	if(TxCmd0(AFN12,F1,NULL,0, 2000,1,&pResult))
	{
		if(RecDeal(AFN00, F1, pResult, NULL))
		{
			return TRUE;
		}
	}

	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : TxAfn12_F2
//	函数功能 : 暂停
//	处理过程 : 
//	备    注 : 
//	作    者 : 王选友
//	时    间 : 2009年10月15日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL TxAfn12_F2(void)
{
BYTE* pResult;

	if(TxCmd0(AFN12,F2,NULL,0, 2000,2,&pResult))
	{
		if(RecDeal(AFN00, F1, pResult, NULL))
		{
			return TRUE;
		}
	}

	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : TxAfn12_F3
//	函数功能 : 恢复
//	处理过程 : 
//	备    注 : 
//	作    者 : 王选友
//	时    间 : 2009年10月15日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL TxAfn12_F3(void)
{
BYTE* pResult;

	if(TxCmd0(AFN12,F3,NULL,0, 2000,1,&pResult))
	{
		if(RecDeal(AFN00, F1, pResult, NULL))
		{
			return TRUE;
		}
	}

	return FALSE;
}

BOOL RxAfn14_F3(BYTE* pBuf, DWORD dwLen)
{//68 37 00 C1 00 00 00 00 00 0D 
//	14 04 00 
//	24 02 00 00 00 00 
//	02 00 
//	1F 
//	68 24 02 00 00 00 00 68 14 13 3F 34 33 37 CC 33 33 33 33 33 33 33 33 33 33 34 49 3C 46 C3 16 
//	C9 16
TRouter *p=GetRouterApp();

	if(dwLen<21)
		return FALSE;
	pBuf += 6; //跳过从节点地址
	p->wCommDly = MW(pBuf[1],pBuf[0]);

	return TRUE;
}

BOOL RxAfn13_F1(BYTE* pBuf, DWORD dwLen)
{//68 28 81 04 02 02 EF 00 00 56 56 31 50 27 09 AA AA 00 00 00 00 13 01 00 02 0C 68 56 56 31 50 27 09 68 D4 00 01 16 63 16
 //68 40 81 04 02 02 EF 00 00 56 56 31 50 27 09 AA AA 00 00 00 00 13 01 00 02 24 68 56 56 31 50 27 09 68 91 18 33 32 34 33 49 58 3A 33 59 A3 34 33 53 44 35 33 47 48 35 33 89 5B 34 33 54 16 21 16
 //68 2A 00 81 04 00 40 00 00 00 02 35 05 00 00 00 77 77 77 77 77 77 13 01 00 02 0D 68 02 35 05 00 00 00 68 C0 01 34 01 16 06 16
WORD wDelay;

	wDelay = MW(pBuf[1],pBuf[0]);
	if(pBuf[3]==0)	//抄回长度为0
		return FALSE;

	return TRUE;
}

BOOL Ajust(BYTE *pData,BYTE byLen)
{
T645Fm *pHead=(T645Fm *)&pData[4];
TRouter *p=GetRouterApp();
BYTE *pDI=(BYTE *)(pHead+1);
TTime OTime,NTime;
BYTE byWeek;

	if(byLen < (4+13))
		return FALSE;
	if((pHead->byS68 != 0x68) || (pHead->byE68 != 0x68))
		return FALSE;
	if(pHead->byDLen != byLen-16)
		return FALSE;
	if(pData[byLen-2] != CheckSum(&pData[4],byLen-6))
		return FALSE;
	//Ajust
	if((DWSub33(MDW(pDI[3],pDI[2],pDI[1],pDI[0])) == 0x0400010c) && (pHead->byCtrl==0x14))
	{
		pDI += 12;
		OTime.wYear = Bcd2Bin((BYTE)(pDI[6]-0x33))+2000;
		OTime.Mon = Bcd2Bin((BYTE)((pDI[5]-0x33)&0x1F));
		OTime.Day = Bcd2Bin((BYTE)(pDI[4]-0x33));
		OTime.Hour = Bcd2Bin((BYTE)(pDI[2]-0x33));
		OTime.Min = Bcd2Bin((BYTE)(pDI[1]-0x33));
		OTime.Sec = Bcd2Bin((BYTE)(pDI[0]-0x33));
		OTime.wMSec = 0;
		if(TimeIsValid(&OTime))
		{
			Sec2Time(Time2Sec(&OTime)+p->wCommDly,&NTime);
			pDI[6] = (BYTE)WBin2Bcd((WORD)(NTime.wYear-2000))+0x33;
			pDI[5] = Bin2Bcd(NTime.Mon)+0x33;
			pDI[4] = Bin2Bcd(NTime.Day)+0x33;
			byWeek = GetWeek(&NTime);
			if(byWeek == 7)
				byWeek = 0;
			pDI[3] = Bin2Bcd(byWeek)+0x33;
			pDI[2] = Bin2Bcd(NTime.Hour)+0x33;
			pDI[1] = Bin2Bcd(NTime.Min)+0x33;
			pDI[0] = Bin2Bcd(NTime.Sec)+0x33;
		}
		pDI[7] = CheckSum(&pHead->byS68,pHead->byDLen+10);
	}
	else if((pHead->byCtrl==0x08)&&(pHead->byDLen==6)) //zhj 2014.12.29 修正单址广播校时命令
	{
		/*
		OTime.wYear = Bcd2Bin((BYTE)(pDI[5]-0x33))+2000;
		OTime.Mon = Bcd2Bin((BYTE)((pDI[4]-0x33)&0x1F));
		OTime.Day = Bcd2Bin((BYTE)(pDI[3]-0x33));
		OTime.Hour = Bcd2Bin((BYTE)(pDI[2]-0x33));
		OTime.Min = Bcd2Bin((BYTE)(pDI[1]-0x33));
		OTime.Sec = Bcd2Bin((BYTE)(pDI[0]-0x33));
		OTime.wMSec = 0;
		*/
		GetTime(&OTime);
		if(TimeIsValid(&OTime))
		{
			Sec2Time(Time2Sec(&OTime)+p->wCommDly,&NTime);
			pDI[5] = (BYTE)WBin2Bcd((WORD)(NTime.wYear-2000))+0x33;
			pDI[4] = Bin2Bcd(NTime.Mon)+0x33;
			pDI[3] = Bin2Bcd(NTime.Day)+0x33;
			pDI[2] = Bin2Bcd(NTime.Hour)+0x33;
			pDI[1] = Bin2Bcd(NTime.Min)+0x33;
			pDI[0] = Bin2Bcd(NTime.Sec)+0x33;
		}
		pDI[6] = CheckSum(&pHead->byS68,pHead->byDLen+10);
	}
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : TxAfn13_F1
//	函数功能 : 监控载波从节点
//	处理过程 : 
//	备    注 : 直抄
//	作    者 : 赵红军
//	时    间 : 2009年11月14日
//	返 回 值 : BYTE - MAT_OK/MAT_ERR/MAT_NOASW
//	参数说明 : DWORD dwDAddr,WORD wDAddEx,
//			BYTE* pData,BYTE byLen,
//			BYTE** szPtr, DWORD *pdwRecLen		//返回的645报文
///////////////////////////////////////////////////////////////
BYTE TxAfn13_F1(DWORD dwDAddr,WORD wDAddEx, BYTE* pData, BYTE byLen, BYTE** szPtr, DWORD *pdwRecLen)
{
TRouter *p=GetRouterApp();
TRouterInfo *pRInfo=GetRouterInfo();
T376_2TxFm1 *pRxFm;
BYTE* pAddr;
BYTE* pResult;
DWORD dwRecLen;
BYTE byRc,byAddrLen;
WORD wTimeOut=400;

	byRc = TxCmd1(dwDAddr,wDAddEx,0, NULL,AFN13,F1,pData,byLen,pRInfo->wMaxTimeout*1000,1,&pResult,&dwRecLen);
	if(byRc==MAT_OK)
	{
		if((dwDAddr == 0xAAAAAAAA) && (wDAddEx == 0xAAAA))
		{
			if(!RecDeal(AFN00, F1, pResult, NULL))
				return MAT_ERR;
		}
		else
		{	
			if(RecDeal(AFN14, F3, pResult, (FB_HD)RxAfn14_F3))
			{
				if(Ajust(pData,byLen)) //按延时修正报文
				{
					byRc = TxCmd1(dwDAddr,wDAddEx,0, NULL,AFN14,F3,pData+3,(BYTE)(byLen-3),pRInfo->wMaxTimeout*1000,1,&pResult,&dwRecLen);
				}
			}
			if(RecDeal(AFN14, F3, pResult, (FB_HD)RxAfn14_F3))
			{
				if(Ajust(pData,byLen)) //按延时修正报文
				{
					byRc = TxCmd1(dwDAddr,wDAddEx,0, NULL,AFN14,F3,pData+3,(BYTE)(byLen-3),pRInfo->wMaxTimeout*1000,1,&pResult,&dwRecLen);
				}
			}
			if(RecDeal(AFN14, F3, pResult, (FB_HD)RxAfn14_F3))
			{
				if(Ajust(pData,byLen)) //按延时修正报文
				{
					byRc = TxCmd1(dwDAddr,wDAddEx,0, NULL,AFN14,F3,pData+3,(BYTE)(byLen-3),pRInfo->wMaxTimeout*1000,1,&pResult,&dwRecLen);
				}
			}
			if(RecDeal(AFN14, F3, pResult, (FB_HD)RxAfn14_F3))
			{
				if(Ajust(pData,byLen)) //按延时修正报文
				{
					byRc = TxCmd1(dwDAddr,wDAddEx,0, NULL,AFN14,F3,pData+3,(BYTE)(byLen-3),pRInfo->wMaxTimeout*1000,1,&pResult,&dwRecLen);
				}
			}
			if(!RecDeal(AFN13, F1, pResult, (FB_HD)RxAfn13_F1))
				return MAT_ERR;
			//68 40 81 04 02 02 EF 00 00 56 56 31 50 27 09 AA AA 00 00 00 00 13 01 00 02 24 68 56 56 31 50 27 09 68 91 18 33 32 34 33 49 58 3A 33 59 A3 34 33 53 44 35 33 47 48 35 33 89 5B 34 33 54 16 21 16
			pRxFm = ((T376_2TxFm1 *)pResult);
			pAddr = (BYTE*)(pRxFm+1);
			if(pRxFm->byInfoModule & 0x04)	//通讯模块标示
			{
				byAddrLen = 6*2;
				pAddr += byAddrLen;	//地址域去掉
			}
			pAddr += 3;	//跳过AFN-Fn
			pAddr += 2;	//跳过本地通信上行时长
			pAddr ++;	//跳过规约类型
			*pdwRecLen = pAddr[0];
			*szPtr = &pAddr[1];
		}
	}
	return byRc;
}

//抄表命令发出时预置本次抄读失败
void PreSetFailInfo(DWORD dwDAddr,WORD wDAddEx)
{
TMP *pMP=pGetMPEx(dwDAddr,wDAddEx);
DWORD dwNow=indw(MREG_Y2KSECS);

	CHECKPTR0(pMP);
	if(pMP->Cfg.Met.tMeterWork.bySuccFlag == 0xFF)
	{//上1次抄读失败
		pMP->Cfg.Met.tMeterWork.dwFailTime = dwNow;		//最近一次抄表失败时间
		if(pMP->Cfg.Met.tMeterWork.byFailNum < 255)
			pMP->Cfg.Met.tMeterWork.byFailNum ++;		//最近连续抄表失败次数
	}
	else
	{
		pMP->Cfg.Met.tMeterWork.bySuccFlag = 0xFF;
	}
}

////////////////////////////////////////////////////////////////////
//	函 数 名 : TxAfn14_F1
//	函数功能 : 回复抄读内容
//	处理过程 : 
//	备    注 : 
//	作    者 : 赵红军
//	时    间 : 2009年11月7日
//	返 回 值 : void
//	参数说明 : DWORD dwDAddr,WORD wDAddEx,	-目的地址
//				BYTE byType,				-操作类型[0:失败跳过 1:成功跳过 2:抄读]
//				BYTE* pData,BYTE byLen		-645帧
////////////////////////////////////////////////////////////////////
void TxAfn14_F1(DWORD dwDAddr,WORD wDAddEx,BYTE byType, BYTE* pData, BYTE byLen)
{
TRouterInfo *pRInfo=GetRouterInfo();
TRouter *p=GetRouterApp();
BYTE Len=0,Buf[130];

	if(byLen>128)
	{
		Trace("! Overflow !");
		return;
	}
	Buf[Len++] = byType;
	Buf[Len++] = 0; //通信延时相关性标志
	Buf[Len++] = byLen;
	if(byLen)
	{
		memcpy(&Buf[Len],pData,byLen);
		Len += byLen;
	}
	Buf[Len++] = 0;
	if(pRInfo->byChipType == MCHIP_ES || pRInfo->byChipType == MCHIP_MI)
	{
		Tx_698Fm0(AFN14,F1,Buf,Len);
	}
	else
	{
		Tx_698Fm1(dwDAddr,wDAddEx,0,NULL,AFN14,F1,Buf,Len);
	}
	if(2 == byType)
		PreSetFailInfo(dwDAddr,wDAddEx); //预置本次抄读失败信息

	RT698_TxDirect();
}

//////////////////////////////////////////////////////////////////
//	函 数 名 : TxAfn14_F2
//	函数功能 : 回应时钟
//	处理过程 : 
//	备    注 : 
//	作    者 : 赵红军
//	时    间 : 2009年11月6日
//	返 回 值 : void
//	参数说明 : void
//////////////////////////////////////////////////////////////////
void TxAfn14_F2(void)
{
BYTE byBuf[6];

	byBuf[0] = gSysTime.Sec;
	byBuf[1] = gSysTime.Min;
	byBuf[2] = gSysTime.Hour;
	byBuf[3] = gSysTime.Day;
	byBuf[4] = gSysTime.Mon;
	byBuf[5] = gSysTime.wYear-2000;
	Tx_698Fm0(AFN14,F2,byBuf,6);
	RT698_TxDirect();
}

BOOL TxAfn14_F3(BYTE *pData, BYTE byLen)
{
BYTE Len=0,Buf[130];

	if(byLen>128)
	{
		Trace("! Overflow2 !");
		return FALSE;
	}
	Buf[Len++] = byLen;
	if(byLen)
	{
		memcpy(&Buf[Len],pData,byLen);
		Len += byLen;
	}
	Tx_698Fm0(AFN14,F1,Buf,Len);
	RT698_TxDirect();
	return TRUE;
}

BOOL RxAfn15_F1(BYTE* pBuf, DWORD dwLen)
{
WORD wDelay;

	wDelay = MW(pBuf[1],pBuf[0]);
	if(pBuf[3]==0)	//抄回长度为0
		return FALSE;

	return TRUE;
}

//zhj 2014.6.4
BOOL GetOKNum(BYTE *pBuf, DWORD *pdwOKNum)
{
T376_2TxFm1 *pRxFm=(T376_2TxFm1 *)pBuf;
BYTE* pOffset = (BYTE*)(pRxFm+1);

	CHECKPTR(pRxFm,FALSE);
	if(pRxFm->byInfoModule & 0x04)	//通讯模块标示
		pOffset += 6*2;	//地址域去掉
	pOffset += 3;
	*pdwOKNum = MDW(pOffset[3],pOffset[2],pOffset[1],pOffset[0]);
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : TxAfn15_F1
//	函数功能 : 文件传输
//	处理过程 : 
//	备    注 : 升级模块
//	作    者 : 赵红军
//	时    间 : 2014年6月4日
//	返 回 值 : BOOL
//	参数说明 : WORD wLen,BYTE* szPtr,DWORD *pdwOKNum
///////////////////////////////////////////////////////////////
BOOL TxAfn15_F1(WORD wLen, BYTE* szPtr, DWORD *pdwOKNum)
{
BYTE* pResult;

	if(TxCmd0(AFN15,F1,szPtr,wLen,10000,1,&pResult))
	{
		if(RecDeal(AFN15, F1, pResult, NULL))
		{
			if(GetOKNum(pResult,pdwOKNum))
			{
				//Trace("%d段接收完毕！",*pdwOKNum);
				return TRUE;
			}
		}
	}
	return FALSE;
}
#endif
