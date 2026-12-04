#if(0)///////////////////////////////////////////////////////////////
//	文 件 名 : zbBase.c
//	文件功能 : 
//	作    者 : 
//	创建时间 : 
//	项目名称 : 版本管理
//	操作系统 : 
//	备    注 : 
//	历史记录 : 
//	2014.4.24 zhj 修改CheckIDPara函数中，10-F2查询从节点信息时最后一帧查询数量逢10的倍数出错的BUG
//  2014.5.06 zhj 将抄表轮次由byCircle统一改为dwCircle
//				  修改CheckIDPara函数增加对采集器带地址模式的兼容
//				  增加GetCLLNo函数用于支持采集器带地址模式
//				  增加WriteCll、ReadCll、SetCllFlag、CheckClearCllFlag函数用于采集安徽采集器门节点记录
//  2014.05.10 zhj 为安徽用户增加SetAllCllFlag函数用于为抄采集器门节点数据置标志（启动抄表时统一置）
//  2014.06.04 zhj 修改Tx_698Fm0函数和TxCmd0函数，将发送数据的长度变量由BYTE改为WORD，以支持大包文件传输
//  2014.08.21 zhj 为路由工作的关键步骤添加FreshRTSta操作，用于液晶实时监视路由工作状态
//  2014.09.15 zhj  增加无线组网命令和初始化处理
//  2014.11.29 zhj  修改IsWorkTime函数，0点5分之前固定排除在抄表时段之外；修改CheckIDPara和StaIDNum中对虚拟测量点的处理
//  2015-09-30 zd  修改载波抄表开始时间为设定的开始时间
#endif///////////////////////////////////////////////////////////////
#include "RouterDrv.h"
#if(MT_MODULE == MT_DF6203_JZQ)
#include "cgy.h"
#include "ZbDef.h"

extern TGy *pGyRouter;
extern BOOL bSaveErrFrameEn;//允许保存异常通讯帧
extern WORD GetZMMPTimeErr(WORD wMPNo);
extern void writeTmRecord(WORD wNo,BYTE byResult,DWORD dwRecTim,WORD beforeTime, WORD afterTime);

///////////////////////////////////////////////////////////////
//	函 数 名 : IsFirstOfCll
//	函数功能 : 判断该测量点是否为所在采集器下的第一个
//	处理过程 : 
//	备    注 : 
//	作    者 : 赵红军
//	时    间 : 2015年4月7日
//	返 回 值 : BOOL
//	参数说明 : TMP *pMP
///////////////////////////////////////////////////////////////
BOOL IsFirstOfCll(TMP *pMP)
{
TGy *pGy=(TGy *)GethGy();
TMPInfo *pDI=pGy->apDI;
WORD wNo,wMPNum=pGy->wMPNum;
TMP *p;

	for(wNo=0; wNo<wMPNum; wNo++,pDI++)
	{
		p = pGetMP(pDI->wMPNo);
		if(!IsValidMeter(p))
			continue;
		if(IsVirtualMP(p->Cfg.Met.dwAddr,p->Cfg.Met.wAddrEx))
			continue;
		if(IsNullBuf(p->Cfg.Met.byCHLAddr,6))
			continue;
		if(0==memcmp(p->Cfg.Met.byCHLAddr,pMP->Cfg.Met.byCHLAddr,6))
		{
			return (p==pMP);
		}
	}
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : SetCllSynFlag
//	函数功能 : 为采集器下的所有测量点置已同步标志
//	处理过程 : 
//	备    注 : 
//	作    者 : 赵红军
//	时    间 : 2015年4月7日
//	返 回 值 : void
//	参数说明 : BYTE byCllAddr[6]
///////////////////////////////////////////////////////////////
void SetCllSynFlag(BYTE byCllAddr[6])
{
TGy *pGy=(TGy *)GethGy();
TMPInfo *pDI=pGy->apDI;
WORD wNo,wMPNum=pGy->wMPNum;
TMP *p;

	for(wNo=0; wNo<wMPNum; wNo++,pDI++)
	{
		p = pGetMP(pDI->wMPNo);
		if(!IsValidMeter(p))
			continue;
		if(IsVirtualMP(p->Cfg.Met.dwAddr,p->Cfg.Met.wAddrEx))
			continue;
		if(IsNullBuf(p->Cfg.Met.byCHLAddr,6))
			continue;
		if(0==memcmp(p->Cfg.Met.byCHLAddr,byCllAddr,6))
		{
			p->bySynFlag |= BIT0;
		}
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : AddIDPara
//	函数功能 : 向路由添加从节点信息
//	处理过程 : 
//	备    注 : 
//	作    者 : 赵红军
//	时    间 : 2015年4月2日
//	返 回 值 : WORD 成功添加的节点数量
//	参数说明 : BOOL bOnlyNew： 1-只添加新增节点 0-添加所有节点
///////////////////////////////////////////////////////////////
WORD AddIDPara(BOOL bOnlyNew)
{
TRouter *p=GetRouterApp();
TGy *pGy=(TGy *)GethGy();
TMPInfo *pDI=pGy->apDI;
WORD wNo,wMPNum=pGy->wMPNum;
BYTE byRule,byCnt=0,byBuf[6];
TID_Array RTID;
TRT_ID *pRTIDPtr;
TMP *pMP;
WORD wOkNum=0;

	//清除所有从节点
	if(bOnlyNew == 0)
		ClearRouterID698();
	//缓冲区准备
	pRTIDPtr = &RTID.tID[0];
	//下装所有从节点
	for(wNo=0;wNo<wMPNum;wNo++,pDI++)
	{
		pMP	= pGetMP(pDI->wMPNo);
		if(!IsValidMeter(pMP))
			continue;
		if(IsVirtualMP(pMP->Cfg.Met.dwAddr,pMP->Cfg.Met.wAddrEx))
			continue;
		if(bOnlyNew)
		{//只添加新增节点
			if(pMP->bySynFlag&BIT0)
				continue;
		}
		if(IsDlt645_07(pMP->Cfg.Met.wDrvID))
			byRule	= 2;
		else
			byRule	= 1;		
		if(IsNeedCllAddr() && !IsNullBuf(pMP->Cfg.Met.byCHLAddr,6))
		{//有采集器
			if(!IsFirstOfCll(pMP))
				continue;
			memcpy(pRTIDPtr->byAddr,pMP->Cfg.Met.byCHLAddr,6);
			pRTIDPtr->byRule = byRule;
			pRTIDPtr ++;
			byCnt ++;
			wOkNum ++;
		}
		else
		{//载波表
			MDDWW2Byte(pMP->Cfg.Met.dwAddr, pMP->Cfg.Met.wAddrEx, byBuf);
			memcpy(pRTIDPtr->byAddr,byBuf,6);
			pRTIDPtr->byRule = byRule;
			pRTIDPtr ++;
			byCnt ++;
			wOkNum ++;
		}
		if((byCnt >= p->byMaxIDNumEach)||(byCnt >= 10))
		{
			RTID.byNum = byCnt;
			if(p->fAddID)
				p->fAddID(&RTID);
			else
				ExTxAfn11_F1((HPARA)&RTID);
			byCnt = 0;
			pRTIDPtr = &RTID.tID[0];
		}
	}
	if(byCnt!=0)
	{
		RTID.byNum = byCnt;
		if(p->fAddID)
			p->fAddID(&RTID);
		else
			ExTxAfn11_F1((HPARA)&RTID);
	}
	//重新检查节点数量
	if(bOnlyNew == 0)
		CheckIDNum();
	//档案更新后实时历史数据重抄
	p->dwOldReCjTime = 0;
	return wOkNum;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : CheckIDPara
//	函数功能 : 检查从节点参数
//	处理过程 : 删除多余节点补充缺失节点
//	备    注 : 2013.9改为清除->同步模式
//	备    注 : 2015.4改为清除->添加删除模式
//	作    者 : 赵红军
//	时    间 : 2009年11月6日
//	返 回 值 : BOOL
//	参数说明 : void 
///////////////////////////////////////////////////////////////
extern BYTE gbyDeamonFlag;
BOOL CheckIDPara(void)
{
TRouter *p=GetRouterApp();
TGy *pGy=(TGy *)GethGy();
TRouterInfo *pRInfo=GetRouterInfo();
WORD wNo,wAddrEx,wMPNum=pGy->wMPNum,wIDNum=StaIDNum();
BYTE byI,byRecNum,byAddr[60],byReadNum,byRetry=0;
BOOL bChanged=FALSE;
DWORD dwAddr;
TMP *pMP;
TMPInfo *pDI=pGy->apDI;

	//不需要节点档案的模块(瑞斯康)
	if((pRInfo->bySubMode == 0)&&(pRInfo->byCBMode == 1))
		return TRUE;
	//暂停路由
	if(p->byRouterStart)
		StopRouter();
	//集中器档案为空
	if(wIDNum == 0)
	{
		ClearRouterID698();
		return TRUE;
	}
	//节点检查及添加删除(最多3次)
	for(byRetry=0; byRetry<3; byRetry++)
	{
		bChanged = FALSE;
		//清除所有已同步标志
		pDI=pGy->apDI;
		for(wNo=0;wNo<wMPNum;wNo++,pDI++)
		{
			pMP	= pGetMP(pDI->wMPNo);
			if(NULLP != pMP)
				pMP->bySynFlag &= (~BIT0);
		}
		//清空待删除地址列表
		p->wDelNum = 0;
		memset(&p->DelAddr[0][0], 0, sizeof(p->DelAddr));
		//获取节点数量
		if(!CheckIDNum())
		{
			return FALSE;
		}
		//1、先判断个数
		if(pRInfo->wIDNum != 0)
		{
			//2、检查路由从节点信息
			for(wNo=0; wNo<(pRInfo->wIDNum+9)/10; wNo++)
			{
				//计算包数
				if(wNo == ((pRInfo->wIDNum+9)/10-1))
					byReadNum	= pRInfo->wIDNum-10*wNo;
				else
					byReadNum	= 10;
				//每包读10个节点
				if(!ExTxAfn10_F2((WORD)(1+wNo*10),byReadNum,byAddr,&byRecNum))
				{
					return FALSE;
				}		
				for(byI=0; byI<byRecNum; byI++)
				{//检验路由上报的节点地址
					MDByte2DWW(&byAddr[byI*6],&dwAddr,&wAddrEx);
					//该地址为采集器地址
					if(IsNeedCllAddr() && IsCll(dwAddr, wAddrEx))
					{
						SetCllSynFlag(&byAddr[byI*6]);
					}
					else if(pMP=pGetMPEx(dwAddr, wAddrEx))
					{//该地址在档案中存在
						if(IsByCLL(dwAddr, wAddrEx)&&IsNeedCllAddr())
						{
							if(p->wDelNum < MAX_DEL_NUM)
							{//加入待删除地址列表
								memcpy(&p->DelAddr[p->wDelNum][0], &byAddr[byI*6], 6);
								p->wDelNum ++;
							}
							else
							{//删除数量超限转为清空添加模式
								AddIDPara(0);
								return TRUE;
							}
						}
						else
						{
							pMP->bySynFlag |= BIT0;
						}
					}
					else
					{//该地址为非法地址
						if(p->wDelNum < MAX_DEL_NUM)
						{//加入待删除地址列表
							memcpy(&p->DelAddr[p->wDelNum][0], &byAddr[byI*6], 6);
							p->wDelNum ++;
						}
						else
						{//删除数量超限转为清空添加模式
							AddIDPara(0);
							return TRUE;
						}
					}
				}
			}
			//删除非法节点
			if(p->wDelNum != 0)
			{
				if(p->wDelNum == pRInfo->wIDNum)
				{//节点需要全部删除
					AddIDPara(0);
					return TRUE;
				}
				for(wNo=0; wNo<p->wDelNum; wNo++)
				{
					MDByte2DWW(&p->DelAddr[wNo][0], &dwAddr, &wAddrEx);
					if(!TxAfn11_F2(dwAddr, wAddrEx))
					{//删除操作失败转为清空添加模式
						AddIDPara(0);
						return TRUE;
					}
				}
				p->wDelNum = 0;
				bChanged = TRUE;
			}
		}
		else
			bChanged = TRUE;
		//下装新增加节点
		if(AddIDPara(1) > 0)
			bChanged = TRUE;
		if(bChanged == FALSE)
			break;
	}
	//三次添加删除未能实现同步
	if(byRetry >= 3)
	{
		AddIDPara(0);
	}
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : StaIDNum
//	函数功能 : 根据集中器档案信息统计路由节点数量
//	处理过程 : 
//	备    注 : 用于校准路由模块节点信息
//	作    者 : Administrator
//	时    间 : 2011年8月24日
//	返 回 值 : WORD
//	参数说明 : void
///////////////////////////////////////////////////////////////
WORD StaIDNum(void)
{
TGy *pGy=pGyRouter; //(TGy *)GethGy();
TMPInfo *pDI=(TMPInfo *)pGy->apDI,*pDI2;
WORD wNo,wNo2,wMPNum=pGy->wMPNum,wCnt=0;
TMP *pMP,*pMP2;

	//采集器无地址模式 zhj 2014.11.29
	if(!IsNeedCllAddr())
	{
		for(wNo=0;wNo<wMPNum;wNo++,pDI++)
		{
			pMP	= pGetMP(pDI->wMPNo);
			if(IsValidMeter(pMP))
			{
				if(!IsVirtualMP(pMP->Cfg.Met.dwAddr,pMP->Cfg.Met.wAddrEx))
					wCnt ++;
			}
		}
		return wCnt;
	}
	
	for(wNo=0;wNo<wMPNum;wNo++,pDI++)
	{
		pMP	= pGetMP(pDI->wMPNo);
		if(IsNullBuf(pMP->Cfg.Met.byCHLAddr,6))
		{
			wCnt ++;
			continue;
		}
		pDI2=(TMPInfo *)pGy->apDI;
		for(wNo2=0;wNo2<wNo;wNo2++,pDI2++)
		{
			pMP2 = pGetMP(pDI2->wMPNo);
			if(memcmp(pMP->Cfg.Met.byCHLAddr,pMP2->Cfg.Met.byCHLAddr,6)==0)
			{
				break;
			}
		}
		if(wNo2 == wNo)
		{
			if(!IsVirtualMP(pMP->Cfg.Met.dwAddr,pMP->Cfg.Met.wAddrEx))// zhj 2014.11.29
				wCnt ++;
		}
	}
	return wCnt;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : CheckCllAddr
//	函数功能 : 将节点地址映射为采集器地址
//	处理过程 : 
//	备    注 : 如直接采集则不映射
//	作    者 : 赵红军
//	时    间 : 2009年12月8日
//	返 回 值 : void
//	参数说明 : DWORD dwAddr,WORD wAddrEx,		//源地址
//				DWORD* pdwOAddr,WORD* pwOAddrEx	//映射后地址
///////////////////////////////////////////////////////////////
void CheckCllAddr(DWORD dwAddr,WORD wAddrEx,DWORD* pdwOAddr,WORD* pwOAddrEx)
{
TMP* pMP;

	if(IsByCLL(dwAddr,wAddrEx) && IsNeedCllAddr())
	{
		pMP = pGetMPEx(dwAddr,wAddrEx);
		*pdwOAddr = MDW(pMP->Cfg.Met.byCHLAddr[3],pMP->Cfg.Met.byCHLAddr[2],pMP->Cfg.Met.byCHLAddr[1],pMP->Cfg.Met.byCHLAddr[0]);
		*pwOAddrEx = MW(pMP->Cfg.Met.byCHLAddr[5],pMP->Cfg.Met.byCHLAddr[4]);
	}
	else
	{
		*pdwOAddr = dwAddr;
		*pwOAddrEx = wAddrEx;
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : CheckVerInfo
//	函数功能 : 查询路由版本信息
//	处理过程 : 
//	备    注 : 
//	作    者 : 赵红军
//	时    间 : 2009年11月6日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL CheckVerInfo(void)
{
	return TxAfn03_F10();
}

///////////////////////////////////////////////////////////////
//	函 数 名 : CheckMainID
//	函数功能 : 检查主节点地址
//	处理过程 : 
//	备    注 : 与集中器地址不一致时强行设置
//	作    者 : 赵红军
//	时    间 : 2009年11月6日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL CheckMainID(void)
{	
	return TxAfn03_F4();
}

///////////////////////////////////////////////////////////////
//	函 数 名 : CheckMainStatus
//	函数功能 : 检查主节点状态字
//	处理过程 : 
//	备    注 : 
//	作    者 : 赵红军
//	时    间 : 2009年11月6日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL CheckMainStatus(void)
{	
TRouter *p=(TRouter *)GethApp();
TRouterInfo *pRInfo=GetRouterInfo();

	if(!TxAfn03_F5())
		return FALSE;
	
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : CheckMaxTimeout
//	函数功能 : 查询点抄最大超时时间
//	处理过程 : 
//	备    注 : 
//	作    者 : 赵红军
//	时    间 : 2009年11月6日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL CheckMaxTimeout(void)
{	
	return TxAfn03_F7();
}

///////////////////////////////////////////////////////////////
//	函 数 名 : CheckIDNum
//	函数功能 : 查询载波节点数量
//	处理过程 : 
//	备    注 : 
//	作    者 : 赵红军
//	时    间 : 2009年11月6日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL CheckIDNum(void)
{
TRouterInfo *pRInfo=GetRouterInfo();
TRouter *p=(TRouter *)GethApp();
WORD wIDNum=StaIDNum();
BOOL bRc;

	FreshRTSta(RTST_CHKIDNUM, NULLP, NULLP, NULLP);
	if(p->fCheckIDNum)
		bRc = p->fCheckIDNum();
	else
		bRc = TxAfn10_F1();
	if(bRc)
		FreshRTSta(RTST_CHKIDNUM, 0, NULLP, 1);
	else
		FreshRTSta(RTST_CHKIDNUM, 0, NULLP, 2);

	return bRc;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : ChkStudySta
//	函数功能 : 查询路由运行状态
//	处理过程 : 
//	备    注 : 用于判断学习（组网）是否完成
//	作    者 : Administrator
//	时    间 : 2012年12月26日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL ChkStudySta(void)
{
TRouter *p=(TRouter *)GethApp();
TRouterInfo *pRInfo=GetRouterInfo();
WORD wIDNum=StaIDNum();
BOOL bRc;

	if(p->fChkStudySta)
	{
		bRc = p->fChkStudySta();
	}
	else
	{
		bRc = TxAfn10_F4();
	}
	//节点数量检验
	if( bRc && (pRInfo->wIDNum != wIDNum) )
	{
		if(pRInfo->bySubMode == 1)
		{
			FreshIDPara(1);
		}
	}
	return bRc;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : GetWILChanel
//	函数功能 : 获取无线模块信道号
//	处理过程 : 
//	备    注 : 
//	作    者 : Administrator
//	时    间 : 2012年7月26日
//	返 回 值 : BOOL
//	参数说明 : BYTE *pChannel
///////////////////////////////////////////////////////////////
BOOL GetWILChanel(BYTE *pChannel,BYTE *pCACPwr,BYTE *pBaud,WORD *pMesh,BYTE *pRouter,BYTE *pPre1,BYTE *pPre2)
{
TRouterInfo *p=GetRouterInfo();

/*
	switch(p->byChipType)
	{
	case MCHIP_HR:
		StopRouter();
		MySleep(3000);
		HR_TxAfn03_F26();
		if(!FC_TxAfn03_F7())
		{
			ResumeRouter();
			return FALSE;
		}
		break;
	case MCHIP_FC:
		StopRouter();
		MySleep(3000);
		if(!FC_TxAfn03_F7())
		{
			ResumeRouter();
			return FALSE;
		}
		break;
	case MCHIP_RL:
	case MCHIP_SR:
		if(!SR_TxAfn15_F2())
		{
			ResumeRouter();
			return FALSE;
		}
		break;
	default:
		return FALSE;
	}
*/
	*pChannel = p->byChanelNo;
	*pCACPwr = p->byCACPower;
	*pBaud = p->byCACBaud;
	*pMesh = p->wMesh;
	*pRouter = p->byCACRouter;
	*pPre1 = p->byCACPre1;
	*pPre2 = p->byCACPre2;
	
	ResumeRouter();
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : GetWILPara
//	函数功能 : 获取无线信道参数
//	处理过程 : 
//	备    注 : 
//	作    者 : Administrator
//	时    间 : 2012年7月26日
//	返 回 值 : BOOL
//	参数说明 : BYTE *pChannel
///////////////////////////////////////////////////////////////
BOOL GetWILPara(BYTE *pChannel,BYTE *pCACPwr)
{
TRouterInfo *pRInfo=GetRouterInfo();
TRouter *p=GetRouterApp();
BYTE byStart=p->byRouterStart;
BOOL bRc=TRUE;

	if(byStart)
	{
		StopRouter();
		MySleep(3000);
	}
	if(!TxAfn03_F8())
	{
		bRc = FALSE;
	}
	*pChannel = pRInfo->byChanelNo;
	*pCACPwr = pRInfo->byCACPower;
	if(byStart)
	{
		ResumeRouter();
	}
	return bRc;
}

BOOL SetRTPara(void)
{
TRouter *p=(TRouter *)GethApp();
TRouterInfo *pRInfo=GetRouterInfo();

	//需特殊设置的参数
	if(p->fSetRTPara)
		p->fSetRTPara();
	//微功率无线需设置通道参数
	if(pRInfo->byCommMode == 3)
	{
		p->bStuFirst = TRUE; //先组网后抄表 zhj 2014.9.15
		return TRUE; //TxAfn05_F5(254,255);	//设置信道号
	}
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : SetWILChanel
//	函数功能 : 设置无线模块信道号
//	处理过程 : 
//	备    注 : 
//	作    者 : Administrator
//	时    间 : 2012年7月26日
//	返 回 值 : BOOL
//	参数说明 : BYTE *pChannel
///////////////////////////////////////////////////////////////
BOOL SetWILChanel(BYTE byChannel)
{
TRouterInfo *p=GetRouterInfo();

/*
	switch(p->byChipType)
	{
	case MCHIP_HR:
		StopRouter();
		MySleep(3000);
		FC_TxAfn03_F7();
		if(!FC_TxAfn05_F4(byChannel))
		{
			ResumeRouter();
			return FALSE;
		}
		MySleep(5000);
		FC_TxAfn03_F7();
		break;
	case MCHIP_FC:
		StopRouter();
		MySleep(3000);
		if(!FC_TxAfn05_F4(byChannel))
		{
			ResumeRouter();
			return FALSE;
		}
		FC_TxAfn03_F7();
		break;
	case MCHIP_RL:
	case MCHIP_SR:
		StopRouter();
		MySleep(3000);
		SR_TxAfn15_F2();
		if(!SR_TxAfn15_F1(byChannel))
		{
			ResumeRouter();
			return FALSE;
		}
		SR_TxAfn15_F2();
		break;
	default:
		return FALSE;
	}
*/
	ResumeRouter();
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : SetWILPara
//	函数功能 : 设置无线信道参数
//	处理过程 : 
//	备    注 : 
//	作    者 : Administrator
//	时    间 : 2012年7月26日
//	返 回 值 : BOOL
//	参数说明 : BYTE *pChannel
///////////////////////////////////////////////////////////////
BOOL SetWILPara(BYTE byChannel, BYTE byPower)
{
TRouter *p=GetRouterApp();
BYTE byStart=p->byRouterStart;

	if(byStart)
	{
		StopRouter();
		MySleep(3000);
	}
	if(!TxAfn05_F5(byChannel,byPower))
	{
		if(byStart)
			ResumeRouter();
		return FALSE;
	}
	TxAfn03_F8();

	if(byStart)
	{
		ResumeRouter();
	}
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : StartNetBuild
//	函数功能 : 开始组网
//	处理过程 : 
//	备    注 : 
//	作    者 : Administrator
//	时    间 : 2012年7月27日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL StartNetBuild(void)
{
	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : ReqDeNetID
//	函数功能 : 读取未入网节点信息
//	处理过程 : 
//	备    注 : 小无线用
//	作    者 : Administrator
//	时    间 : 2012年8月17日
//	返 回 值 : BOOL
//	参数说明 : WORD wStart,BYTE byNum,	-- 查询起始序号和数量(最多10个)
//				 BYTE* pAddr,BYTE* pbyNum -- 返回地址列表和数量
///////////////////////////////////////////////////////////////
BOOL ReqDeNetID(WORD wStart, BYTE byNum, BYTE* pAddr, BYTE* pbyNum)
{
/*TRouter *p=(TRouter *)GethApp();
TRouterInfo *pRInfo=GetRouterInfo();
TTask *pTKRouter=GetRouterTask();

	StopRouter();
	OS_SetTimerEx(TMID_TRANSDELAY,60*1000,(HPARA)pTKRouter); //延时恢复*/
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : ReqInNetID
//	函数功能 : 读取已入网节点信息
//	处理过程 : 
//	备    注 : 小无线用
//	作    者 : Administrator
//	时    间 : 2012年8月17日
//	返 回 值 : BOOL
//	参数说明 : WORD wStart,BYTE byNum,	-- 查询起始序号和数量
//				 BYTE* pAddr,BYTE* pbyNum -- 返回地址列表和数量
///////////////////////////////////////////////////////////////
BOOL ReqInNetID(WORD wStart, BYTE byNum, BYTE* pAddr, BYTE* pbyNum)
{
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : ReqIDInfo
//	函数功能 : 读取已下载从节点信息
//	处理过程 : 
//	备    注 : 小无线用
//	作    者 : Administrator
//	时    间 : 2012年8月17日
//	返 回 值 : BOOL
//	参数说明 : WORD wStart,BYTE byNum,	-- 查询起始序号和数量
//				 BYTE* pAddr,BYTE* pbyNum -- 返回地址列表和数量
///////////////////////////////////////////////////////////////
BOOL ReqIDInfo(WORD wStart, BYTE byNum, BYTE* pAddr, BYTE* pbyNum)
{
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : ClearRelay
//	函数功能 : 清除当前节点中继路由信息
//	处理过程 : 
//	备    注 : 
//	作    者 : Administrator
//	时    间 : 2012年8月18日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void ClearRelay(void)
{
TMP *pMP=pGetMP(GetMP());
	
	CHECKPTR0(pMP);
	pMP->Cfg.Met.tMeterWork.byRelayDeep = 0;
	//.memset(pMP->Cfg.Met.tMeterWork.byRelayAddr, 0, 8);
	memset(&pMP->Cfg.Met.tMeterWork.byRelayAddr[0][0], 0, 24);
}

///////////////////////////////////////////////////////////////
//	函 数 名 : ReNetwork
//	函数功能 : 重新启动组网
//	处理过程 : 
//	备    注 : (外部调用需加PV)
//	作    者 : Administrator
//	时    间 : 2012年8月21日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL ReBuildNet(void)
{
TRouterInfo *pRInfo=GetRouterInfo();
TRouter *p=GetRouterApp();

	SM_P(MPV_ZBPORT);
	if(p->byStatus < MST_REST)
	{
		SM_V(MPV_ZBPORT);
		return TRUE;
	}
	StopRouter();
	p->byStatus = MST_REST;
	if(TxAfn11_F102())		//zhj 2014.9.14
	{		
		p->byCause = 5; 
		pRInfo->byRunStatuse &= (~BIT0);
		pRInfo->dwNetBuildSTime = indw(MREG_Y2KSECS);
		pRInfo->dwNetBuildETime = 0;
		pRInfo->wNetnum = pRInfo->wDeNetnum = 0;
		SM_V(MPV_ZBPORT);
		return TRUE;
	}
	SM_V(MPV_ZBPORT);
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : HR_TransDebug
//	函数功能 : 
//	处理过程 : 
//	备    注 : 宏睿远程调试接口
//	作    者 : 赵红军
//	时    间 : 2012年9月18日
//	返 回 值 : BOOL
//	参数说明 : BYTE* Txd,BYTE byTxLen,		//发送报文
//				BYTE** pRec,BYTE* pbyRxLen	//接收报文
///////////////////////////////////////////////////////////////
BOOL HR_TransDebug(BYTE byFn,BYTE* Txd,BYTE byTxLen,BYTE** pRec,BYTE* pbyRxLen,BYTE* pbyRFn)
{
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : SetBlindMode
//	函数功能 : 设置无线模块为盲抄模式
//	处理过程 : 
//	备    注 : 不组网直接抄表（用于车间调试）
//	作    者 : Administrator
//	时    间 : 2012年10月31日
//	返 回 值 : BOOL
//	参数说明 : BYTE byOnOff
///////////////////////////////////////////////////////////////
BOOL SetBlindMode(BYTE byOnOff)
{
TRouterInfo *p=GetRouterInfo();

	switch(p->byChipType)
	{
//	case MCHIP_RL:		return RL_TxAfn15_F225(byOnOff);

	default:
		return TRUE;
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : IsNeedCllAddr
//	函数功能 : 判断当前路由方案是否需要下发采集器地址
//	处理过程 : 
//	备    注 : 鼎信无采集器地址，东软支持无地址，晓程自组网支持无地址，
//				晓程N12需要下载采集器地址，锐拔需要下载采集器地址
//	作    者 : Administrator
//	时    间 : 2011年8月24日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL IsNeedCllAddr(void)
{
TRouterInfo *pRInfo = (TRouterInfo*)GetRouterInfo();
TSysCfg *pSysCfg=&gSysCfg;

	if(pRInfo->byChipType == MCHIP_RL)
		return TRUE;
	if(pRInfo->byChipType == MCHIP_SR)
		return TRUE;
	if(pRInfo->byChipType == MCHIP_FC)
		return TRUE;
	if(pRInfo->byChipType == MCHIP_HR)
		return TRUE;
	if(pRInfo->byChipType == MCHIP_MX)
		return TRUE;
	return (pSysCfg->byRouter & BIT1) != 0;
}

BOOL IsValidMeter(TMP *pMP)
{
	if(pMP==NULLP)
		return FALSE;
	if(pMP->byValid==0)
		return FALSE;
	if(pMP->byType!=MP_METER)
		return FALSE;

	return TRUE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : GetNumOfDeep
//	函数功能 : 获取通过某个中继深度抄到表的数量
//	处理过程 : 
//	备    注 : 
//	作    者 : Administrator
//	时    间 : 2011年12月16日
//	返 回 值 : WORD
//	参数说明 : BYTE byDeep　1：1级中继 2：2级中继 …
///////////////////////////////////////////////////////////////
WORD GetNumOfDeep(BYTE byDeep)
{
TGy *pGy=pGyRouter;
TMPInfo *pDI=(TMPInfo *)pGy->apDI;
WORD wNo,wMPNum=pGy->wMPNum,wCnt=0;
TMP *pMP;
	if (pGyRouter == NULL)
		return 0;
	for(wNo=0;wNo<wMPNum;wNo++,pDI++)
	{
		pMP	= pGetMP(pDI->wMPNo);
		if(IsValidMeter(pMP) && (pMP->Cfg.Met.tMeterWork.byRelayDeep == byDeep))
		{
			wCnt ++;
		}
	}

	return wCnt;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : GetLastRelay
//	函数功能 : 获取指定测量点号的上1级中继测量点号
//	处理过程 : 
//	备    注 : 
//	作    者 : Administrator
//	时    间 : 2011年12月23日
//	返 回 值 : WORD
//	参数说明 : WORD wMPNo
///////////////////////////////////////////////////////////////
WORD GetLastRelay(WORD wMPNo)
{
TMP *pMP=pGetMP(wMPNo);
DWORD dwAddr;
WORD wAddrEx;
BYTE byAddr[6];

	if(TxAfn10_F3(pMP->Cfg.Met.dwAddr,pMP->Cfg.Met.wAddrEx))
	{
		memcpy(&byAddr[0], &pMP->Cfg.Met.tMeterWork.byRelayAddr[0][0], 6);
		MDByte2DWW(&byAddr[0], &dwAddr, &wAddrEx);
		return GetMPNoByAddr(dwAddr,wAddrEx);
	}
	return 0;
}
///////////////////////////////////////////////////////////////
//	函 数 名 : ClearAllFoundFlag
//	函数功能 : 清除所有已上报标志
//	处理过程 : 
//	备    注 : 在启动表号搜索时调用
//	作    者 : Administrator
//	时    间 : 2011年12月24日
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void ClearAllFoundFlag(void)
{
WORD wMPNo,wNo;
TMP *pMP;
TSysData *pData=gpSysData;

	for(wNo=0; wNo<MAX_MP_NUM; wNo++)
	{
		wMPNo	= (WORD)(wNo+MP_STARTNO);
		pData->NewMeter[wNo].bValid=FALSE;
		if(mp_IsValid(wMPNo))
		{
			pMP	= pGetMP(wMPNo);
			if(IsValidMeter(pMP))
				pMP->Cfg.Met.tMeterWork.byCtrlType &= (~BIT0);
		}		
	}
}
///////////////////////////////////////////////////////////////
//	函 数 名 : IsCll
//	函数功能 : 判断节点地址是否为采集器地址
//	备    注 : 
//	作    者 : 赵红军
//	时    间 : 2011年5月9日
//	返 回 值 : BOOL
//	参数说明 : DWORD dwAddr,WORD wAddrEx
///////////////////////////////////////////////////////////////
BOOL IsCll(DWORD dwAddr,WORD wAddrEx)
{
TGy *pGy=pGyRouter;
TMPInfo *pDI=(TMPInfo *)pGy->apDI;
WORD wNo,wMPNum=pGy->wMPNum;
BYTE byCHL[6];
TMP *pMP;

	MDDWW2Byte(dwAddr,wAddrEx,byCHL);
	for(wNo=0;wNo<wMPNum;wNo++,pDI++)
	{
		pMP	= pGetMP(pDI->wMPNo);
		if(!IsValidMeter(pMP))
			continue;
		if(0==memcmp(pMP->Cfg.Met.byCHLAddr,byCHL,6))
			return TRUE;
	}
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : IsWorkTime
//	函数功能 : 
//	处理过程 : 
//	备    注 : 
//	作    者 : 
//	时    间 : 2011年4月25日
//	返 回 值 : BOOL
//	参数说明 : void
///////////////////////////////////////////////////////////////
BOOL IsWorkTime(void)
{
#if(MD_CSG2015)
TRouterInfo *pRInfo=GetRouterInfo();
TSysCfg *pSysCfg=&gSysCfg;
WORD wNow;
WORD wStart;
TTime Time = {0};

	if(pRInfo->byCommMode<=2)//载波
		Sec2Time(pSysCfg->CJCfg[MAX_DWONPORT_NUM - 2].dwCBStartTime,&Time);
	else if(pRInfo->byCommMode == 3)//微功率无线
		Sec2Time(pSysCfg->CJCfg[MAX_DWONPORT_NUM - 1].dwCBStartTime,&Time);
	wStart = MW(Time.Hour,Time.Min);
	if((wStart == 0)||(wStart > 0x0C00))//采集需求，当设置时间为12点之后时，相当无效
		wStart = 0x000A;
	wNow = MW(gSysTime.Hour,gSysTime.Min);
	if((wNow < wStart)||(wNow >= 0x1732))  //设置开始时间~23:50
		return FALSE;
	return TRUE;
#elif(MD_GB2008)
#if 0  //.......
TSysCfg *pSys = &gSysCfg;
WORD wNow;
BYTE byI;

	wNow = MW(gSysTime.Hour,gSysTime.Min);
	if(wNow < 0x0005) 
		return FALSE;
	for(byI=0;byI<24;byI++)
	{
		if((wNow >= pSys->CJCfg[PORT_ZB].wCBStartTm[byI]) && (wNow < pSys->CJCfg[PORT_ZB]wCBEndTm[byI]))
			return TRUE;
	//.	if(wNow == pSys->wCBEndTm[byI]) //考虑时段首尾相连的情况
	//.		return FALSE;
	}
#endif
	return FALSE;
#endif
}

//////////////////////////////////////////////////////////////////////
//	函 数 名 : GetCllMeter
//	函数功能 : 获取采集器下第n个电表的地址
//	处理过程 : 
//	备    注 : 
//	作    者 : 
//	时    间 : 2011年4月26日
//	返 回 值 : BOOL
//	参数说明 : DWORD dwCllAddr,WORD wCllAddrEx, --采集器地址
//				 WORD wSeq, --序号n
//				 DWORD* pdwAddr,WORD* pwAddrEx  --第n个电表地址
//////////////////////////////////////////////////////////////////////
BOOL GetCllMeter(DWORD dwCllAddr, WORD wCllAddrEx, WORD wSeq, DWORD* pdwAddr, WORD* pwAddrEx)
{
TGy *pGy=(TGy *)GethGy();
TMPInfo *pDI=pGy->apDI;
WORD wNo,wMPNum=pGy->wMPNum;
BYTE byCll[6],byNum=0;
TMP *pMP;

	MDDWW2Byte(dwCllAddr,wCllAddrEx,byCll);
	for(wNo=0;wNo<wMPNum;wNo++,pDI++)
	{
		pMP	= pGetMP(pDI->wMPNo);
		if(!IsValidMeter(pMP))
			continue;
		if(0==memcmp(pMP->Cfg.Met.byCHLAddr,byCll,6))
		{
			if(wSeq==byNum)
			{
				*pdwAddr = pMP->Cfg.Met.dwAddr;
				*pwAddrEx= pMP->Cfg.Met.wAddrEx;
				return TRUE;
			}
			byNum ++;
		}
	}
	return FALSE;
}


void MDByte2DWW(BYTE* pBuf, DWORD* pdwAddr, WORD* pwAddrEx)
{
	*pdwAddr  = MDW(pBuf[3],pBuf[2],pBuf[1],pBuf[0]);
	*pwAddrEx = MW(pBuf[5],pBuf[4]);

}

void MDDWW2Byte(DWORD dwAddr, WORD wAddrEx,BYTE* pBuf)
{
	pBuf[5] = HIBYTE(wAddrEx);			
	pBuf[4] = LOBYTE(wAddrEx);			
	pBuf[3] = HHBYTE(dwAddr);		
	pBuf[2] = HLBYTE(dwAddr);		
	pBuf[1] = LHBYTE(dwAddr);		
	pBuf[0] = LLBYTE(dwAddr);
}

///////////////////////////////////////////////////////////////
//	函 数 名 : ReverseCpy
//	函数功能 : 将输入缓冲区内的字节反序到输出缓冲区
//	备    注 : 输入与输出不能为同一段内存
//	作    者 : 赵红军
//	时    间 : 2009年11月6日
//	返 回 值 : void
//	参数说明 : BYTE* outBuf,BYTE* inBuf,BYTE byLen
///////////////////////////////////////////////////////////////
void ReverseCpy(BYTE* outBuf,BYTE* inBuf,BYTE byLen)
{
BYTE i;

	for(i=0;i<byLen;i++)
	{
		outBuf[i] = inBuf[byLen-1-i];
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : *pGetMPEx
//	函数功能 : 根据地址获取测量点
//	处理过程 : 
//	备    注 : 注意：该函数只在载波端口下用，以保证地址不重复!
//	作    者 : Administrator
//	时    间 : 2011年6月29日
//	返 回 值 : TMP
//	参数说明 : DWORD dwAddr,WORD wAddrEx
///////////////////////////////////////////////////////////////
TMP *pGetMPEx(DWORD dwAddr, WORD wAddrEx)
{
TGy *pGy=pGyRouter;
WORD wNo,wMPNum=pGy->wMPNum;
TMPInfo *pDI=(TMPInfo *)pGy->apDI;
TMP *pMP;
	
	for(wNo=0;wNo<wMPNum;wNo++,pDI++)
	{
		pMP	= pGetMP(pDI->wMPNo);
		if(NULLP == pMP)
			continue;
		if((dwAddr == pMP->Cfg.Met.dwAddr)&&(wAddrEx == pMP->Cfg.Met.wAddrEx))
		{
			return pMP;
		}
	}
	return NULLP;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : *pGetVirtualMP
//	函数功能 : 根据采集器地址获取虚拟表测量点
//	处理过程 : 
//	备    注 : 虚拟表是搜表时遇到空采集器添加的地址全EE的测量点
//	作    者 : 赵红军
//	时    间 : 2014年10月17日
//	返 回 值 : TMP
//	参数说明 : BYTE CLL[6]
///////////////////////////////////////////////////////////////
TMP *pGetVirtualMP(BYTE CLL[6])
{
TGy *pGy=pGyRouter;
WORD wNo,wMPNum=pGy->wMPNum;
TMPInfo *pDI=(TMPInfo *)pGy->apDI;
TMP *pMP;
	
	for(wNo=0;wNo<wMPNum;wNo++,pDI++)
	{
		pMP	= pGetMP(pDI->wMPNo);
		if(NULLP == pMP)
			continue;
		if(memcmp(&CLL[0],&pMP->Cfg.Met.byCHLAddr[0],6)==0)
		{
			if(IsVirtualMP(pMP->Cfg.Met.dwAddr, pMP->Cfg.Met.wAddrEx))
				return pMP;
			else return NULLP;
		}		
	}
	return NULLP;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : IsExistCLL
//	函数功能 : 判断指定的采集器是否已存在
//	处理过程 : 
//	备    注 : 
//	作    者 : 赵红军
//	时    间 : 2014年12月25日
//	返 回 值 : BOOL
//	参数说明 : BYTE CLL[6]
///////////////////////////////////////////////////////////////
BOOL IsExistCLL(BYTE CLL[6])
{
TGy *pGy=pGyRouter;
WORD wNo,wMPNum=pGy->wMPNum;
TMPInfo *pDI=(TMPInfo *)pGy->apDI;
TMP *pMP;
	
	for(wNo=0;wNo<wMPNum;wNo++,pDI++)
	{
		pMP	= pGetMP(pDI->wMPNo);
		if(NULLP == pMP)
			continue;
		if(memcmp(&CLL[0],&pMP->Cfg.Met.byCHLAddr[0],6)==0)
			return TRUE;
	}
	return FALSE;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : RT698_PortRxClear
//	函数功能 : 清除路由端口接收缓冲区
//	处理过程 :
//	备    注 : 
//	作    者 : 
//	时    间 :
//	返 回 值 : void
//	参数说明 : TPort *pPort
///////////////////////////////////////////////////////////////
void RT698_PortRxClear(TPort *pPort)
{
TRx *pRx=GetRouterRx();	
DWORD dwDelay=0,dwTmp=0;

	pRx->dwWptr =0;
	while((dwDelay < 100)&&(dwTmp < 10000))
	{
		MySleep(10);
		dwTmp	+= 10;
		if(pPort->fRead(pPort,pRx))
			dwDelay	= 0;
		else
			dwDelay	+= 10;
		if(IsInWatching(pPort)&&pRx->dwWptr)//..Add 
		{//缓冲区监视
			WriteRxWatch(pRx->pBuf,pRx->dwWptr,NULL);
		}
		pRx->dwWptr =0;
	}
	pRx->dwRptr = 0;
	memset(pRx->pBuf,0,pRx->dwSize );
}

///////////////////////////////////////////////////////////////
//	函 数 名 : RT698_TxDirect
//	函数功能 : 调用路由端口直接发送函数
//	处理过程 :
//	备    注 : 
//	作    者 : 
//	时    间 :
//	返 回 值 : void
//	参数说明 : void
///////////////////////////////////////////////////////////////
void RT698_TxDirect(void)
{
TPort *pPort=GetRouterPort();
TTx	*pTx=GetRouterTx();

	if(IsInWatching(pPort))//..Add 
	{//缓冲区监视
		WriteTxWatch(pTx->pBuf,pTx->dwWptr,NULL);
	}
	pPort->fWrite(pPort,pTx);
	pPort->fTxStart(pPort); 
	pPort->byStatus = MPS_TX; //开始发送
	pPort->dwCtrlTime = gdwRunCount;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : SearchOneFrameEx
//	函数功能 : 检索帧格式
//	处理过程 : 
//	备    注 : 
//	作    者 : 赵红军
//	时    间 : 2009年11月6日
//	返 回 值 : DWORD
//	参数说明 : HPARA hBuf,DWORD dwLen
///////////////////////////////////////////////////////////////
DWORD SearchOneFrameEx(HPARA hBuf,DWORD dwLen)
{
BYTE *pBuf=(BYTE *)hBuf;
T376_2TxFm0 *pRxFm=(T376_2TxFm0 *)pBuf;
TRouterInfo *pRInfo=GetRouterInfo();
TRouter *p=GetRouterApp();
DWORD dwRc,dwFmLen;
BYTE byCheck;

	if(dwLen < 15)
		return FM_LESS;

	dwRc = SearchHead1(hBuf,dwLen,0,0x68);
	if(dwRc)
		return FM_ERR | dwRc;
	//错误帧长判断
	if(pRxFm->wLen > 0x120)
		return FM_ERR | 1;
	dwFmLen = pRxFm->wLen;
	if(dwFmLen > dwLen)
		return FM_LESS;
	if(pRInfo->byChipType!=MCHIP_HR)
	{
		if(!(pRxFm->byCtrl & 0x80))
			return FM_ERR | 1;
	}

	if(0x16 != pBuf[dwFmLen-1])
		return FM_ERR | 1;

	byCheck = CheckSum(&pRxFm->byCtrl,dwFmLen-5);
	if(byCheck != pBuf[dwFmLen-2])
	{
		return FM_ERR | dwFmLen;
	}
	
	if(pRInfo->byChipType==MCHIP_RL && p->byAckFirst == 1) //锐拔抄数先回确认帧
	{
		p->byAckFirst = 0;
		if(pRxFm->byAfn==0x00 && pRxFm->byDT1==0x01 && pRxFm->byDT2==0x00)
		{
			return	(FM_ERR | dwFmLen); 
		}
	}
	p->dwLastRxTime = gdwRunCount;
	p->byModuleType = pRxFm->byCtrl&0x3F;
	return FM_OK | dwFmLen;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : RxWait698_42
//	函数功能 : 接收698响应帧
//	处理过程 : 
//	备    注 : 
//	作    者 : 
//	时    间 : 2009年11月7日
//	返 回 值 : BYTE*			-接收到的响应报文指针
//	参数说明 : DWORD dwTime,	-接收等待时间
//				 BYTE* pResult,	-执行结果[正确/错误/无响应]
//				 DWORD* pdwLen	-接收到的响应报文长度
///////////////////////////////////////////////////////////////
BYTE* RxWait698_42(DWORD dwTime, BYTE* pResult, DWORD* pdwLen)
{
TPort *pPort=GetRouterPort();
TRouter *p=GetRouterApp();
TRx *pRx=GetRouterRx();	
TTask *pTK=GetRouterTask();
T376_2RxFm *pRxFm;
DWORD dwLen,Rc,Len;
int MsgLen;
DWORD dwTmpRPtr;

	*pResult = 0;
	*pdwLen  = 0;
	dwTime+=9; 	dwTime/=10; //转成Tick数据
	if(dwTime == 0)
		dwTime	= 1;
#if(MOS_MSVC)
	while(1)
#else
	while(dwTime--)
#endif
	{
		pTK->dwRunTime = gdwRunCount; //防止被判死机
		MySleep(10);
		dwLen = pPort->fRead(pPort,pRx);
		if(dwLen == 0)
			continue;		
		MsgLen=pRx->dwWptr - pRx->dwRptr;
		if(MsgLen<=0)
			pRx->dwWptr = pRx->dwRptr =0;
		pRx->dwBusy = gdwRunCount;	//防止标准RxMonitor函数判为字符超时
		Rc = SearchOneFrameEx(&pRx->pBuf[pRx->dwRptr],(DWORD)MsgLen);
		Len = Rc & ~FM_SHIELD; //已处理过的字节数
		switch(Rc & FM_SHIELD)
		{
		case FM_OK://广播报文
			*pResult = MAT_OK;
			*pdwLen  = Len;
#if(MFUN_GYWATCH)
			if(IsInWatching(pPort))
				WriteRxWatch(pRx->pBuf,pRx->dwWptr,"[Ok]");
#endif
			if(bSaveErrFrameEn)
			{
				FrameTrace(0,pRx->pBuf,pRx->dwWptr);
			}	
			//更新信道标识
			pRxFm=(T376_2RxFm *)&pRx->pBuf[pRx->dwRptr];
			p->byChanel = (pRxFm->byInfoChannel&0x0F)%4;
			dwTmpRPtr = pRx->dwRptr;
			pRx->dwRptr = pRx->dwWptr;
			return &pRx->pBuf[dwTmpRPtr];
		case FM_ERR:
			if(!Len)
				pRx->dwRptr++;
			else
				pRx->dwRptr += Len; //指针移到下一报文处
#if(MFUN_GYWATCH)
			if(IsInWatching(pPort))
				WriteRxWatch(pRx->pBuf,pRx->dwWptr,"[Err]");
#endif
			if(bSaveErrFrameEn)
			{
				FrameTrace(0,pRx->pBuf,pRx->dwWptr);
			}
			break;
		case FM_LESS:
			if(Len)
				pRx->dwRptr += Len; //指针移到下一报文处
			break;
		}

	}
	if(pRx->dwWptr != pRx->dwRptr)
		*pResult = MAT_ERR;
	else
		*pResult = MAT_NOASW;

	return &pRx->pBuf[pRx->dwRptr];
}

///////////////////////////////////////////////////////////////
//	函 数 名 : Tx_698Fm0
//	函数功能 : 组698帧
//	处理过程 :
//	备    注 : 与路由模块通信
//	作    者 : 
//	时    间 : 2009年11月6日
//	返 回 值 : void
//	参数说明 : BYTE byAfn,WORD wFn,BYTE* pData,WORD wLen
///////////////////////////////////////////////////////////////
void Tx_698Fm0(BYTE byAfn, WORD wFn, BYTE* pData, WORD wLen)
{
TTx *pTx=GetRouterTx();
T376_2TxFm0 *pTxFm=(T376_2TxFm0 *)pTx->pBuf;
BYTE *pBuf=(BYTE *)(pTxFm+1);
TRouter *p=(TRouter *)GetRouterApp();

	pTx->dwRptr	= pTx->dwWptr = 0;
	pTxFm->byS68 = 0x68;
	pTxFm->wLen = wLen+6+9;
	switch(byAfn)
	{
	case 0x00:
	case 0x06:
	case 0x14:
		pTxFm->byCtrl = p->byModuleType&0x3F;	//下行从动
		break;
	default:
		pTxFm->byCtrl = (p->byModuleType&0x3F) | BIT6;	//下行主动
		break;
	}
	pTxFm->byInfoModule = 0;					//路由模式，无附加节点，对集中器的通讯模块操作
	pTxFm->byInfoChannel= p->byChanel;			//信道标识
	pTxFm->byInfoAskLen = 40;					//预计应答字节数
	pTxFm->wInfoBaud    = 0;					//默认50 bps
	pTxFm->bySeq		= p->bySeq++;
	pTxFm->byAfn = byAfn;
	pTxFm->byDT1 = 1<<((wFn-1)%8);
	pTxFm->byDT2 = (wFn-1)/8;
	if(pData != NULL)
		memcpy(pBuf,pData,wLen);
	pBuf[wLen]	= CheckSum(&pTxFm->byCtrl,wLen+10);	 
	pBuf[wLen+1] = 0x16;
	pTx->dwWptr = sizeof(T376_2TxFm0)+wLen+2;
	
	if(bSaveErrFrameEn)
	{
		FrameTrace(1,pTx->pBuf,pTx->dwWptr);
	}
}

///////////////////////////////////////////////////////////////
//	函 数 名 : Tx_698Fm1
//	函数功能 : 组698帧
//	处理过程 :
//	备    注 : 与载波从节点通信
//	作    者 : 
//	时    间 : 2009年11月6日
//	返 回 值 : void
//	参数说明 : BYTE byAfn,WORD wFn,BYTE* pData,BYTE byLen
///////////////////////////////////////////////////////////////
void Tx_698Fm1(DWORD dwDAddr,WORD wDAddEx,BYTE byRelay,BYTE* pbyRelayAddr,BYTE byAfn,WORD wFn,BYTE* pData,BYTE byLen)
{
TTx *pTx=GetRouterTx();
T376_2TxFm1 *pTxFm=(T376_2TxFm1 *)pTx->pBuf;
TRouter *p=(TRouter *)GetRouterApp();
TRouterInfo *pRInfo=GetRouterInfo();
BYTE *pBuf=(BYTE *)(pTxFm+1);
BYTE byNo=0;

	pTx->dwRptr	= pTx->dwWptr = 0;
	pTxFm->byS68 = 0x68;
	pTxFm->wLen = byLen+6+9+12+byRelay*6;
	switch(byAfn)
	{
	case 0x00:
	case 0x06:
	case 0x14:
		pTxFm->byCtrl = p->byModuleType&0x3F; //下行从动
		break;
	default:
		pTxFm->byCtrl = (p->byModuleType&0x3F) | BIT6;	  //下行主动
		break;
	}

	pTxFm->byInfoModule = ((byRelay<<4)|0x04);  //路由模式，无附加节点，对从节点的通讯模块操作
	if(byAfn==2)
		pTxFm->byInfoModule |= 0x01; //不带路由或工作在旁路模式
	if((byAfn==0x13)||(byAfn==2))
		p->byChanel	= 0;
	pTxFm->byInfoChannel = p->byChanel;
	pTxFm->byInfoAskLen = 40;	//预计应答字节数;
	pTxFm->wInfoBaud    = 0;					//默认50 bps
	pTxFm->bySeq		= p->bySeq++;
	//源地址
	ReverseCpy(&pBuf[byNo],pRInfo->szMainNet,6);
	byNo += 6;
	//中继地址
	memcpy(&pBuf[byNo],pbyRelayAddr,byRelay*6);
	byNo += (byRelay*6);
	//目的地址
	pBuf[byNo++] = LLBYTE(dwDAddr);
	pBuf[byNo++] = LHBYTE(dwDAddr);
	pBuf[byNo++] = HLBYTE(dwDAddr);
	pBuf[byNo++] = HHBYTE(dwDAddr);
	pBuf[byNo++] = LOBYTE(wDAddEx);
	pBuf[byNo++] = HIBYTE(wDAddEx);
	pBuf[byNo++] = byAfn;
	pBuf[byNo++] = 1<<((wFn-1)%8);
	pBuf[byNo++] = (wFn-1)/8;
	if(pData != NULL)
	{
		memcpy(&pBuf[byNo],pData,byLen);
		byNo += byLen;
	}
	pBuf[6*2+byLen+byRelay*6+3]	= CheckSum(&pTxFm->byCtrl,6*2+byLen+10+byRelay*6);	 
	pBuf[6*2+byLen+byRelay*6+4]	= 0x16;
	pTx->dwWptr	= sizeof(T376_2TxFm1)+byNo+2;
	if(bSaveErrFrameEn)
	{
		FrameTrace(1,pTx->pBuf,pTx->dwWptr);
	}
}

////////////////////////////////////////////////////////////////////
//	函 数 名 : TxCmd0
//	函数功能 : 发送698命令并等待响应
//	处理过程 : 响应超时将重发命令/响应的报文指针由szPtr传出
//	备    注 : 与集中器通信模块通信
//	作    者 : 
//	时    间 : 2009年11月7日
//	返 回 值 : BOOL
//	参数说明 : BYTE byAfn, WORD wFn,		-下发命令的Afn/Fn
//			BYTE* pData, WORD wLen,			-下发命令的数据域
//			DWORD dwDelay,BYTE byReTimes,	-等待响应时间/重发次数
//			BYTE** szPtr					-响应的报文指针
////////////////////////////////////////////////////////////////////
BOOL TxCmd0(BYTE byAfn,WORD wFn,BYTE* pData,WORD wLen,DWORD dwDelay,BYTE byReTimes,BYTE** szPtr)
{
TPort *pPort=GetRouterPort();
TTx *pTx=GetRouterTx();
TRouter *p=GetRouterApp();
BYTE* Result;
BYTE byTmp;
DWORD dwLen;

	byTmp = byReTimes;
	*szPtr = NULL;
	while(byReTimes--)
	{
		pGyRouter->byJLFlag = TRUE; //锁定端口防止RxMonitor抢先接收数据
		RT698_PortRxClear(pPort);
		pTx->dwRptr = pTx->dwWptr = 0;
		Tx_698Fm0(byAfn, wFn, pData, wLen);
		RT698_TxDirect();
		Result = RxWait698_42(dwDelay,&byTmp,&dwLen);
		pGyRouter->byJLFlag = FALSE; //释放端口
		if(byTmp == MAT_OK)
		{
			*szPtr = Result;
			return TRUE;
		}
	}
	return FALSE;
}

BOOL ExTxCmd0(BYTE byAfn,WORD wFn,BYTE* pData,BYTE byLen,DWORD dwDelay,BYTE byReTimes,BYTE** szPtr,DWORD* pRLen)
{
TPort *pPort=GetRouterPort();
TTx *pTx=GetRouterTx();
TRouter *p=GetRouterApp();
BYTE* Result;
BYTE byTmp;

	byTmp = byReTimes;
	*szPtr = NULL;
	while(byReTimes--)
	{
		pGyRouter->byJLFlag = TRUE; //锁定端口防止RxMonitor抢先接收数据
		RT698_PortRxClear(pPort);
		pTx->dwRptr = pTx->dwWptr = 0;
		Tx_698Fm0(byAfn, wFn, pData, byLen);
		RT698_TxDirect();
		Result = RxWait698_42(dwDelay,&byTmp,pRLen);
		pGyRouter->byJLFlag = FALSE; //释放端口
		if(byTmp == MAT_OK)
		{
			*szPtr = Result;
			return TRUE;
		}
	}
	return FALSE;
}

//////////////////////////////////////////////////////////////////////
//	函 数 名 : TxCmd1
//	函数功能 : 发送698命令并等待响应
//	处理过程 : 响应超时将重发命令/响应的报文指针由szPtr传出
//	备    注 : 与载波表通信模块通信
//	作    者 : 
//	时    间 : 2009年11月7日
//	返 回 值 : BYTE - MAT_OK/MAT_ERR/MAT_NOASW
//	参数说明 : DWORD dwDAddr,WORD wDAddEx,		-目的地址(载波表地址)
//			BYTE byRelay,						-中继级别
//			BYTE* pbyRelayAddr,					-中继地址缓冲区
//			BYTE byAfn,WORD wFn,				-Afn/Fn
//			BYTE* pData,BYTE byLen,				-数据域/长度
//			DWORD dwDelay,BYTE byReTimes,		-等待响应时间/重发次数
//			BYTE** szPtr,BYTE* pRecLen			-响应的报文指针
//////////////////////////////////////////////////////////////////////
BYTE TxCmd1(DWORD dwDAddr,WORD wDAddEx,BYTE byRelay, BYTE* pbyRelayAddr, BYTE byAfn,WORD wFn,BYTE* pData,BYTE byLen,DWORD dwDelay,BYTE byReTimes,BYTE** szPtr,DWORD* pRecLen)
{
BYTE byTmp=0;
TPort *pPort=GetRouterPort();
TTx *pTx=GetRouterTx();
TRouter *p=GetRouterApp();
BYTE* Result;
DWORD dwLen;

	byTmp = byReTimes;
	*szPtr = NULL;
	while(byReTimes--)
	{
		pGyRouter->byJLFlag = TRUE; //锁定端口防止RxMonitor抢先接收数据
		RT698_PortRxClear(pPort);
		pTx->dwRptr = pTx->dwWptr = 0;
		Tx_698Fm1(dwDAddr,wDAddEx,byRelay, pbyRelayAddr, byAfn, wFn, pData, byLen);
		RT698_TxDirect();
		Result = RxWait698_42(dwDelay,&byTmp,&dwLen);
		pGyRouter->byJLFlag = FALSE; //释放端口
		if(byTmp == MAT_OK)
		{
			*szPtr = Result;
			*pRecLen = dwLen;
			return byTmp;
		}
	}
	return byTmp;
}

WORD GetCLLNo(DWORD dwAddr, WORD wAddrEx)
{
TGy *pGy=pGyRouter;
TMPInfo *pDI=(TMPInfo *)pGy->apDI;
WORD wNo,wMPNum=pGy->wMPNum;
BYTE byCLL[6],byCnt=0,byOldCLL[6]={0};
TMP *pMP;
	
	MDDWW2Byte(dwAddr,wAddrEx,byCLL);
	for(wNo=0;wNo<wMPNum;wNo++,pDI++)
	{
		pMP	= pGetMP(pDI->wMPNo);
		if(!IsValidMeter(pMP))
			continue;
		if(IsNullBuf(pMP->Cfg.Met.byCHLAddr,6))
			continue;
		if(0==memcmp(pMP->Cfg.Met.byCHLAddr,byCLL,6))
		{
			//Trace("%x--No%d",dwAddr,byCnt);
			return byCnt;
		}
		else
		{
			if(memcmp(pMP->Cfg.Met.byCHLAddr,byOldCLL,6))
			{
				memcpy(byOldCLL,pMP->Cfg.Met.byCHLAddr,6);
				byCnt ++;
			}
		}
	}
	return 0xFFFF;
}

#if(MUSER == MAR_AN_HUI)
//////////////////////////////////////////////////////////////////////////////////
//	函 数 名 : WriteCll
//	函数功能 : 写I型采集器数据
//	处理过程 : 
//	备    注 : 用于安徽采集I采开箱门事件记录
//	作    者 : zhj
//	时    间 : 2014年1月3日
//	返 回 值 : BOOL 
//	参数说明 : DWORD dwAddr, 
//				WORD wAddrEx, - 采集器地址
//				BYTE byNo,	  - 0:开箱总次数 1:最近1次开箱起始时间 2:最近1次开箱结束时间
//				DWORD dwValue
//////////////////////////////////////////////////////////////////////////////////
BOOL WriteCll(DWORD dwAddr, WORD wAddrEx, BYTE byNo, DWORD dwValue)
{
WORD wSeq;
TCLLData *p;
	
	if(byNo > 2)
		return FALSE;
	wSeq = GetCLLNo(dwAddr,wAddrEx);
	if(wSeq < MAX_CLL_NUM)
	{
		p = &gMPSData->CLLData[wSeq];
		if(byNo == 0)
			p->dwNum = dwValue;
		else if(byNo == 1)
			p->dwSTime = dwValue;
		else if(byNo == 2)
			p->dwETime = dwValue;
		return TRUE;
	}
	return FALSE;
}

//////////////////////////////////////////////////////////////////////////////////
//	函 数 名 : ReadCll
//	函数功能 : 读I型采集器数据
//	处理过程 : 
//	备    注 : 用于安徽采集I采开箱门事件记录
//	作    者 : zhj
//	时    间 : 2014年1月3日
//	返 回 值 : BOOL 
//	参数说明 : DWORD dwAddr, 
//				WORD wAddrEx, - 采集器地址
//				BYTE byNo,	  - 0:开箱总次数 1:最近1次开箱起始时间 2:最近1次开箱结束时间
//				DWORD *pdwValue
//////////////////////////////////////////////////////////////////////////////////
BOOL ReadCll(DWORD dwAddr, WORD wAddrEx, BYTE byNo, DWORD *pdwValue)
{
WORD wSeq;
TCLLData *p;
	
	if(byNo > 2)
		return FALSE;
	wSeq = GetCLLNo(dwAddr,wAddrEx);
	if(wSeq < MAX_CLL_NUM)
	{
		p = &gMPSData->CLLData[wSeq];
		if(byNo == 0)
			*pdwValue = p->dwNum;
		else if(byNo == 1)
			*pdwValue = p->dwSTime;
		else if(byNo == 2)
			*pdwValue = p->dwETime;
		return TRUE;
	}
	return FALSE;
}

//////////////////////////////////////////////////////////////////////////////////
//	函 数 名 : SetCLLFlag
//	函数功能 : 设置采集器抄读标志
//	处理过程 : 
//	备    注 : 用于安徽采集I采开箱门事件记录
//	作    者 : zhj
//	时    间 : 2014年1月3日
//	返 回 值 : BOOL 
//	参数说明 : DWORD dwAddr, 
//				WORD wAddrEx, - 采集器地址
//				BYTE byNo,	  - 0:最近1次开箱记录 1:开箱总次数 2:最近10次开箱记录
/////////////////////////////////////////////////////////////////////////////////
BOOL SetCLLFlag(DWORD dwAddr, WORD wAddrEx,BYTE byNo)
{
WORD wSeq;
TCLLData *p;

	if(byNo > 7)
		return FALSE;
	wSeq = GetCLLNo(dwAddr,wAddrEx);
	if(wSeq < MAX_CLL_NUM)
	{
		p = &gMPSData->CLLData[wSeq];
		p->byFlag |= (1<<byNo);
		return TRUE;
	}
	return FALSE;
}

//////////////////////////////////////////////////////////////////////////////////
//	函 数 名 : SetAllCllFlag
//	函数功能 : 设置所有采集器抄读标志
//	处理过程 : 
//	备    注 : 用于安徽采集I采开箱门事件记录
//	作    者 : zhj
//	时    间 : 2014年5月8日
//	返 回 值 : void 
//	参数说明 : BYTE byNo,	  - 0:最近1次开箱记录 1:开箱总次数 2:最近10次开箱记录
/////////////////////////////////////////////////////////////////////////////////
void SetAllCllFlag(BYTE byNo)
{
TCLLData *p;
WORD wI;

	if(byNo > 7)
		return;
	for(wI=0; wI<MAX_CLL_NUM; wI++)
	{
		p = &gMPSData->CLLData[wI];
		p->byFlag |= (1<<byNo);
	}
}

//////////////////////////////////////////////////////////////////////////////////
//	函 数 名 : CheckClearCLLFlag
//	函数功能 : 检查并清除采集器抄读标志
//	处理过程 : 
//	备    注 : 用于安徽采集I采开箱门事件记录
//	作    者 : zhj
//	时    间 : 2014年1月3日
//	返 回 值 : BOOL 
//	参数说明 : DWORD dwAddr, 
//				WORD wAddrEx, - 采集器地址
//				BYTE byNo,	  - 0:最近1次开箱记录 2:开箱总次数 3:最近10次开箱记录
/////////////////////////////////////////////////////////////////////////////////
BOOL CheckClearCLLFlag(DWORD dwAddr, WORD wAddrEx,BYTE byNo)
{
WORD wSeq;
TCLLData *p;

	if(byNo > 7)
		return FALSE;
	wSeq = GetCLLNo(dwAddr,wAddrEx);
	if(wSeq < MAX_CLL_NUM)
	{
		p = &gMPSData->CLLData[wSeq];
		if(p->byFlag & (1<<byNo))
		{
			p->byFlag &= ~(1<<byNo);
			return TRUE;
		}
	}
	return FALSE;
}
#elif(MUSER == MAR_ZHE_JIANG)
//////////////////////////////////////////////////////////////////////////////////
//	函 数 名 : mpSetTime
//	函数功能 : 单个点进行校时(浙江扩展)
//	处理过程 : 
//	备    注 : 
//	作    者 : 孙宏伟
//	时    间 : 2014年12月10日
//	返 回 值 : BYTE 
//	参数说明 : DWORD dwAddr,WORD wAddrEx
/////////////////////////////////////////////////////////////////////////////////
static BYTE mpSetTime(DWORD dwAddr,WORD wAddrEx)
{//单点设置时间
BYTE byI,byRxLen,byTxd[20]={0};
T645Fm *pHead=(T645Fm *)byTxd;
WORD wLen=sizeof(T645Fm);
BYTE *pRec=NULL;
TTime tNow;
	
	pHead->byS68  = pHead->byE68 = 0x68;
	pHead->dwAddr = dwAddr;
	pHead->wAddEx = wAddrEx;
	pHead->byCtrl = 0x08;
	pHead->byDLen = 0x06;
	GetTime(&tNow);
	byTxd[wLen++] = Bin2Bcd(tNow.Sec) + 0x33;
	byTxd[wLen++] = Bin2Bcd(tNow.Min) + 0x33;
	byTxd[wLen++] = Bin2Bcd(tNow.Hour)+ 0x33;
	byTxd[wLen++] = Bin2Bcd(tNow.Day) + 0x33;
	byTxd[wLen++] = Bin2Bcd(tNow.Mon) + 0x33;
	byTxd[wLen++] = Bin2Bcd((BYTE)(tNow.wYear%100)) + 0x33;
	byTxd[wLen++] = CheckSum(byTxd,wLen);
	byTxd[wLen++] = 0x16;
	if(TransparentSend(byTxd,(BYTE)wLen,&pRec,&byRxLen))
	{
		if((byRxLen) < 12)
			return 2;
		for(byI=0;byI<(byRxLen-8);byI++)
		{
			if((pRec[byI] == 0x68)&&(pRec[byI+7] == 0x68))
				break;
		}
		pHead = (T645Fm *)&pRec[byI];
		if(!IsCll(pHead->dwAddr, pHead->wAddEx))
		{
			if((pHead->dwAddr != dwAddr) || (pHead->wAddEx != wAddrEx))
				return 2;
		}
		if((pRec[pHead->byDLen+11+byI] != 0x16)
			||(pHead->byCtrl != 0x88))
			return 2;
		//返回数据
		return 3;
	}
	return 1;
}

//////////////////////////////////////////////////////////////////////////////////
//	函 数 名 : cllSetTime
//	函数功能 : 采集器扩展校时(浙江扩展)
//	处理过程 : 
//	备    注 : 
//	作    者 : 孙宏伟
//	时    间 : 2014年12月10日
//	返 回 值 : BYTE 
//	参数说明 : DWORD dwAddr,WORD wAddrEx
//////////////////////////////////////////////////////////////////////////////////
static BYTE cllSetTime(DWORD dwAddr,WORD wAddrEx)
{//载波扩展集中器设置时间
BYTE byI,byBaud,byRxLen,byTxd[32]={0},byTxd1[20]={0};
T645Fm *pHead  =(T645Fm *)byTxd; 
T645Fm *pHead1 =(T645Fm *)&byTxd1[2];
WORD wLen=sizeof(T645Fm),wLen1=sizeof(T645Fm);
BYTE *pRec=NULL;
TTime tNow;
TMP *pMP= pGetMPEx(dwAddr,wAddrEx);

	pHead->byS68  = pHead->byE68 = 0x68;
	pHead->dwAddr = dwAddr;
	pHead->wAddEx = wAddrEx;
	pHead->byCtrl = 0x33;
	pHead->byDLen = 0x14;
	
	if (pMP->Cfg.Met.wDrvID == 10)//97表控制域为2，波特率1200
		byBaud = 2;
	else 
		byBaud = 3;//默认为07表，波特率 2400
	byTxd1[0] = byBaud;
	byTxd1[1] = 0;
	pHead1->byS68  = pHead1->byE68 = 0x68;
	pHead1->dwAddr = 0x99999999;
	pHead1->wAddEx = 0x9999;
	pHead1->byCtrl = 0x08;
	pHead1->byDLen = 0x06;
	GetTime(&tNow);
	byTxd1[2+wLen1++] = Bin2Bcd(tNow.Sec) + 0x33;
	byTxd1[2+wLen1++] = Bin2Bcd(tNow.Min) + 0x33;
	byTxd1[2+wLen1++] = Bin2Bcd(tNow.Hour)+ 0x33;
	byTxd1[2+wLen1++] = Bin2Bcd(tNow.Day) + 0x33;
	byTxd1[2+wLen1++] = Bin2Bcd(tNow.Mon) + 0x33;
	byTxd1[2+wLen1++] = Bin2Bcd((BYTE)(tNow.wYear%100)) + 0x33;
	byTxd1[2+wLen1++] = CheckSum(&byTxd1[2],wLen1);
	byTxd1[2+wLen1++] = 0x16;
	for(byI=0; byI<20 ;byI++)
	{
		byTxd[wLen++] =  byTxd1[byI]+0x33;
	}
	byTxd[wLen++] = CheckSum(byTxd,wLen);
	byTxd[wLen++] = 0x16;

	if(TransparentSend(byTxd,(BYTE)wLen,&pRec,&byRxLen))
	{
		if((byRxLen) < 12)
			return 2;
		for(byI=0;byI<(byRxLen-8);byI++)
		{
			if((pRec[byI] == 0x68)&&(pRec[byI+7] == 0x68))
				break;
		}
		pHead = (T645Fm *)&pRec[byI];
		if(!IsCll(pHead->dwAddr, pHead->wAddEx))
		{
			if((pHead->dwAddr != dwAddr) || (pHead->wAddEx != wAddrEx))
				return 2;
		}
		if((pRec[pHead->byDLen+11+byI] != 0x16)
			||(pHead->byCtrl != 0xb3))
			return 2;
		//返回数据
		return 3;
	}
	return 1;
}

//////////////////////////////////////////////////////////////////////////////////
//	函 数 名 : chkMpTime
//	函数功能 : 采集器扩展校时(浙江扩展)
//	处理过程 : 
//	备    注 : 
//	作    者 : 孙宏伟
//	时    间 : 2014年12月10日
//	返 回 值 : BYTE 
//	参数说明 : DWORD dwAddr,WORD wAddrEx , DWORD *dwErrTime
//////////////////////////////////////////////////////////////////////////////////
static BYTE chkMpTime(DWORD dwAddr,WORD wAddrEx , DWORD *dwErrTime)
{//抄取该点的时间，获取与当前终端误差监测
TMP *pMp = pGetMPEx(dwAddr,wAddrEx);
BYTE byRule = (IsDlt645_07(pMp->Cfg.Met.wDrvID))?1:0;
BYTE *byRecBuf=NULL,byRecLen;
TTime tGetTime;
DWORD dwTmp;
BYTE byOK=0;
	
	if (byRule)
	{
		if (5 == DirectReadRouter(byRule,dwAddr,wAddrEx,0x04000101,&byRecBuf,&byRecLen))
		{
			tGetTime.wYear = 2000+Bcd2Bin((BYTE)(byRecBuf[17]-0x33));
			tGetTime.Mon = Bcd2Bin((BYTE)(byRecBuf[16]-0x33));
			tGetTime.Day = Bcd2Bin((BYTE)(byRecBuf[15]-0x33));
			if (5==DirectReadRouter(byRule,dwAddr,wAddrEx,0x04000102,&byRecBuf,&byRecLen))
			{
				tGetTime.Hour = Bcd2Bin((BYTE)(byRecBuf[16]-0x33));
				tGetTime.Min  = Bcd2Bin((BYTE)(byRecBuf[15]-0x33));
				tGetTime.Sec  = Bcd2Bin((BYTE)(byRecBuf[14]-0x33));
				byOK		= 1;
			}
		}
	}
	else
	{
		if (5==DirectReadRouter(byRule,dwAddr,wAddrEx,0xc010,&byRecBuf,&byRecLen))
		{
			tGetTime.wYear = 2000+Bcd2Bin((BYTE)(byRecBuf[17]-0x33));
			tGetTime.Mon = Bcd2Bin((BYTE)(byRecBuf[16]-0x33));
			tGetTime.Day = Bcd2Bin((BYTE)(byRecBuf[15]-0x33));
			if (5==DirectReadRouter(byRule,dwAddr,wAddrEx,0xc011,&byRecBuf,&byRecLen))
			{
				tGetTime.wYear = 2000+Bcd2Bin((BYTE)(byRecBuf[17]-0x33));
				tGetTime.Mon = Bcd2Bin((BYTE)(byRecBuf[16]-0x33));
				tGetTime.Day = Bcd2Bin((BYTE)(byRecBuf[15]-0x33));
				byOK		= 1;
			}
		}
	}	
	if(byOK)
	{
		if(TimeIsValid(&tGetTime))
		{
			*dwErrTime	= indw(MREG_Y2KSECS);
			dwTmp		= Time2Sec(&tGetTime);
			if((*dwErrTime) > dwTmp)
				*dwErrTime	= (*dwErrTime)-dwTmp;
			else
				*dwErrTime	= dwTmp-(*dwErrTime);
			return 1;
		}		
	}
	return 0;
}

///////////////////////////////////////////////////////////////
//	函 数 名 : ZBSetTimeCheck
//	函数功能 : 载波对时检测
//	处理过程 : 
//	备    注 : 
//	作    者 : jiangjianyue
//	时    间 : 2014年12月4日
//	返 回 值 : void
//	参数说明 : WORD wMPNo
///////////////////////////////////////////////////////////////
void ZBSetTimeCheck(WORD wMPNo)
{
TGy *pGy=(TGy *)GethGy();
TRouter *p=(TRouter *)GethApp();
TSysCfgEx *pSysCfgEx = &gSysCfgEx;
WORD wCount,wNo=(WORD)(wMPNo-1),wFail = 0,wMPNum=pGy->wMPNum;
DWORD dwErrTime,para[5];
TMPInfo *pDI=pGy->apDI;
TMP *pMP;
BYTE byRouteResume=0,byI;
TTime tNow;

	//是否在对时时段
	if(!CheckClearSetTimeFlag())
		return;
	if(p->byRouterStart)
	{//先停止路由
		byRouteResume	= 1;
		StopRouter();
	}
	pMP	= pGetMP(wMPNo);
	MySleep(20);
	if((pSysCfgEx->JQDSCfg.bySTEnFlag[1] == 1)||(pSysCfgEx->JQDSCfg.bySTEnFlag[1] == 2))
	{//单表对时或采集器扩展校时命令
		for (wCount = 0;wCount<pSysCfgEx->JQDSCfg.bySetTime_Count[1];wCount++)
		{
			if (pSysCfgEx->JQDSCfg.bySTEnFlag[1] == 1)
			{//单点校时命令
				mpSetTime(pMP->Cfg.Met.dwAddr,pMP->Cfg.Met.wAddrEx);				
			}
			else 
			{//集中器扩展校时命令
				cllSetTime(pMP->Cfg.Met.dwAddr,pMP->Cfg.Met.wAddrEx);				
			}
			MySleep(5000);
			if (chkMpTime(pMP->Cfg.Met.dwAddr,pMP->Cfg.Met.wAddrEx,&dwErrTime))
			{//抄读电表的时间，与阈值进行比较，在阈值内则结束对时
				if (dwErrTime<pSysCfgEx->JQDSCfg.byRTCLmt[1])
					break;
			}
		}
		//对时结束
		GetTime(&tNow);
		para[0]	= Time2Sec(&tNow);
		para[1]	= wMPNo;
		para[2]	= GetZMMPTimeErr(wMPNo); //对时前误差
		para[3]	= dwErrTime;
		if (wCount<pSysCfgEx->JQDSCfg.bySetTime_Count[1])
		{//对时成功
			para[4] = 1;
		}
		else
		{//记录失败
			para[4] = 0;
		}
		WriteEvent(51,ON,para,5);
		writeTmRecord((BYTE)wNo,(BYTE)para[4],Time2Sec(&tNow),(WORD)para[2],(WORD)dwErrTime);
	}
	//删除对时测量点
	DeleteTimeErrMP(wMPNo);
	if(byRouteResume)
	{//先停止路由		
		ResumeRouter();
		byRouteResume	= 0;
	}
}
#endif
#endif